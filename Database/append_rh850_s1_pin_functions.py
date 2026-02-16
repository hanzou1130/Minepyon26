import re
import sqlite3
from pathlib import Path

from pypdf import PdfReader


CPU_NAME = "RH850/F1KM-S1"
PACKAGE_NAME = "100-Pin LQFP"
SOURCE_CHAPTER = "2C"
SOURCE_TABLE = "2C.5"

ROW_PATTERN = re.compile(
    r"^(?P<pin_name>\S+)\s+"
    r"(?P<pin48>[○─])\s+"
    r"(?P<pin64>[○─])\s+"
    r"(?P<pin80>[○─])\s+"
    r"(?P<pin100>[○─])\s+"
    r"(?P<io_type>IO|I/O|I|O|─)\s+"
    r"(?P<description>.+)$"
)


def normalize_text(text: str) -> str:
    text = text.replace("\u3000", " ")
    text = re.sub(r"\s+", " ", text)
    return text.strip()


def to_bool(symbol: str) -> int:
    return 1 if symbol == "○" else 0


def extract_table_2c5_rows(pdf_path: Path, start_page: int, end_page: int):
    reader = PdfReader(str(pdf_path))
    rows = []
    current = None
    in_table = False

    for page_no in range(start_page, end_page + 1):
        text = reader.pages[page_no - 1].extract_text() or ""
        for raw_line in text.splitlines():
            line = normalize_text(raw_line)
            if not line:
                continue

            if "表 2C.5 端子機能" in line:
                in_table = True
                continue

            if not in_table:
                continue

            if line.startswith("2C.3 ") or line.startswith("注 意"):
                in_table = False
                if current is not None:
                    rows.append(current)
                    current = None
                break

            if (
                "第 2C 章" in line
                or line.startswith("R01UH")
                or re.match(r"^\d{4}\.\d{2}\.\d{2}$", line)
                or line in {"端子名", "端子数", "I/O 機能 関連機能", "48 Pin 64 Pin 80 Pin 100 Pin"}
            ):
                continue

            row_match = ROW_PATTERN.match(line)
            if row_match:
                if current is not None:
                    rows.append(current)
                current = {
                    "pin_name": row_match.group("pin_name"),
                    "pin48": to_bool(row_match.group("pin48")),
                    "pin64": to_bool(row_match.group("pin64")),
                    "pin80": to_bool(row_match.group("pin80")),
                    "pin100": to_bool(row_match.group("pin100")),
                    "io_type": row_match.group("io_type"),
                    "description": row_match.group("description"),
                    "source_page": page_no,
                }
                continue

            if current is not None:
                current["description"] = f"{current['description']} {line}".strip()

    if current is not None:
        rows.append(current)

    for row in rows:
        row["description"] = normalize_text(row["description"])

    return rows


def append_to_db(db_path: Path, rows):
    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS cpu_pin_functions (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                cpu_name TEXT NOT NULL,
                package_name TEXT NOT NULL,
                source_chapter TEXT NOT NULL,
                source_table TEXT NOT NULL,
                pin_name TEXT NOT NULL,
                available_48pin INTEGER NOT NULL,
                available_64pin INTEGER NOT NULL,
                available_80pin INTEGER NOT NULL,
                available_100pin INTEGER NOT NULL,
                io_type TEXT NOT NULL,
                description TEXT NOT NULL,
                source_page INTEGER NOT NULL
            )
            """
        )

        conn.execute(
            """
            DELETE FROM cpu_pin_functions
            WHERE cpu_name = ? AND package_name = ? AND source_chapter = ? AND source_table = ?
            """,
            (CPU_NAME, PACKAGE_NAME, SOURCE_CHAPTER, SOURCE_TABLE),
        )

        conn.executemany(
            """
            INSERT INTO cpu_pin_functions (
                cpu_name,
                package_name,
                source_chapter,
                source_table,
                pin_name,
                available_48pin,
                available_64pin,
                available_80pin,
                available_100pin,
                io_type,
                description,
                source_page
            )
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CPU_NAME,
                    PACKAGE_NAME,
                    SOURCE_CHAPTER,
                    SOURCE_TABLE,
                    row["pin_name"],
                    row["pin48"],
                    row["pin64"],
                    row["pin80"],
                    row["pin100"],
                    row["io_type"],
                    row["description"],
                    row["source_page"],
                )
                for row in rows
            ],
        )
        conn.commit()
    finally:
        conn.close()


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    pdf_path = root / "Reference" / "REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    rows = extract_table_2c5_rows(pdf_path, start_page=484, end_page=487)
    append_to_db(db_path, rows)

    print(f"db: {db_path}")
    print(f"added cpu_pin_functions: {len(rows)}")
    if rows:
        print(f"first: {rows[0]['pin_name']} ({rows[0]['io_type']})")
        print(f"last: {rows[-1]['pin_name']} ({rows[-1]['io_type']})")


if __name__ == "__main__":
    main()