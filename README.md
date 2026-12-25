# Linux GamePad Library

Linux でゲームコントローラの情報を取得する C++ ライブラリ

## 概要
 - 本ライブラリは，ゲームコントローラのデバイスファイル (`/dev/input/eventX`) からイベントを取得する
 - コントローラごとのヘッダファイルを提供する

## 特徴
 - ボタンの状態変化 (push / release) の取得
 - スティックの変化範囲の正規化 (range: -1.0f ~ 1.0f)

## requirements
 - C++ 対応コンパイラ (support C++20)
 - cmake
 - make

## インストール
`install.sh` を実行する

以下の処理を実行
 - ライブラリのビルド
 - ビルドしたライブラリのインストール
 - ライブラリキャッシュの更新
 - udev の `.rules` のインストール  

既定では，ヘッダファイルは `/usr/local/include/pad/`，共有ライブラリは
`/usr/local/lib/libgamepad.so` にインストールされる．

コントローラごとの公開ヘッダは `pad/` 直下に配置される．

 - PS5: `pad/ps5.hpp`
 - Pro Controller: `pad/procon.hpp`

各コントローラのボタン・スティック一覧と，各名称に対応する ID は
[コントローラのボタン・スティック ID 対応表](CONTROLLER_IDS.md) を参照。

## デバイスファイルのパス

`/dev/input/event*` は接続ごとに変わるため，コントローラごとのヘッダでは，
udev rules が作成するシンボリックリンクの固定パスを `pad::<コントローラ>::Device`
名前空間内の変数として用意している．udev rules は接続方式やデバイス名を判定し，
`/dev/evdev_*` にシンボリックリンクを作成する．

| コントローラ | ヘッダ上の変数 | デバイスパス | udev rules のシンボリックリンク名 | 意味 |
| --- | --- | --- | --- | --- |
| PS5（USB・本体） | `ps5::Device::PAD_USB` | `/dev/evdev_ds_usb` | `evdev_ds_usb` | USB 接続した DualSense 本体の入力 |
| PS5（Bluetooth・本体） | `ps5::Device::PAD_BT` | `/dev/evdev_ds_bt` | `evdev_ds_bt` | Bluetooth 接続した DualSense 本体の入力 |
| PS5（USB・モーションセンサー） | `ps5::Device::MOTION_USB` | `/dev/evdev_ds_motion_usb` | `evdev_ds_motion_usb` | USB 接続した DualSense のモーションセンサー入力 |
| PS5（Bluetooth・モーションセンサー） | `ps5::Device::MOTION_BT` | `/dev/evdev_ds_motion_bt` | なし（現行 rules に対応するルールなし） | Bluetooth モーションセンサー用としてヘッダに用意されたパス。現行の `99-linux_evdev_gamepad.rules` はこのシンボリックリンクを作成しない |
| Nintendo Switch Pro Controller（USB） | `procon::Device::PAD_USB` | `/dev/evdev_procon_usb` | `evdev_procon_usb` | USB 接続した Pro Controller の入力 |
| Nintendo Switch Pro Controller（Bluetooth） | `procon::Device::PAD_BT` | `/dev/evdev_procon_bt` | `evdev_procon_bt` | Bluetooth 接続した Pro Controller の入力 |

シンボリックリンク先は接続ごとの `/dev/input/event*` を示す．規則上の固定名を
ヘッダの変数経由で利用することで，機器が接続されたときに割り当てられる
`event*` 番号が変わっても同じパスで本体またはモーションセンサーにアクセスできる．

`99-linux_evdev_gamepad.rules` をインストール後は，udev の再読込と rules の適用が必要．
`install.sh` を実行するとインストール処理と併せて再読込・適用を行う．

## 使い方
### サンプルプログラム

ルート直下の `sample/` に，各コントローラの状態を表示するサンプルがある．

 - `sample/ps5.cpp`: PS5 コントローラのボタンおよびスティックの状態を表示する
 - `sample/procon.cpp`: Nintendo Switch Pro Controller のボタンおよびスティックの状態を表示する

ライブラリをインストールした後，リポジトリのルートで次のコマンドによりコンパイルできる．

```bash
g++ -std=c++20 -o sample_ps5 sample/ps5.cpp -lgamepad
g++ -std=c++20 -o sample_procon sample/procon.cpp -lgamepad
```

実行ファイルはリポジトリのルートに `sample_ps5` と `sample_procon` として作成される．

### サンプルコード
```cpp
// pad/ の各コントローラ用ライブラリを include
#include <pad/ps5.hpp>
#include <cstdio>
#include <unistd.h>

// コントローラに関連する処理は "pad" という名前空間に記述
// pad 以下に各コントローラの名前空間
// pad
// -- ps5
// -- procon 
using namespace pad;
using namespace std;

int main() {
  // GamePad クラスのテンプレートにはコントローラに対応したハンドラの型を指定
  // デバイスファイルのパスを引数として初期化
  //   /dev/input/eventX 直接指定でも可
  GamePad<ps5::PS5Handler> ps5(ps5::Device::PAD_USB);

  if (!ps5.isConnected()) {
    printf("[ERROR] Failed to connect controller.\n");
    return 1;
  }

  while (ps5.isConnected()) {
    ps5.update(); // イベントの取得，情報を更新

    // 各ボタン・スティックのIDにより値や情報を取得する
    float x = ps5.axisValue(ps5::AxisID::leftX);
    float y = ps5.axisValue(ps5::AxisID::leftY);

    printf("x: %f y: %f\n", x, y);

    if (ps5.pushed(ps5::ButtonID::option))
      break;

    // 1ms ほどのスリープが望ましい
    usleep(1000);
  }

  return 0;
}

```

### コンパイル
```bash
g++ -std=c++20 -o main main.cpp -lgamepad
```
`-lgamepad` のリンクオプションにより，共通処理を含む共有ライブラリをリンクする．
PS5 や Pro Controller 固有の処理は，各コントローラのヘッダから読み込まれる．

Nintendo プロコンを使用する場合は `#include <pad/procon.hpp>` を指定し，
`GamePad<procon::ProControllerHandler>` を使用する．

## 備考
 - その他コントローラの追加を予定