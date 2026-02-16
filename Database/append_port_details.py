import sqlite3
from pathlib import Path


SOURCE_PDF = "REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"
CHAPTER = "2C/5"


PORT_REGISTER_ROWS = [
    ("2C.6.3", "PORTn_base", "FFC1 0000H", 491, "PORT register base address"),
    ("2C.6.3", "JPORT0_base", "FFC2 0000H", 491, "JTAG PORT register base address"),
    ("2C.9.1", "Pn", "<PORTn_base> + 0000H + n × 4", 499, "PORT data register"),
    ("2C.9.1", "PSRn", "<PORTn_base> + 0100H + n × 4", 500, "PORT set/reset register"),
    ("2C.9.1", "PPRn", "<PORTn_base> + 0200H + n × 4", 499, "PORT pin read register"),
    ("2C.9.1", "PMn", "<PORTn_base> + 0300H + n × 4", 499, "PORT mode register"),
    ("2C.9.1", "PMCn", "<PORTn_base> + 0400H + n × 4", 499, "PORT mode control register"),
    ("2C.9.1", "PFCn", "<PORTn_base> + 0500H + n × 4", 499, "PORT function control register"),
    ("2C.9.1", "PFCEn", "<PORTn_base> + 0600H + n × 4", 499, "PORT function control extension register"),
    ("2C.9.1", "PNOTn", "<PORTn_base> + 0700H + n × 4", 500, "PORT not register"),
    ("2C.9.1", "PMSRn", "<PORTn_base> + 0800H + n × 4", 499, "PORT mode set/reset register"),
    ("2C.9.1", "PMCSRn", "<PORTn_base> + 0900H + n × 4", 499, "PORT mode control set/reset register"),
    ("2C.9.1", "PFCAEn", "<PORTn_base> + 0A00H + n × 4", 499, "PORT function additional extension register"),
    ("2C.9.1", "PIBCn", "<PORTn_base> + 4000H + n × 4", 499, "PORT input buffer control register"),
    ("2C.9.1", "PBDCn", "<PORTn_base> + 4100H + n × 4", 499, "PORT bidirectional control register"),
    ("2C.9.1", "PIPCn", "<PORTn_base> + 4200H + n × 4", 499, "PORT IP control register"),
    ("2C.9.1", "PUn", "<PORTn_base> + 4300H + n × 4", 500, "PORT pull-up option register"),
    ("2C.9.1", "PDn", "<PORTn_base> + 4400H + n × 4", 500, "PORT pull-down option register"),
    ("2C.9.1", "PODCn", "<PORTn_base> + 4500H + n × 4", 500, "PORT open-drain control register"),
    ("2C.9.1", "PDSCn", "<PORTn_base> + 4600H + n × 4", 500, "PORT drive strength control register"),
    ("2C.9.1", "PISn", "<PORTn_base> + 4700H + n × 4", 500, "PORT input buffer select register"),
    ("2C.9.1", "PPROTSn", "<PORTn_base> + 4B00H + n × 4", 500, "PORT protection status register"),
    ("2C.9.1", "PPCMDn", "<PORTn_base> + 4C00H + n × 4", 500, "PORT protection command register"),
]


PROTECTION_SEQUENCE_ROWS = [
    ("5.1.2", 1, "保護コマンドレジスタへ固定値 0000_00A5H を書き込む", 760),
    ("5.1.2", 2, "保護対象レジスタへ期待値を書き込む", 760),
    ("5.1.2", 3, "保護対象レジスタへ期待値のビット反転値を書き込む", 760),
    ("5.1.2", 4, "保護対象レジスタへ期待値を書き込む", 760),
    ("5.1.2", 5, "PPROTSnPRERR（エラーモニタビット）=0 を確認する", 760),
    ("5.2.5.2", 6, "PPROTSn bit0 は書き込み保護シーケンスエラーモニタ", 788),
]


