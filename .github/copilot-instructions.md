# Copilot instructions

このリポジトリは、RH850関連の参照資料（Markdown/PDF）を保管・整理するためのものです。

## 基本方針
- 変更は「依頼された範囲だけ」に限定する（勝手に構成変更や追加機能をしない）。
- 既存ファイルのスタイル（見出し、表、用語）を尊重し、不要な整形・改行変更を避ける。
- 参照資料の内容改変は慎重に行う（誤記修正など、根拠が明確な場合のみ）。

## ファイル運用
- 新規資料は `Reference/` 配下に追加する。
- 大きなバイナリ（例: PDF）を追加/更新する場合は、必要に応じて Git LFS の利用を提案する（ただし勝手に導入しない）。

## 作業手順
- 変更前に現状確認（対象ファイル、差分、影響範囲）を行う。
- 作業後に `git status` / 必要に応じて `git diff` で確認する。
- コミット/Push は明示依頼がある場合のみ実施する。

## 文章編集ルール（Markdown）
- 章立てを崩さず、最小差分で修正する。
- 曖昧な用語は追加で確認する（例: レジスタ名、ビット定義、アドレス表記など）。
- 日本語で記述する（特段の指定がある場合を除く）。

## RH850評価ボード
RH850/F1KM-S1 Starter Kit V3

## CPU
-Renesas RH850F1KMS-1
-CPU Xtal 16MHz

##compiler
-"C:\Program Files (x86)\Renesas Electronics\CS+\CC\CC-RH\V2.07.00\bin\ccrh.exe"

""ToolChain
-"C:\Program Files (x86)\Renesas Electronics\CS+\CC\CC-RH\V2.07.00\bin"

## 1. Hardware Setup
1. Connect the **E2 Emulator** to your PC via USB.
2. Connect the **E2 Emulator** to the target board (RH850/F1KM-S1) via the 14-pin cable.
3. **Power ON** the target board.

## 2. CS+ Configuration
2. In the **Project Tree**, right-click on **Debug Tool**.
3. Select **Select Debug Tool** > **RH850 E2 Emulator**.

## 3. Connection Settings
1. Double-click **RH850 E2 Emulator (Debug Tool)** in the Project Tree.
2. Go to the **Connect Settings** tab.
3. **Main clock frequency [MHz]**: Set to `16.00` (or your board's crystal frequency).
4. **Connection interface**: Select `LPD` (Recommended) or `JTAG`.
5. **Power target from emulator**: `No` (if board has external power) or `Yes` (if powering from E2).
   - **Supply voltage**: `5V`

## 4. Connect
1. Click the **Connect** button on the toolbar (or press `F2` if configured, usually it's part of Download).
2. Or simply click **Download** (`F6`), which automatically connects, erases, and downloads the program.
