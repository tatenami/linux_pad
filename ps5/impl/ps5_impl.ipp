#include <cstdint>
#include <cmath>

#include "../event_code.hpp"

namespace pad {
  namespace ps5 {
    namespace {
      // 内部でのみ使用するAxisID
      constexpr uint8_t internal_axis_crossX = 6;
      constexpr uint8_t internal_axis_crossY = 7;

      constexpr uint32_t STICK_MAX = 255;
      constexpr float RESOLUTION_ACC_PER_G = 8192.0f;
      constexpr float RESOLUTION_DEG_PER_S = 1024.0f; 

      auto is_gyro_id = [](int id) {
        return (id >= MotionAxisID::GyroX);
      };
    }

    PS5Handler::PS5Handler() {
      // input-event-codes.h の BTN_GAMEPAD 系のコードを ButtonID に変換するテーブル
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_SOUTH)] = ButtonID::cross;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_EAST)]  = ButtonID::circle;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_NORTH)] = ButtonID::triangle;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_WEST)]  = ButtonID::square;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TL)]    = ButtonID::L1;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TR)]    = ButtonID::R1;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TL2)]   = ButtonID::L2;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_TR2)]   = ButtonID::R2;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_SELECT)] = ButtonID::create;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_START)]  = ButtonID::option;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_MODE)]   = ButtonID::ps;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_THUMBL)] = ButtonID::L3;
      button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(BTN_THUMBR)] = ButtonID::R3;

      // input-event-codes.h の BTN_JOYSTICK 系のコードを ButtonID に変換するテーブル


      // input-event-codes.h の ABS 系のコードを AxisID に変換するテーブル
      abs_map_[ABS_X] = AxisID::leftX;
      abs_map_[ABS_Y] = AxisID::leftY;
      abs_map_[ABS_Z] = AxisID::L2depth;
      abs_map_[ABS_RX] = AxisID::rightX;
      abs_map_[ABS_RY] = AxisID::rightY;
      abs_map_[ABS_RZ] = AxisID::R2depth;
      abs_map_[ABS_HAT0X] = internal_axis_crossX;
      abs_map_[ABS_HAT0Y] = internal_axis_crossY;

      this->deadzone_ = default_deadzone;
    }

    void PS5Handler::handleCrossXData(int32_t val) {
      // val > 0 の場合は右，val < 0 の場合は左，val == 0 の場合は押されていない状態
      if (val > 0) {
        this->pre_crossXid_ = ButtonID::right;
        button_event_ = { .id = ButtonID::right, .state = true};
      }
      else if (val < 0)  {
        this->pre_crossXid_ = ButtonID::left;
        button_event_ = { .id = ButtonID::left, .state = true};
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

    void PS5Handler::handleCrossYData(int32_t val) {
      // val > 0 の場合は下，val < 0 の場合は上，val == 0 の場合は押されていない状態
      if (val > 0) {
        this->pre_crossXid_ = ButtonID::down;
        button_event_ = { .id = ButtonID::down, .state = true};
      }
      else if (val < 0)  {
        this->pre_crossXid_ = ButtonID::up;
        button_event_ = { .id = ButtonID::up, .state = true};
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

    void PS5Handler::handleAxisEvent() {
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

      // Stick 値の範囲を-STICK_MAX <--> STICK_MAX に拡張
      // origin: 0 ~ 255 -> -255 ~ 255
      if (id != AxisID::L2depth && id != AxisID::R2depth) {
        val = (val << 1) - STICK_MAX;
      }

      switch (id) {
        // Y軸の上側が+になるよう反転
        case (AxisID::leftY):
        case (AxisID::rightY): {
          val *= -1;
        }
        default: {
          // axis値を-1.0 <--> 1.0 に
          axis_event_.id = id;
          float fval = static_cast<float>(val) / STICK_MAX;
          if (fabs(fval) < deadzone_) 
            fval = 0.0;
          
          axis_event_.value = fval;
        }
      }
    }

    void PS5Handler::handleButtonEvent() {
      if (!IS_GAMEPAD_BUTTON(event_.code)) {
        return;
      }

      button_event_.id = button_gamepad_map_[INDEX_FROM_BTN_GAMEPAD(event_.code)];
      button_event_.state = (event_.value == 1) ? true : false;
    }

    PS5MotionHandler::PS5MotionHandler() {
      abs_map_[ABS_X] = MotionAxisID::AccelX;
      abs_map_[ABS_Y] = MotionAxisID::AccelY;
      abs_map_[ABS_Z] = MotionAxisID::AccelZ;
      abs_map_[ABS_RX] = MotionAxisID::GyroX;
      abs_map_[ABS_RY] = MotionAxisID::GyroY;
      abs_map_[ABS_RZ] = MotionAxisID::GyroZ;

      std::printf("[PS5MotionHandler] please run with 'sudo' to read event.\n");
    }

    void PS5MotionHandler::handleEvent(EventReader& reader) {
      this->event_ = reader.getEvent();

      if (event_.type != EventType::Axis)
        return;

      this->axis_event_.id = abs_map_[event_.code];

      int32_t val = event_.value;
      float fval;
      if (is_gyro_id(axis_event_.id)) {
        fval = static_cast<float>(val) / RESOLUTION_DEG_PER_S; 
      }
      else {
        fval = static_cast<float>(val) / RESOLUTION_ACC_PER_G;
      }

      this->axis_event_.value = fval;
    }
  }
}