PORT_CLUSTER_ROWS = [
    ("RH850/F1KM-S1", 0, "JP0", "JPPCMD0", "JPPROTS0", "JPODC0,JPDSC0", 770),
    ("RH850/F1KM-S1", 0, "P0", "PPCMD0", "PPROTS0", "PODC0,PDSC0", 770),
    ("RH850/F1KM-S1", 0, "P8", "PPCMD8", "PPROTS8", "PODC8", 770),
    ("RH850/F1KM-S1", 1, "P9", "PPCMD9", "PPROTS9", "PODC9", 770),
    ("RH850/F1KM-S1", 1, "P10", "PPCMD10", "PPROTS10", "PODC10,PDSC10", 770),
    ("RH850/F1KM-S1", 1, "P11", "PPCMD11", "PPROTS11", "PODC11,PDSC11", 770),
]


def append_to_db(db_path: Path):
    conn = sqlite3.connect(str(db_path))
    try:
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS port_register_addresses (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                register_name TEXT NOT NULL,
                address_expr TEXT NOT NULL,
                page INTEGER,
                note TEXT,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS port_protection_sequences (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                section_no TEXT NOT NULL,
                step_no INTEGER NOT NULL,
                step_text TEXT NOT NULL,
                page INTEGER,
                source_pdf TEXT NOT NULL
            )
            """
        )
        conn.execute(
            """
            CREATE TABLE IF NOT EXISTS port_protection_clusters (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                chapter TEXT NOT NULL,
                device TEXT NOT NULL,
                cluster_id INTEGER NOT NULL,
                port_group TEXT NOT NULL,
                command_register TEXT NOT NULL,
                status_register TEXT NOT NULL,
                protected_registers TEXT NOT NULL,
                page INTEGER,
                source_pdf TEXT NOT NULL
            )
            """
        )

        conn.execute(
            "DELETE FROM port_register_addresses WHERE chapter = ? AND source_pdf = ?",
            (CHAPTER, SOURCE_PDF),
        )
        conn.execute(
            "DELETE FROM port_protection_sequences WHERE chapter = ? AND source_pdf = ?",
            (CHAPTER, SOURCE_PDF),
        )
        conn.execute(
            "DELETE FROM port_protection_clusters WHERE chapter = ? AND source_pdf = ?",
            (CHAPTER, SOURCE_PDF),
        )

        conn.executemany(
            """
            INSERT INTO port_register_addresses (
                chapter, section_no, register_name, address_expr, page, note, source_pdf
            ) VALUES (?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, section_no, register_name, address_expr, page, note, SOURCE_PDF)
                for section_no, register_name, address_expr, page, note in PORT_REGISTER_ROWS
            ],
        )

        conn.executemany(
            """
            INSERT INTO port_protection_sequences (
                chapter, section_no, step_no, step_text, page, source_pdf
            ) VALUES (?, ?, ?, ?, ?, ?)
            """,
            [
                (CHAPTER, section_no, step_no, step_text, page, SOURCE_PDF)
                for section_no, step_no, step_text, page in PROTECTION_SEQUENCE_ROWS
            ],
        )

        conn.executemany(
            """
            INSERT INTO port_protection_clusters (
                chapter, device, cluster_id, port_group,
                command_register, status_register, protected_registers,
                page, source_pdf
            ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
            """,
            [
                (
                    CHAPTER,
                    device,
                    cluster_id,
                    port_group,
                    command_register,
                    status_register,
                    protected_registers,
                    page,
                    SOURCE_PDF,
                )
                for (
                    device,
                    cluster_id,
                    port_group,
                    command_register,
                    status_register,
                    protected_registers,
                    page,
                ) in PORT_CLUSTER_ROWS
            ],
        )

        conn.commit()
    finally:
        conn.close()


def main():
    root = Path(__file__).resolve().parents[1]
    db_path = root / "Database" / "RH850F1KMS-1.DB"
    append_to_db(db_path)
    print(f"updated: {db_path}")
    print(f"port_register_addresses: {len(PORT_REGISTER_ROWS)}")
    print(f"port_protection_sequences: {len(PROTECTION_SEQUENCE_ROWS)}")
    print(f"port_protection_clusters: {len(PORT_CLUSTER_ROWS)}")


if __name__ == "__main__":
    main()
