#include "gear_logic.h"
#include "config.h"
#include "sensors.h"
#include <Arduino.h>

// REVS_REQUIRED_X10 の算出根拠:
// docs/domain/gear.md のシフトアップ時rpm低下率（1→2:71.5%, 2→3:76.5%, 3→4:80.8%,
// 4→5:87.8%, 5→6:89.4%）から、低下量(100-ratio%)に比例させて算出した理論値。
// 1→2 を安全側アンカー(8.0revs)とし、他は低下量比でスケーリング。
// ⚠ 実車テストによる再調整が別途必要（理論値であり実測未検証）。
const uint16_t REVS_REQUIRED_X10[5] PROGMEM = { 80, 66, 54, 34, 30 };

static uint8_t currentGear;
static bool nPrev; // 前回ループのニュートラルスイッチ状態フラグ
static bool neutralEverObserved; // 起動後にニュートラルスイッチが一度でも ON になったかどうかのフラグ

namespace gear_logic {

  void init() {
    currentGear = 0;
    nPrev = false;
    neutralEverObserved = false;
  }

  void update() {
    bool nNow = sensors::isNeutralPressed();
    if (nNow && !nPrev) {
      currentGear = 0;
      neutralEverObserved = true;
    } else if (!nNow && nPrev) {
      currentGear = 1;
    }
    nPrev = nNow;
  }

  uint8_t getCurrentGear() {
    return currentGear;
  }

  bool hasNeutralBeenObserved() {
    return neutralEverObserved;
  }

  bool isQsAllowed() {
    if (sensors::isClutchPressed()) return false;
    if (!sensors::isRpmSignalAlive()) return false;
    uint16_t rpm = sensors::getRPM();
    if (rpm < QS_RPM_MIN || rpm > QS_RPM_MAX) return false;
    if (currentGear == 0 || currentGear >= 6) return false;
    return true;
  }

  uint32_t calculateCutTimeMs(uint16_t rpm) {
    if (rpm == 0) return MIN_CUT_MS;
    if (currentGear < 1 || currentGear > 5) return MIN_CUT_MS;
    uint32_t cut = (uint32_t)pgm_read_word(&REVS_REQUIRED_X10[currentGear - 1]) * 6000UL / rpm;
    if (cut < MIN_CUT_MS) cut = MIN_CUT_MS;
    if (cut > MAX_CUT_MS) cut = MAX_CUT_MS;
    return cut;
  }

  void notifyShiftCompleted() {
    if (currentGear >= 1 && currentGear < 6) {
      currentGear++;
    }
  }

  void resetNeutralObserved() {
    currentGear = 0;
    nPrev = false;
    neutralEverObserved = false;
  }

}  // namespace gear_logic
