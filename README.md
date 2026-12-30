# cp-library

AtCoder（C++）用の自作ライブラリです。

AtCoder の生成AI対策ルールでは、コンテスト前に生成AIを使って作成したコードを使う場合、コンテスト開始前に Web 上に公開し、提出に参照 URL を付けることが求められています。このリポジトリはそのための公開場所です。

## 構成

- `template.hpp` — すべての解答の先頭に入れているテンプレート（マクロ・入出力ヘルパ）
- `debug.hpp` — 手元で実行するときだけ `template.hpp` が読み込むデバッグ用のヘッダ（`SHOW(...)`・`_GLIBCXX_DEBUG`）。ジャッジでは `ONLINE_JUDGE` が定義されているので読み込まれず、提出には含めていません
- `ds/` `graph/` `string/` `math/` `geom/` `misc/` — ライブラリ本体

ライブラリのコードは `template.hpp` のマクロ（`ll`, `rep` など）と AtCoder Library を前提にしています。
`// @sample` の下のコメントは、解答側で定義するもの（`S`・`op`・`e` など）の見本で、実際の提出には含めていません。
