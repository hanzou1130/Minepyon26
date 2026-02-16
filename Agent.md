#CPU
CPU Renesas R7F701684 RH850F1KMS-1 100pin
CPU Xtal 16MHz

##compiler
-"C:\Program Files (x86)\Renesas Electronics\CS+\CC\CC-RH\V2.07.00\bin\ccrh.exe"

""ToolChain
-"C:\Program Files (x86)\Renesas Electronics\CS+\CC\CC-RH\V2.07.00\bin"

##Language
Language C99

##reference
REN_r01uh0684jj0130-rh850f1kh-rh850f1km_MAH_20210930.pdf
r12ut0004ed0110-rh850f1km-s1.pdf

##実装規則
Database直下の.DBとReference直下の.pdfを参照すること
CODEはTOKENごとにspaceを1つ挿入する
Line Commentは80Columnに//形式で挿入する
暗黙のincludeはしない。明示的にincludeする
CPUに対応するデバイスドライバはVMT実体を実装する
汎用化classは純粋仮想化classとして実装する
関数の前には既存形式のブロックコメントを挿入すること
headerのsignatureでは関数名の先頭位置を揃えること
headerのsignatureでは「(」の位置を揃えること
「(」「,」「)」の前後はTOKEN間1つのspaceで記述すること
整形のみの変更でもビルド確認（cmake --build build --config Debug --parallel 4）を行うこと