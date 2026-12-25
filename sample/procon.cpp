// #include <pad/ps5pad.hpp>
#include <pad/procon.hpp>
#include <cstdio>
#include <vector>

using namespace pad;
using namespace std;

std::vector<std::string> button_names = {
  "B", "A", "X", "Y",
  "L", "R", "ZL", "ZR",
  "minus", "plus", "home",
  "capture", "Ls", "Rs",
  "left", "right", "up", "down"
};

std::vector<std::string> axis_names = {
  "leftX", "leftY",
  "rightX", "rightY"
};

void printButtonState(GamePad<procon::ProControllerHandler>& ps5, int id) {
  bool pushed =   ps5.pushed(id);
  bool released = ps5.released(id);
  bool pressed =  ps5.press(id);

  printf("Button %d (%s): pressed=%d, pushed=%d, released=%d\n", 
    id, button_names[id].c_str(), pressed, pushed, released);
}

int main() {
  GamePad<procon::ProControllerHandler> ps5(procon::Device::PAD_USB);

  if (!ps5.isConnected()) {
    printf("Pro Controller is not connected.\n");
    return 1;
  }

  while (ps5.isConnected()) {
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

  printf("Pro Controller disconnected.\n");

  return 0;
}