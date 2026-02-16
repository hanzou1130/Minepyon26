import re
import sqlite3
from pathlib import Path

from pypdf import PdfReader


SOURCE_PDF = "REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"
CHAPTER = "30"
CHAPTER_START_PAGE = 2870
CHAPTER_END_PAGE = 2891

SECTION_PATTERN = re.compile(r"^(30(?:\.\d+)+)\s+(.+)$")
REGISTER_PATTERN = re.compile(r"^(30(?:\.\d+)+)\s+(OSTM\S+)\s+─\s+(.+)$")
SIGNAL_PATTERN = re.compile(r"[\(（](OSTM[A-Z0-9_]+)[\)）]")
SIGNAL_TOKEN_PATTERN = re.compile(r"\b(OSTM[A-Z0-9_]+)\b")
ADDRESS_PATTERN = re.compile(r"^アドレス\s+(.+)$")
BIT_HEADER_PATTERN = re.compile(r"^ビット\s+(.+)$")
RW_TOKEN_PATTERN = re.compile(r"R/W1C|R/W0C|R/W|W1C|W0C|W|R")


def clean_line(line: str) -> str:
    line = line.replace("\u3000", " ")
    line = " ".join(line.split())
    return line.strip()


def should_skip_line(line: str) -> bool:
    if not line:
        return True
    if "第 30章" in line and "OSTM" in line:
        return True
    if line.startswith("R01UH0684"):
        return True
    if re.match(r"^\d{4}\.\d{2}\.\d{2}$", line):
        return True
    if line.startswith("RH850/F1KH, RH850/F1KM"):
        return True
    return False


def extract_ostm_data(pdf_path: Path):
    reader = PdfReader(str(pdf_path))

    sections = []
    registers = []
    signals = []
    current_section = None

    for page_no in range(CHAPTER_START_PAGE, CHAPTER_END_PAGE + 1):
        text = reader.pages[page_no - 1].extract_text() or ""
        for raw in text.splitlines():
            line = clean_line(raw)
            if should_skip_line(line):
                continue

            sec = SECTION_PATTERN.match(line)
            if sec:
                section_no = sec.group(1)
                title = sec.group(2)

                if current_section is not None:
                    current_section["content"] = "\n".join(current_section["content"]).strip()
                    sections.append(current_section)

                current_section = {
                    "section_no": section_no,
                    "title": title,
                    "start_page": page_no,
                    "content": [],
                }

                reg = REGISTER_PATTERN.match(line)
                if reg:
                    registers.append(
                        {
                            "section_no": reg.group(1),
                            "register_name": reg.group(2),
                            "description": reg.group(3),
                            "page": page_no,
                        }
                    )

                seen_signals = set()
                for sig in SIGNAL_PATTERN.findall(title):
                    seen_signals.add(sig)
                for sig in SIGNAL_TOKEN_PATTERN.findall(title):
                    seen_signals.add(sig)

                for sig in sorted(seen_signals):
                    signals.append(
                        {
                            "section_no": section_no,
                            "signal_name": sig,
                            "title": title,
                            "page": page_no,
                        }
                    )
                continue

            if current_section is not None:
                current_section["content"].append(line)

    if current_section is not None:
        current_section["content"] = "\n".join(current_section["content"]).strip()
        sections.append(current_section)

    return sections, registers, signals


def extract_procedures(sections):
    procedures = []
    keywords = ("起動", "停止", "設定", "手順", "割り込み")

    for section in sections:
        if not section["section_no"].startswith("30.4"):
            continue

        lines = [line.strip() for line in section["content"].splitlines() if line.strip()]
        step_no = 1
        for line in lines:
            if line.startswith("表 "):
                continue
            if line.startswith("図 "):
                continue
            if len(line) < 4:
                continue
            if not any(word in line for word in keywords):
                if step_no > 1:
                    continue

            procedures.append(
                {
                    "section_no": section["section_no"],
                    "title": section["title"],
                    "step_no": step_no,
                    "step_text": line,
                    "page": section["start_page"],
                }
            )
            step_no += 1

    return procedures


