import re
import sqlite3
from pathlib import Path

from pypdf import PdfReader


HEADING_PATTERN = re.compile(r"^(\d+(?:\.\d+)*)(?:\.)?\s+(.+?)\s*$")
TOP_LEVEL_TITLES = {
    "Introduction",
    "Cautions",
    "Quick Start Information",
    "Starter Kit Hardware",
    "Development tools",
}


def clean_line(line: str) -> str:
    line = " ".join(line.split())
    return line.strip()


def should_skip_line(line: str) -> bool:
    if not line:
        return True
    if line.startswith("RH850/F1KM-S1 Starter Kit V3 User"):
        return True
    if line.startswith("R12UT0004ED0110"):
        return True
    return False


def is_probable_section_heading(section_number: str, section_title: str, page_index: int) -> bool:
    if page_index <= 3:
        return False
    if len(section_title) > 80:
        return False
    if "." not in section_number:
        return section_title in TOP_LEVEL_TITLES
    return True


def extract_sections(pdf_path: Path):
    reader = PdfReader(str(pdf_path))
    sections = []
    current = None

    for page_index, page in enumerate(reader.pages, start=1):
        text = page.extract_text() or ""
        for raw_line in text.splitlines():
            line = clean_line(raw_line)
            if should_skip_line(line):
                continue

            match = HEADING_PATTERN.match(line)
            if match:
                section_title = match.group(2)
                section_number = match.group(1)
                if not is_probable_section_heading(section_number, section_title, page_index):
                    continue
                if current is not None:
                    current["content"] = "\n".join(current["content"]).strip()
                    sections.append(current)
                current = {
                    "section_number": section_number,
                    "section_title": section_title,
                    "start_page": page_index,
                    "content": [],
                }
                continue

            if current is not None:
                current["content"].append(line)

    if current is not None:
        current["content"] = "\n".join(current["content"]).strip()
        sections.append(current)

    return sections


def write_db(db_path: Path, sections):
    db_path.parent.mkdir(parents=True, exist_ok=True)
    if db_path.exists():
        db_path.unlink()

    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE sections (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                section_number TEXT NOT NULL,
                section_title TEXT NOT NULL,
                start_page INTEGER NOT NULL,
                content TEXT NOT NULL
            )
            """
        )
        conn.executemany(
            """
            INSERT INTO sections (section_number, section_title, start_page, content)
            VALUES (?, ?, ?, ?)
            """,
            [
                (
                    section["section_number"],
                    section["section_title"],
                    section["start_page"],
                    section["content"],
                )
                for section in sections
            ],
        )
        conn.commit()
    finally:
        conn.close()


def main():
    root = Path(__file__).resolve().parents[1]
    pdf_path = root / "Reference" / "r12ut0004ed0110-rh850f1km-s1.pdf"
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    sections = extract_sections(pdf_path)
    write_db(db_path, sections)

    print(f"created: {db_path}")
    print(f"sections: {len(sections)}")


if __name__ == "__main__":
    main()