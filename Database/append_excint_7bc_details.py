import re
import sqlite3
from pathlib import Path

from pypdf import PdfReader


SOURCE_PDF = "REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"
CHAPTER = "7BC"
CHAPTER_START_PAGE = 860
CHAPTER_END_PAGE = 936

SECTION_PATTERN = re.compile(r"^(7BC(?:\.\d+)+)\s+(.+)$")
TABLE_PATTERN = re.compile(r"^表\s+(7BC\.\d+)\s+(.+)$")
DATE_PATTERN = re.compile(r"^\d{4}\.\d{2}\.\d{2}$")
TOKEN_PATTERN = re.compile(
    r"\b(EIINT\d*|FEINT|FENMI|TRAP\d*|SYSERR|RIE|FPI|FPP|UCPOP|MIP|MDP|PIE|MAE|INT[A-Z0-9_]+)\b"
)

TITLE_KEYWORDS = (
    "例外",
    "割り込み",
    "割込",
    "EIINT",
    "FEINT",
    "FENMI",
    "TRAP",
    "ベクタ",
)

RULE_KEYWORDS = (
    "手順",
    "設定",
    "許可",
    "禁止",
    "優先",
    "ベクタ",
    "マスク",
    "例外",
    "割り込み",
    "要因",
)


def clean_line(line: str) -> str:
    line = line.replace("\u3000", " ")
    line = " ".join(line.split())
    return line.strip()


def should_skip_line(line: str) -> bool:
    if not line:
        return True
    if line.startswith("R01UH0684"):
        return True
    if DATE_PATTERN.match(line):
        return True
    if line.startswith("RH850/F1KH, RH850/F1KM"):
        return True
    if "第 7BC 章" in line:
        return True
    return False


def extract_7bc_data(pdf_path: Path):
    reader = PdfReader(str(pdf_path))

    sections = []
    tables = []
    current = None

    for page_no in range(CHAPTER_START_PAGE, CHAPTER_END_PAGE + 1):
        page = reader.pages[page_no - 1]
        text = page.extract_text() or ""
        for raw in text.splitlines():
            line = clean_line(raw)
            if should_skip_line(line):
                continue

            tbl = TABLE_PATTERN.match(line)
            if tbl:
                tables.append(
                    {
                        "table_no": tbl.group(1),
                        "title": tbl.group(2),
                        "page": page_no,
                    }
                )

            sec = SECTION_PATTERN.match(line)
            if sec:
                section_no = sec.group(1)
                title = sec.group(2)

                if current is not None:
                    current["content"] = "\n".join(current["content"]).strip()
                    sections.append(current)

                current = {
                    "section_no": section_no,
                    "title": title,
                    "start_page": page_no,
                    "content": [],
                }
                continue

            if current is not None:
                current["content"].append(line)

    if current is not None:
        current["content"] = "\n".join(current["content"]).strip()
        sections.append(current)

    return sections, tables


def is_target_section(section: dict) -> bool:
    title = section["title"]
    content = section["content"]

    if any(keyword in title for keyword in TITLE_KEYWORDS):
        return True

    sample = "\n".join(content.splitlines()[:60])
    return any(keyword in sample for keyword in TITLE_KEYWORDS)


def extract_events(target_sections):
    events = []

    for section in target_sections:
        seen = set()
        lines = [line for line in section["content"].splitlines() if line]

        for line in lines:
            tokens = TOKEN_PATTERN.findall(line)
            for token in tokens:
                if token in seen:
                    continue
                seen.add(token)
                events.append(
                    {
                        "section_no": section["section_no"],
                        "event_name": token,
                        "context": line,
                        "page": section["start_page"],
                    }
                )

    return events


def extract_details(target_sections):
    rules = []

    for section in target_sections:
        lines = [line for line in section["content"].splitlines() if line]
        rule_no = 1

        for line in lines:
            if len(line) < 6:
                continue
            if line.startswith("図 ") or line.startswith("表 "):
                continue
            if not any(keyword in line for keyword in RULE_KEYWORDS):
                continue

            rules.append(
                {
                    "section_no": section["section_no"],
                    "rule_no": rule_no,
                    "rule_text": line,
                    "page": section["start_page"],
                }
            )
            rule_no += 1

    return rules


def append_to_db(db_path: Path, sections, tables, events, details):
    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS excint_7bc_sections (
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
            CREATE TABLE IF NOT EXISTS excint_7bc_tables (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                table_no TEXT NOT NULL,
                title TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS excint_7bc_events (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                event_name TEXT NOT NULL,
                context TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS excint_7bc_details (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                rule_no INTEGER NOT NULL,
                rule_text TEXT NOT NULL,
                page INTEGER NOT NULL,
                source_pdf TEXT NOT NULL
            )
            """
        )

        conn.execute("DELETE FROM excint_7bc_sections WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM excint_7bc_tables WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM excint_7bc_events WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))
        conn.execute("DELETE FROM excint_7bc_details WHERE chapter = ? AND source_pdf = ?", (CHAPTER, SOURCE_PDF))

        conn.executemany(
            """
            INSERT INTO excint_7bc_sections (chapter, section_no, title, start_page, content, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["title"], item["start_page"], item["content"], SOURCE_PDF)
                for item in sections
            ],
        )

        conn.executemany(
            """
            INSERT INTO excint_7bc_tables (chapter, table_no, title, page, source_pdf)
            VALUES (?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["table_no"], item["title"], item["page"], SOURCE_PDF)
                for item in tables
            ],
        )

        conn.executemany(
            """
            INSERT INTO excint_7bc_events (chapter, section_no, event_name, context, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["event_name"], item["context"], item["page"], SOURCE_PDF)
                for item in events
            ],
        )

        conn.executemany(
            """
            INSERT INTO excint_7bc_details (chapter, section_no, rule_no, rule_text, page, source_pdf)
            VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, item["section_no"], item["rule_no"], item["rule_text"], item["page"], SOURCE_PDF)
                for item in details
            ],
        )

        conn.commit()
    finally:
        conn.close()


def main():
    root = Path(__file__).resolve().parents[1]
    pdf_path = root / "Reference" / SOURCE_PDF
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    sections_all, tables = extract_7bc_data(pdf_path)
    target_sections = [item for item in sections_all if is_target_section(item)]

    events = extract_events(target_sections)
    details = extract_details(target_sections)

    append_to_db(db_path, target_sections, tables, events, details)

    print(f"db: {db_path}")
    print(f"chapter: {CHAPTER}")
    print(f"sections_all(7BC): {len(sections_all)}")
    print(f"sections_target: {len(target_sections)}")
    print(f"tables: {len(tables)}")
    print(f"events: {len(events)}")
    print(f"details: {len(details)}")


if __name__ == "__main__":
    main()