def extract_register_details(sections, registers):
    section_map = {item["section_no"]: item for item in sections}
    addresses = []
    bits = []

    for register in registers:
        section = section_map.get(register["section_no"])
        if not section:
            continue

        lines = [clean_line(line) for line in section["content"].splitlines() if clean_line(line)]

        address_expr = None
        bit_numbers = []
        rw_tokens = []

        for line in lines:
            m_addr = ADDRESS_PATTERN.match(line)
            if m_addr and address_expr is None:
                address_expr = m_addr.group(1)

            m_bit = BIT_HEADER_PATTERN.match(line)
            if m_bit and not bit_numbers:
                bit_numbers = [int(x) for x in re.findall(r"\d+", m_bit.group(1))]

            if line.startswith("R/W") and not rw_tokens:
                rw_tokens = RW_TOKEN_PATTERN.findall(line)

            if address_expr and bit_numbers and rw_tokens:
                break

        if address_expr:
            addresses.append(
                {
                    "section_no": register["section_no"],
                    "register_name": register["register_name"],
                    "address_expr": address_expr,
                    "page": register["page"],
                }
            )

        if bit_numbers and rw_tokens:
            if len(rw_tokens) > len(bit_numbers):
                rw_tokens = rw_tokens[: len(bit_numbers)]
            elif len(rw_tokens) < len(bit_numbers):
                rw_tokens = rw_tokens + [rw_tokens[-1]] * (len(bit_numbers) - len(rw_tokens))

            for bit_no, rw in zip(bit_numbers, rw_tokens):
                bits.append(
                    {
                        "section_no": register["section_no"],
                        "register_name": register["register_name"],
                        "bit_no": bit_no,
                        "rw": rw,
                        "page": register["page"],
                    }
                )

    return addresses, bits


def append_to_db(db_path: Path, sections, registers, signals, procedures, addresses, bits):
    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_sections (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                title TEXT NOT NULL,
                start_page INTEGER NOT NULL,
                content TEXT NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_registers (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                register_name TEXT NOT NULL,
                description TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_signals (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                signal_name TEXT NOT NULL,
                title TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_procedures (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                title TEXT NOT NULL,
                step_no INTEGER NOT NULL,
                step_text TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_register_addresses (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                register_name TEXT NOT NULL,
                address_expr TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS ostm_register_bits (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                register_name TEXT NOT NULL,
                bit_no INTEGER NOT NULL,
                rw TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )

        conn.execute("DELETE FROM ostm_sections WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM ostm_registers WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM ostm_signals WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM ostm_procedures WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM ostm_register_addresses WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM ostm_register_bits WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))

        conn.executemany(
            """
            INSERT INTO ostm_sections (chapter, section_no, title, start_page, content, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["title"], item["start_page"], item["content"], SOURCE_PDF)
                for item in sections
            ],
        )

        conn.executemany(
            """
            INSERT INTO ostm_registers (chapter, section_no, register_name, description, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["register_name"], item["description"], item["page"], SOURCE_PDF)
                for item in registers
            ],
        )

        conn.executemany(
            """
            INSERT INTO ostm_signals (chapter, section_no, signal_name, title, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["signal_name"], item["title"], item["page"], SOURCE_PDF)
                for item in signals
            ],
        )

        conn.executemany(
            """
            INSERT INTO ostm_procedures (chapter, section_no, title, step_no, step_text, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CHAPTER,
                    item["section_no"],
                    item["title"],
                    item["step_no"],
                    item["step_text"],
                    item["page"],
                    SOURCE_PDF,
                )
                for item in procedures
            ],
        )

        conn.executemany(
            """
            INSERT INTO ostm_register_addresses (chapter, section_no, register_name, address_expr, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CHAPTER,
                    item["section_no"],
                    item["register_name"],
                    item["address_expr"],
                    item["page"],
                    SOURCE_PDF,
                )
                for item in addresses
            ],
        )

        conn.executemany(
            """
            INSERT INTO ostm_register_bits (chapter, section_no, register_name, bit_no, rw, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CHAPTER,
                    item["section_no"],
                    item["register_name"],
                    item["bit_no"],
                    item["rw"],
                    item["page"],
                    SOURCE_PDF,
                )
                for item in bits
            ],
        )

        conn.commit()
    finally:
        conn.close()


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    pdf_path = root / "Reference" / SOURCE_PDF
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    sections, registers, signals = extract_ostm_data(pdf_path)
    procedures = extract_procedures(sections)
    addresses, bits = extract_register_details(sections, registers)
    append_to_db(db_path, sections, registers, signals, procedures, addresses, bits)

    print(f"db: {db_path}")
    print(f"ostm_sections: {len(sections)}")
    print(f"ostm_registers: {len(registers)}")
    print(f"ostm_signals: {len(signals)}")
    print(f"ostm_procedures: {len(procedures)}")
    print(f"ostm_register_addresses: {len(addresses)}")
    print(f"ostm_register_bits: {len(bits)}")
    if sections:
        print(f"section range: {sections[0]['section_no']} - {sections[-1]['section_no']}")


if __name__ == "__main__":
    main()