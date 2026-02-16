import sqlite3
from pathlib import Path


def main():
    root = Path(__file__).resolve().parents[1]
    db_path = root / "Database" / "RH850F1KMS-1.DB"

    conn = sqlite3.connect(str(db_path))
    try:
        cursor = conn.cursor()
        tables = cursor.execute(
            "SELECT name FROM sqlite_master WHERE type='table' ORDER BY name"
        ).fetchall()
        count = cursor.execute("SELECT COUNT(*) FROM sections").fetchone()[0]
        rows = cursor.execute(
            """
            SELECT section_number, section_title, start_page
            FROM sections
            ORDER BY id
            LIMIT 10
            """
        ).fetchall()
        pin_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM cpu_pins
            WHERE cpu_name = 'RH850/F1KM-S1' AND package_name = '100-Pin LQFP'
            """
        ).fetchone()[0]
        pin_head = cursor.execute(
            """
            SELECT pin_no, primary_pin
            FROM cpu_pins
            WHERE cpu_name = 'RH850/F1KM-S1' AND package_name = '100-Pin LQFP'
            ORDER BY pin_no
            LIMIT 8
            """
        ).fetchall()
        pin_tail = cursor.execute(
            """
            SELECT pin_no, primary_pin
            FROM cpu_pins
            WHERE cpu_name = 'RH850/F1KM-S1' AND package_name = '100-Pin LQFP'
            ORDER BY pin_no DESC
            LIMIT 3
            """
        ).fetchall()
        fn_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM cpu_pin_functions
            WHERE cpu_name = 'RH850/F1KM-S1' AND package_name = '100-Pin LQFP' AND source_table = '2C.5'
            """
        ).fetchone()[0]
        fn_head = cursor.execute(
            """
            SELECT pin_name, io_type
            FROM cpu_pin_functions
            WHERE cpu_name = 'RH850/F1KM-S1' AND package_name = '100-Pin LQFP' AND source_table = '2C.5'
            ORDER BY id
            LIMIT 8
            """
        ).fetchall()
        ostm_section_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_sections
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_register_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_registers
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_signal_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_signals
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_register_head = cursor.execute(
            """
            SELECT section_no, register_name, page
            FROM ostm_registers
            WHERE chapter = '30'
            ORDER BY id
            LIMIT 5
            """
        ).fetchall()
        ostm_procedure_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_procedures
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_procedure_head = cursor.execute(
            """
            SELECT section_no, step_no, step_text
            FROM ostm_procedures
            WHERE chapter = '30'
            ORDER BY section_no, step_no
            LIMIT 6
            """
        ).fetchall()
        ostm_address_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_register_addresses
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_bit_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM ostm_register_bits
            WHERE chapter = '30'
            """
        ).fetchone()[0]
        ostm_address_head = cursor.execute(
            """
            SELECT register_name, address_expr
            FROM ostm_register_addresses
            WHERE chapter = '30'
            ORDER BY id
            LIMIT 5
            """
        ).fetchall()
        ostm_bit_head = cursor.execute(
            """
            SELECT register_name, bit_no, rw
            FROM ostm_register_bits
            WHERE chapter = '30'
            ORDER BY id
            LIMIT 12
            """
        ).fetchall()
        taud_section_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_sections
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_register_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_registers
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_signal_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_signals
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_procedure_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_procedures
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_register_head = cursor.execute(
            """
            SELECT section_no, register_name, page
            FROM taud_registers
            WHERE chapter = '32'
            ORDER BY id
            LIMIT 5
            """
        ).fetchall()
        taud_address_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_register_addresses
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_bit_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM taud_register_bits
            WHERE chapter = '32'
            """
        ).fetchone()[0]
        taud_address_head = cursor.execute(
            """
            SELECT register_name, address_expr
            FROM taud_register_addresses
            WHERE chapter = '32'
            ORDER BY id
            LIMIT 5
            """
        ).fetchall()
        taud_bit_head = cursor.execute(
            """
            SELECT register_name, bit_no, rw
            FROM taud_register_bits
            WHERE chapter = '32'
            ORDER BY id
            LIMIT 12
            """
        ).fetchall()
        port_address_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM port_register_addresses
            WHERE chapter = '2C/5'
            """
        ).fetchone()[0]
        port_sequence_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM port_protection_sequences
            WHERE chapter = '2C/5'
            """
        ).fetchone()[0]
        port_cluster_count = cursor.execute(
            """
            SELECT COUNT(*)
            FROM port_protection_clusters
            WHERE chapter = '2C/5'
            """
        ).fetchone()[0]
        port_address_head = cursor.execute(
            """
            SELECT register_name, address_expr
            FROM port_register_addresses
            WHERE chapter = '2C/5'
            ORDER BY id
            LIMIT 8
            """
        ).fetchall()
        port_sequence_head = cursor.execute(
            """
            SELECT section_no, step_no, step_text
            FROM port_protection_sequences
            WHERE chapter = '2C/5'
            ORDER BY section_no, step_no
            LIMIT 8
            """
        ).fetchall()
        port_cluster_head = cursor.execute(
            """
            SELECT cluster_id, port_group, command_register, status_register
            FROM port_protection_clusters
            WHERE chapter = '2C/5'
            ORDER BY cluster_id, port_group
            LIMIT 8
            """
        ).fetchall()
    finally:
        conn.close()

    print(f"db: {db_path}")
    print(f"tables: {tables}")
    print(f"sections: {count}")
    for row in rows:
        print(row)
    print(f"cpu_pins(100-Pin LQFP): {pin_count}")
    print(f"cpu_pins head: {pin_head}")
    print(f"cpu_pins tail: {pin_tail}")
    print(f"cpu_pin_functions(2C.5): {fn_count}")
    print(f"cpu_pin_functions head: {fn_head}")
    print(f"ostm_sections(ch30): {ostm_section_count}")
    print(f"ostm_registers(ch30): {ostm_register_count}")
    print(f"ostm_signals(ch30): {ostm_signal_count}")
    print(f"ostm_registers head: {ostm_register_head}")
    print(f"ostm_procedures(ch30): {ostm_procedure_count}")
    print(f"ostm_procedures head: {ostm_procedure_head}")
    print(f"ostm_register_addresses(ch30): {ostm_address_count}")
    print(f"ostm_register_bits(ch30): {ostm_bit_count}")
    print(f"ostm_register_addresses head: {ostm_address_head}")
    print(f"ostm_register_bits head: {ostm_bit_head}")
    print(f"taud_sections(ch32): {taud_section_count}")
    print(f"taud_registers(ch32): {taud_register_count}")
    print(f"taud_signals(ch32): {taud_signal_count}")
    print(f"taud_procedures(ch32): {taud_procedure_count}")
    print(f"taud_registers head: {taud_register_head}")
    print(f"taud_register_addresses(ch32): {taud_address_count}")
    print(f"taud_register_bits(ch32): {taud_bit_count}")
    print(f"taud_register_addresses head: {taud_address_head}")
    print(f"taud_register_bits head: {taud_bit_head}")
    print(f"port_register_addresses(ch2C/5): {port_address_count}")
    print(f"port_protection_sequences(ch2C/5): {port_sequence_count}")
    print(f"port_protection_clusters(ch2C/5): {port_cluster_count}")
    print(f"port_register_addresses head: {port_address_head}")
    print(f"port_protection_sequences head: {port_sequence_head}")
    print(f"port_protection_clusters head: {port_cluster_head}")


if __name__ == "__main__":
    main()