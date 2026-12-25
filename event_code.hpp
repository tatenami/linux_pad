#ifndef EVENT_CODE_H
#define EVENT_CODE_H

#include <linux/input.h>
#include <cstdint>

/* input-code-events.h の定義をベースにした種別ごとのコード数 */
constexpr uint32_t NUM_BTN_GAMEPAD_CODES  = BTN_THUMBR - BTN_GAMEPAD  + 1;
constexpr uint32_t NUM_BTN_JOYSTICK_CODES = BTN_DEAD   - BTN_JOYSTICK + 1;
// ABS_MISC 以降はゲームコントローラには使用されないと考えられるため ABS_PROFILE までを有効範囲とする
constexpr uint32_t NUM_ABS_CODES          = ABS_PROFILE + 1; 

/* イベントコード種別識別用マクロ */
#define IS_GAMEPAD_BUTTON(code)  ((code) >= BTN_GAMEPAD  && (code) <= BTN_THUMBR)
#define IS_JOYSTICK_BUTTON(code) ((code) >= BTN_JOYSTICK && (code) <= BTN_DEAD)
#define IS_ABS_AXIS(code)        ((code) <= ABS_PROFILE)

/* イベントコード -> 変換 array の index */
#define INDEX_FROM_BTN_GAMEPAD(code)  ((code) - BTN_GAMEPAD)
#define INDEX_FROM_BTN_JOYSTICK(code) ((code) - BTN_JOYSTICK)
#define INDEX_FROM_ABS(code)          (code)

#endif // EVENT_CODE_H