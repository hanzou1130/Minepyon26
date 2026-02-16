import csv
import sqlite3
from pathlib import Path


def export_sections(db_path: Path, md_path: Path, csv_path: Path) -> int:
    conn = sqlite3.connect(str(db_path))
    try:
        cursor = conn.cursor()
        rows = cursor.execute(
            """
            SELECT id, section_number, section_title, start_page, content
            FROM sections
            ORDER BY id
            """
        ).fetchall()
    finally:
        conn.close()

    md_path.parent.mkdir(parents=True, exist_ok=True)

    with csv_path.open("w", newline="", encoding="utf-8") as csv_file:
        writer = csv.writer(csv_file)
        writer.writerow(["id", "section_number", "section_title", "start_page", "content"])
        writer.writerows(rows)

    with md_path.open("w", encoding="utf-8") as md_file:
        md_file.write("# RH850F1KMS-1 Sections\n\n")
        md_file.write(f"Total sections: {len(rows)}\n\n")
        for row in rows:
            row_id, section_number, section_title, start_page, content = row
            md_file.write(f"## {row_id}. {section_number} {section_title}\n")
            md_file.write(f"- start_page: {start_page}\n\n")
            if content:
                md_file.write(content)
                md_file.write("\n\n")
            else:
                md_file.write("(no content)\n\n")

    return len(rows)


def main() -> None:
    root = Path(__file__).resolve().parents[1]
    db_path = root / "Database" / "RH850F1KMS-1.DB"
    md_path = root / "Database" / "RH850F1KMS-1_sections.md"
    csv_path = root / "Database" / "RH850F1KMS-1_sections.csv"

    count = export_sections(db_path, md_path, csv_path)
    print(f"db: {db_path}")
    print(f"md: {md_path}")
    print(f"csv: {csv_path}")
    print(f"rows: {count}")


if __name__ == "__main__":
    main()