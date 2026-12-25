#include <pad/ps5.hpp>
// #include "../ps5/ps5.hpp"
#include <cstdio>
#include <vector>

using namespace pad;
using namespace std;

std::vector<std::string> button_names = {
  "cross", "circle", "triangle", "square",
  "L1", "R1", "L2", "R2",
  "create", "option", "ps",
  "L3", "R3",
  "left", "right", "up", "down"
};

std::vector<std::string> axis_names = {
  "leftX", "leftY", "L2depth",
  "rightX", "rightY", "R2depth"
};

void printButtonState(GamePad<ps5::PS5Handler>& ps5, int id) {
  bool pushed =   ps5.pushed(id);
  bool released = ps5.released(id);
  bool pressed =  ps5.press(id);

  printf("Button %d (%s): pressed=%d, pushed=%d, released=%d\n", 
    id, button_names[id].c_str(), pressed, pushed, released);
}

int main() {
  GamePad<ps5::PS5Handler> ps5(ps5::Device::PAD_USB);

  if (!ps5.isConnected()) {
    printf("PS5 Controller is not connected.\n");
    return 1;
  }

  while (ps5.isConnected()) {
    // コントローラの状態を更新 (必ず呼び出す)
    ps5.update();
    
    // 全ボタンの状態を表示
    for (int i = 0; i < ps5.button_count; ++i) {
      printButtonState(ps5, i);
    }

    // 全軸の値を表示
    for (int i = 0; i < ps5.axis_count; ++i) {
      float axis_value = ps5.axisValue(i);
      printf("Axis %d (%s): %f\n", i, axis_names[i].c_str(), axis_value);
    }

    usleep(5000);
  }

  printf("PS5 Controller disconnected.\n");

  return 0;
}