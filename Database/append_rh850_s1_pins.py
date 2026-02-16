import re
import sqlite3
from pathlib import Path

from pypdf import PdfReader


CPU_NAME = "RH850/F1KM-S1"
PACKAGE_NAME = "100-Pin LQFP"
SOURCE_CHAPTER = "2C"


def normalize_text(text: str) -> str:
    text = text.replace("\u3000", " ")
    text = re.sub(r"\s+", " ", text)
    return text.strip()


def normalize_pin_token(token: str) -> str:
    token = token.strip()
    token = re.sub(r"\s+", "", token)
    return token


def normalize_signals(signals: str) -> str:
    parts = [normalize_pin_token(part) for part in signals.split("/")]
    parts = [part for part in parts if part]
    return " / ".join(parts)


def extract_pin_rows_from_pages(pdf_path: Path, start_page: int, end_page: int):
    reader = PdfReader(str(pdf_path))
    rows = []
    current = None

    for page_no in range(start_page, end_page + 1):
        text = reader.pages[page_no - 1].extract_text() or ""
        for raw_line in text.splitlines():
            line = normalize_text(raw_line)
            if not line:
                continue
            if (
                "表 2C.4" in line
                or line.startswith("端子番号")
                or "第 2C 章" in line
                or line.startswith("R01UH")
                or re.match(r"^\d{4}\.\d{2}\.\d{2}$", line)
            ):
                continue

            head = re.match(r"^(\d{1,3})\s+(.+)$", line)
            if head:
                if current is not None:
                    rows.append(current)
                current = {
                    "pin_no": int(head.group(1)),
                    "signals": head.group(2),
                    "source_page": page_no,
                }
                continue

            if current is not None:
                current["signals"] = f"{current['signals']} {line}"

    if current is not None:
        rows.append(current)

    cleaned_rows = []
    for row in rows:
        normalized_signals = normalize_signals(row["signals"])
        if not normalized_signals:
            continue
        primary_pin = normalized_signals.split("/")[0].strip()
        cleaned_rows.append(
            {
                "pin_no": row["pin_no"],
                "primary_pin": primary_pin,
                "signals": normalized_signals,
                "source_page": row["source_page"],
            }
        )

    cleaned_rows.sort(key=lambda item: item["pin_no"])
    return cleaned_rows


def append_to_db(db_path: Path, pin_rows):
    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS cpu_pins (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                cpu_name TEXT NOT NULL,
                package_name TEXT NOT NULL,
                source_chapter TEXT NOT NULL,
                pin_no INTEGER NOT NULL,
                primary_pin TEXT NOT NULL,
                signals TEXT NOT NULL,
                source_page INTEGER NOT NULL
            )
            """
        )

        conn.execute(
            """
            DELETE FROM cpu_pins
            WHERE cpu_name = ? AND package_name = ? AND source_chapter = ?
            """,
            (CPU_NAME, PACKAGE_NAME, SOURCE_CHAPTER),
        )

        conn.executemany(
            """
            INSERT INTO cpu_pins (
                cpu_name,
                package_name,
                source_chapter,
                pin_no,
                primary_pin,
                signals,
                source_page
            )
            VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CPU_NAME,
                    PACKAGE_NAME,
                    SOURCE_CHAPTER,
                    row["pin_no"],
                    row["primary_pin"],
                    row["signals"],
                    row["source_page"],
                )
                for row in pin_rows
            ],
        )
        conn.commit()
    finally:
        conn.close()


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    pdf_path = root / "Reference" / "REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    pin_rows = extract_pin_rows_from_pages(pdf_path, start_page=481, end_page=483)
    append_to_db(db_path, pin_rows)

    print(f"db: {db_path}")
    print(f"added cpu_pins: {len(pin_rows)}")
    if pin_rows:
        print(f"pin range: {pin_rows[0]['pin_no']} - {pin_rows[-1]['pin_no']}")


if __name__ == "__main__":
    main()