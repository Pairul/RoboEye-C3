#pragma once
#include <stdint.h>

// Active-high PIR input. Time comparisons remain valid across millis() rollover.
class PIRReaction {
 public:
  void begin(uint32_t now) { boot = edgeAt = now; }
  void tick(uint32_t now, bool high, bool enabled, bool suppressed) {
    if (high != raw) { raw = high; edgeAt = now; }
    if (!ready && now - boot >= 60000) ready = true;
    if (active && now - reactionAt >= 5000) active = false;
    if (!ready || !enabled || suppressed) { active = false; armed = false; return; }
    // One greeting per new LOW-to-HIGH event. No timed cooldown.
    if (!raw && now - edgeAt >= 200) armed = true;
    if (armed && raw && now - edgeAt >= 80) {
      armed = false; reactionAt = now; active = true;
    }
  }
  int mood(uint32_t now) const { return !active ? -1 : (now - reactionAt < 1000 ? 7 : (now - reactionAt < 3500 ? 14 : 8)); }
  uint32_t elapsed(uint32_t now) const { return now - reactionAt; }
  uint32_t warmupSeconds(uint32_t now) const { return ready ? 0 : (now - boot >= 60000 ? 0 : (60000 - (now - boot) + 999) / 1000); }
  bool ready = false, raw = false, active = false;
 private:
  bool armed = false;
  uint32_t boot = 0, edgeAt = 0, reactionAt = 0;
};
