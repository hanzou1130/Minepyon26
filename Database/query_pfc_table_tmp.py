from pypdf import PdfReader
from pathlib import Path

pdf_path = Path(r"C:/Minepyon/Reference/REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf")
reader = PdfReader(str(pdf_path))

keys = ["PFC", "PFCE", "PFCAE", "PMC", "第 1 兼用", "第1兼用", "兼用機能"]

for i, page in enumerate(reader.pages, start=1):
    text = page.extract_text() or ""
    if "PFC" in text and "PFCE" in text and "PFCAE" in text:
        print(f"\n=== PAGE {i} ===")
        lines = [ln.strip() for ln in text.splitlines() if ln.strip()]
        for idx, ln in enumerate(lines):
            if any(k in ln for k in keys):
                s = max(0, idx - 3)
                e = min(len(lines), idx + 4)
                for j in range(s, e):
                    print(lines[j])
                print("---")
