#pragma once
// ピン定義
#define PIN_RPM_PULSE 3 // D3 rpm信号入力
#define PIN_SHIFT_SW 5 // D5 シフトロッドSW
#define PIN_CLUTCH_SW 6 // D6 クラッチSW
#define PIN_NEUTRAL_SW 4 // D4 ニュートラルSW
#define PIN_CUT_OUTPUT 8 // D8 点火カット出力
#define PIN_STATUS_LED 7 // D7 状態LED

// rpm
#define QS_RPM_MIN 3000
#define QS_RPM_MAX 8500
#define RPM_AVG_SAMPLES 4
static_assert((RPM_AVG_SAMPLES & (RPM_AVG_SAMPLES - 1)) == 0, "RPM_AVG_SAMPLES must be a power of 2 (used as bitmask in & (RPM_AVG_SAMPLES - 1))");
#define RPM_TIMEOUT_MS 100

// RPM ISR ノイズ対策
// 周期がこの値未満のパルスは物理的にあり得ない回転数（約10,000rpm相当）として破棄する。
// レブリミット9,000rpmに対して安全マージンを持たせた閾値。
#define RPM_MIN_PLAUSIBLE_PERIOD_US 6000UL

// カット時間
#define MIN_CUT_MS 40
#define MAX_CUT_MS 120
// 1→2, 2→3, 3→4, 4→5, 5→6 の遷移に対応。gear (1..5) から REVS_REQUIRED_X10[gear-1]。
// revs_required を ×10 して整数化（AVR の浮動小数を回避）。PROGMEM で Flash に配置。
// 値は docs/domain/gear.md のギア比変化率（シフトアップ時のrpm低下率）から算出した理論値であり、
// 実車テストによる再調整が別途必要。
#include <avr/pgmspace.h>
extern const uint16_t REVS_REQUIRED_X10[5] PROGMEM;

// タイミング
#define SHIFT_DEBOUNCE_MS 5
#define SWITCH_DEBOUNCE_MS 20 // クラッチ・N用
#define COOLDOWN_MS 300

// デバッグ
#define DEBUG_MODE  // 本番ビルドではコメントアウト
