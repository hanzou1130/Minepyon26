import re
import sqlite3
from pathlib import Path


ROOT_DIR = Path ( __file__ ).resolve ( ).parent.parent
DB_PATH = ROOT_DIR / "Database" / "RH850F1KMS-1.DB"
CGC_HEADER_PATH = ROOT_DIR / "src" / "MCAL" / "CGC" / "CGC.h"
SOURCE_PDF = "Reference\\REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf"


def classify_register ( register_name ):
    if register_name.startswith ( "PROTCMD" ) or register_name.startswith ( "PROTS" ):
        return ( "5", "5.2.2", 778, "control protection cluster" )

    if register_name.startswith ( "ROSC" ):
        return ( "12C", "12C.3.2", 1233, "HS IntOSC register" )

    if register_name.startswith ( "MOS" ):
        return ( "12C", "12C.4.2", 1241, "MainOSC register" )

    if register_name.startswith ( "PLL1" ):
        return ( "12C", "12C.3.4", 1236, "PLL1 register" )

    if register_name.startswith ( "CKSC_PPLLCLKS" ):
        return ( "12C", "12C.4.2", 1240, "PPLL clock source register" )

    if register_name.startswith ( "CKSC_PLL1IS" ):
        return ( "12C", "12C.3.4", 1237, "PLL1 input source register" )

    if register_name.startswith ( "CKSC_CPUCLK" ) or register_name.startswith ( "CKSC_CPUCLKS" ):
        return ( "12C", "12C.4.3.6", 1281, "CPU clock domain register" )

    if register_name.startswith ( "CKSC_AWDTAD" ):
        return ( "12C", "12C.4.3", 1240, "WDTA clock domain register" )

    if register_name.startswith ( "CKSC_ATAUJ" ):
        return ( "12C", "12C.4.3", 1240, "TAUJ clock domain register" )

    if register_name.startswith ( "CKSC_ARTCA" ) or register_name.startswith ( "CKSC_ARTCAD" ):
        return ( "12C", "12C.4.3", 1240, "RTCA clock domain register" )

    if register_name.startswith ( "CKSC_AADCA" ) or register_name.startswith ( "CKSC_AADCAS" ):
        return ( "12C", "12C.4.3", 1240, "ADCA clock domain register" )

    if register_name.startswith ( "CKSC_AFOUTS" ):
        return ( "12C", "12C.4.3", 1240, "FOUT clock domain register" )

    if register_name.startswith ( "CKSC_IPERI1S" ):
        return ( "12C", "12C.4.3", 1240, "PERI1 clock domain register" )

    if register_name.startswith ( "CKSC_IPERI2S" ):
        return ( "12C", "12C.4.3", 1240, "PERI2 clock domain register" )

    if register_name.startswith ( "CKSC_ILIN" ):
        return ( "12C", "12C.4.3", 1240, "LIN clock domain register" )

    if register_name.startswith ( "CKSC_ICANS" ):
        return ( "12C", "12C.4.3", 1240, "CAN clock domain register" )

    if register_name.startswith ( "CKSC_ICANOSCD" ):
        return ( "12C", "12C.4.3", 1240, "CANOSC clock domain register" )

    if register_name.startswith ( "CKSC_ICSIS" ):
        return ( "12C", "12C.4.3", 1240, "CSI clock domain register" )

    if register_name.startswith ( "CKSC_IIICS" ):
        return ( "12C", "12C.4.3", 1240, "IIC clock domain register" )

    return ( "12C", "12C.4", None, "CGC register" )


def extract_registers ( ):
    text = CGC_HEADER_PATH.read_text ( encoding = "utf-8" )
    matches = re.findall (
        r"#define\s+([A-Z0-9_]+)\s+\( \*\( volatile uint32_t \* \) (0x[0-9A-F]+)UL \)",
        text,
    )

    registers = [ ]
    for register_name, address_expr in matches:
        chapter, section_no, page, note = classify_register ( register_name )
        registers.append (
            (
                chapter,
                section_no,
                register_name,
                address_expr,
                page,
                note,
                SOURCE_PDF,
            )
        )

    return registers


def main ( ):
    registers = extract_registers ( )

    connection = sqlite3.connect ( DB_PATH )
    cursor = connection.cursor ( )

    cursor.execute (
        """
        CREATE TABLE IF NOT EXISTS cgc_register_addresses (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            chapter TEXT NOT NULL,
            section_no TEXT NOT NULL,
            register_name TEXT NOT NULL UNIQUE,
            address_expr TEXT NOT NULL,
            page INTEGER,
            note TEXT,
            source_pdf TEXT NOT NULL
        )
        """
    )

    cursor.execute ( "DELETE FROM cgc_register_addresses" )
    cursor.executemany (
        """
        INSERT INTO cgc_register_addresses (
            chapter,
            section_no,
            register_name,
            address_expr,
            page,
            note,
            source_pdf
        ) VALUES ( ?, ?, ?, ?, ?, ?, ? )
        """,
        registers,
    )

    connection.commit ( )
    connection.close ( )

    print ( f"stored {len ( registers )} CGC register rows into {DB_PATH}" )


if __name__ == "__main__":
    main ( )