# コントローラのボタン・スティック ID 対応表

この表では，ライブラリからボタンを取得する場合の `ButtonID` と，
スティック・トリガーなどの軸を取得する場合の `AxisID` を示す。

## PS5 コントローラ

### ボタン

| 入力 | 名前空間上の名前 | ID |
| --- | --- | ---: |
| Cross（×） | `ps5::ButtonID::cross` | 0 |
| Circle（○） | `ps5::ButtonID::circle` | 1 |
| Triangle（△） | `ps5::ButtonID::triangle` | 2 |
| Square（□） | `ps5::ButtonID::square` | 3 |
| L1 | `ps5::ButtonID::L1` | 4 |
| R1 | `ps5::ButtonID::R1` | 5 |
| L2 | `ps5::ButtonID::L2` | 6 |
| R2 | `ps5::ButtonID::R2` | 7 |
| Create | `ps5::ButtonID::create` | 8 |
| Option | `ps5::ButtonID::option` | 9 |
| PS | `ps5::ButtonID::ps` | 10 |
| L3（左スティック押し込み） | `ps5::ButtonID::L3` | 11 |
| R3（右スティック押し込み） | `ps5::ButtonID::R3` | 12 |
| 十字キー左 | `ps5::ButtonID::left` | 13 |
| 十字キー右 | `ps5::ButtonID::right` | 14 |
| 十字キー上 | `ps5::ButtonID::up` | 15 |
| 十字キー下 | `ps5::ButtonID::down` | 16 |

### スティック・トリガー軸

| 入力 | 名前空間上の名前 | ID |
| --- | --- | ---: |
| 左スティック水平（X） | `ps5::AxisID::leftX` | 0 |
| 左スティック垂直（Y） | `ps5::AxisID::leftY` | 1 |
| L2 深度 | `ps5::AxisID::L2depth` | 2 |
| 右スティック水平（X） | `ps5::AxisID::rightX` | 3 |
| 右スティック垂直（Y） | `ps5::AxisID::rightY` | 4 |
| R2 深度 | `ps5::AxisID::R2depth` | 5 |

## Nintendo Switch Pro Controller

### ボタン

| 入力 | 名前空間上の名前 | ID |
| --- | --- | ---: |
| B | `procon::ButtonID::B` | 0 |
| A | `procon::ButtonID::A` | 1 |
| X | `procon::ButtonID::X` | 2 |
| Y | `procon::ButtonID::Y` | 3 |
| L | `procon::ButtonID::L` | 4 |
| R | `procon::ButtonID::R` | 5 |
| ZL | `procon::ButtonID::ZL` | 6 |
| ZR | `procon::ButtonID::ZR` | 7 |
| -（マイナス） | `procon::ButtonID::minus` | 8 |
| +（プラス） | `procon::ButtonID::plus` | 9 |
| HOME | `procon::ButtonID::home` | 10 |
| Capture | `procon::ButtonID::capture` | 11 |
| 左スティック押し込み（L3 相当） | `procon::ButtonID::Ls` | 12 |
| 右スティック押し込み（R3 相当） | `procon::ButtonID::Rs` | 13 |
| 十字キー左 | `procon::ButtonID::left` | 14 |
| 十字キー右 | `procon::ButtonID::right` | 15 |
| 十字キー上 | `procon::ButtonID::up` | 16 |
| 十字キー下 | `procon::ButtonID::down` | 17 |

### スティック軸

| 入力 | 名前空間上の名前 | ID |
| --- | --- | ---: |
| 左スティック水平（X） | `procon::AxisID::leftX` | 0 |
| 左スティック垂直（Y） | `procon::AxisID::leftY` | 1 |
| 右スティック水平（X） | `procon::AxisID::rightX` | 2 |
| 右スティック垂直（Y） | `procon::AxisID::rightY` | 3 |

Pro Controller の十字キーは入力軸として内部で処理されるが、ライブラリ上は
`ButtonID::left`、`right`、`up`、`down` として扱える。

## PS5 モーションセンサー

モーションセンサーを使う場合は、以下の `MotionAxisID` を利用する。

| 入力 | 名前空間上の名前 | ID |
| --- | --- | ---: |
| 加速度 X | `ps5::MotionAxisID::AccelX` | 0 |
| 加速度 Y | `ps5::MotionAxisID::AccelY` | 1 |
| 加速度 Z | `ps5::MotionAxisID::AccelZ` | 2 |
| ジャイロ X | `ps5::MotionAxisID::GyroX` | 3 |
| ジャイロ Y | `ps5::MotionAxisID::GyroY` | 4 |
| ジャイロ Z | `ps5::MotionAxisID::GyroZ` | 5 |
