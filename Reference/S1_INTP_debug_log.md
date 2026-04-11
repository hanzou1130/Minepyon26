# S1/INTP6 デバッグ作業ログ（RH850/F1KM-S1）

更新日: 2026-03-22
対象: S1(P8_2) で LED17 が反応しない問題

## 1. 目的
- S1押下で割り込み経由のLED反応を実現する。
- 推測を排除し、マニュアル根拠と実機観測に基づいて切り分ける。

## 2. マニュアル確認で確定した事項
- S1 は `P8_2 (INTP6)`、active low、J9 1-2 で接続。
- INTP6 の割り込みチャネルは `ICU channel 128 (ICP6)`。
- `FCLA0CTLm_<name>` は 8-bit R/W アクセス。
- ICxxx レジスタ主要ビット:
  - RF: bit12
  - MK: bit7
  - TB: bit6
  - PR: bit3..0

## 3. 実施した主な対策（時系列）
1. `PORT_Read` を `PPR` 読みへ修正。
2. `main` で S1 を GPIO入力ポーリングで確認する診断を追加。
3. INTPモジュールを `src/MCAL/INTP` へ分離し、`main` へ統合。
4. `INTP_Constructor` で S1ピン初期化（兼用/方向/PU/PIBC/PIPC）を複数パターン試行。
5. `ICU channel` 候補（6/128）を検証し、最終的に 128 を主経路に固定。
6. `EnableEI()` を `main` で明示実行。
7. `ICU` のビットフィールド依存を廃止し、16-bit マスク操作へ統一。
8. `ICU_Handler` で診断カウンタを追加（到達有無の可視化）。
9. `ICU_SetRF()` を追加し、ソフト割り込みで経路自己診断を実施。
10. LCD 2行目へ診断表示追加（CH/N/F/LH）。
11. `FCLA0CTL` アクセス幅を 32-bit から 8-bit に修正（マニュアル準拠）。
12. `P8_2` 兼用番号を表解析で再確認し、`INTP_PIN_FUNCTION_NO=3` に設定。

## 4. 現在コードに反映されている状態
- `src/APP/main.c`
  - S1設定: `P8_2`, `INTP6`, `ICU channel 128`
  - `INTP_SetSense(..., ICU_EXT_SENSE_BOTH_EDGE)`
  - `EnableEI()` 実行
  - `ICU_SetRF(128)` で起動直後自己診断
  - LCD診断表示: `CH:xxx N:xxxx Fh L/H`
- `src/MCAL/INTP/INTP.c`
  - `INTP_PIN_FUNCTION_NO = 3`
  - `PORT_MODE_PERIPHERAL`, `PORT_DIR_INPUT`, `PU=1`, `PIBC=1`, `PIPC=1`
- `src/MCAL/ICU/ICU.c`
  - `ICU_NormalizeChannel`（EIICコード対応）
  - `ICU_Enable/Disable/ClrRF/SetRF` をマスク演算で実装
  - `ICU_SetExternalSense` は 8-bit RMW
  - `ICU_DiagHitCount`, `ICU_DiagLastChannel` 実装

## 5. 観測済み事実
- 実機報告: `CH=128`, `N=1`（ソフト割り込みで経路到達）。
- 一方で S1 実押下時は反応なし（継続）。

## 6. 現時点の切り分け結論
- `ICU channel 128` のディスパッチ経路自体は生きている。
- 未解決領域は「S1入力 → INTP6要因生成」側。

## 7. 次アクション候補（未実施）
- S1押下中に `FCLA0CTL6_INTPL` の raw 値変化と `P8_2` レベル変化を同時観測。
- 必要なら `ICU channel 128` の ICレジスタ生値（MK/TB/RF/PR）をLCD/メモリで連続監視。
- INTP6に関与する要因選択レジスタ（SELB系）要否を該当表の行で再確認。

## 8. 注意
- 本ログは「作業履歴保存」が目的であり、最終解決報告ではない。
- 追加検証で内容が変わる場合はこのファイルを更新する。
