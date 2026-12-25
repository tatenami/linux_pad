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

void printButtonState(GamePad<procon::ProControllerHandler>& procon, int id) {
  bool pushed =   procon.pushed(id);
  bool released = procon.released(id);
  bool pressed =  procon.press(id);

  printf("Button %d (%s): pressed=%d, pushed=%d, released=%d\n", 
    id, button_names[id].c_str(), pressed, pushed, released);
}

int main() {
  GamePad<procon::ProControllerHandler> procon(procon::Device::PAD_USB);

  if (!procon.isConnected()) {
    printf("Pro Controller is not connected.\n");
    return 1;
  }

  while (procon.isConnected()) {
    procon.update();

    // 全ボタンの状態を表示
    for (int i = 0; i < procon.button_count; ++i) {
      printButtonState(procon, i);
    }

    // 全軸の値を表示
    for (int i = 0; i < procon.axis_count; ++i) {
      float axis_value = procon.axisValue(i);
      printf("Axis %d (%s): %f\n", i, axis_names[i].c_str(), axis_value);
    }

    usleep(5000);
  }

  printf("Pro Controller disconnected.\n");

  return 0;
}