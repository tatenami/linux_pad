#include <cstdint>
#include <cmath>

namespace pad {
  
  namespace procon {

    namespace {
      // 内部でのみ使用するAxisID
      constexpr uint8_t internal_axis_crossX = 4;
      constexpr uint8_t internal_axis_crossY = 5;
    }

    ProControllerHandler::ProControllerHandler() {
      // input-event-codes.h の BTN_GAMEPAD 系のコードを ButtonID に変換するテーブル
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_SOUTH)] = ButtonID::B;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_EAST)]  = ButtonID::A;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_NORTH)] = ButtonID::X;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_WEST)]  = ButtonID::Y;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TL)]    = ButtonID::L;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TR)]    = ButtonID::R;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TL2)]   = ButtonID::ZL;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TR2)]   = ButtonID::ZR;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_SELECT)] = ButtonID::minus;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_START)]  = ButtonID::plus;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_MODE)]   = ButtonID::home;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_Z)]      = ButtonID::capture;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_THUMBL)] = ButtonID::Ls;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_THUMBR)] = ButtonID::Rs; 

      // input-event-codes.h の BTN_JOYSTICK 系のコードを ButtonID に変換するテーブル
      abs_map_[ABS_X] = AxisID::leftX;
      abs_map_[ABS_Y] = AxisID::leftY;
      abs_map_[ABS_RX] = AxisID::rightX;
      abs_map_[ABS_RY] = AxisID::rightY;
      abs_map_[ABS_HAT0X] = internal_axis_crossX;
      abs_map_[ABS_HAT0Y] = internal_axis_crossY;

      this->axis_max_ = std::numeric_limits<int16_t>::max();
      this->deadzone_ = default_deadzone;
    }

    void ProControllerHandler::handleCrossXData(int32_t val) {
      if (val > 0) {
        this->pre_crossXid_ = ButtonID::right;
        button_event_ = {ButtonID::right, true};
      }
      else if (val < 0)  {
        this->pre_crossXid_ = ButtonID::left;
        button_event_ = {ButtonID::left, true};
      }
      else {
        switch (this->pre_crossXid_) {
          case (ButtonID::right): {
            button_event_.id = ButtonID::right; 
            break;
          }
          case (ButtonID::left): {
            button_event_.id = ButtonID::left;  
            break;
          }
        }
        button_event_.state = false;
      }       
    }

    void ProControllerHandler::handleCrossYData(int32_t val) {
      if (val > 0) {
        this->pre_crossXid_ = ButtonID::down;
        button_event_ = {ButtonID::down, true};
      }
      else if (val < 0)  {
        this->pre_crossXid_ = ButtonID::up;
        button_event_ = {ButtonID::up, true};
      }
      else {
        switch (this->pre_crossXid_) {
          case (ButtonID::down): {
            button_event_.id = ButtonID::down; 
            break;
          }
          case (ButtonID::up): {  
            button_event_.id = ButtonID::up;  
            break;
          }
        }
        button_event_.state = false;
      }
    }

    void ProControllerHandler::handleAxisEvent() {
      int32_t val = event_.value;
      uint8_t id  = abs_map_[event_.code];

      switch (id) {
        case (internal_axis_crossX): {
          event_.type = EventType::Button;
          handleCrossXData(val);
          return;
        }
        case (internal_axis_crossY): {
          event_.type = EventType::Button;
          handleCrossYData(val);
          return;
        }
      }

      switch (id) {
        case (AxisID::leftY):
        case (AxisID::rightY): {
          val *= -1;
        }
        default: {
          axis_event_.id = id;
          float fval = static_cast<float>(val) / axis_max_;
          if (fabs(fval) < deadzone_) fval = 0.0;
          axis_event_.value = fval;
        }
      }
    }

    void ProControllerHandler::handleButtonEvent() {
      if (!IS_GAMEPAD_BUTTON(event_.code)) {
        return;
      }

      button_event_.id = button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(event_.code)];

      switch (event_.value) {
        case 0: {
          button_event_.state = false;
          break;
        }
        case 1: {
          button_event_.state = true;
          break;
        }
      }
    }

  }

}