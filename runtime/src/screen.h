// screen.h - "which screen is the game on?" Watches calls to the few game functions that identify the screen (no game code is changed):
//   fn_80053388(h, mode)   game mode switch: mode 1 builds the 0xef0-byte object with the title state machine (fn_8003C2E8), mode 2 the
//                          0x46A08-byte object whose frame is fn_8003CC08 (a menu clock; the front-end menu, judging by its frame code),
//                          4 plays the intro movies then the game, 3 the level's cut-scene movies then the game.
//                          (boot_path.md calls mode 2 "the in-game world"; the frame code says menu. Unverified until pixels are seen.)
//   fn_8003C968(p)         title object frame; the title state is the int at p+0xee4 (values seen 0,1,2; meanings unverified)
//   fn_8003CC08(p)         mode-2 object frame
// A call to one of these updates the description; describe() is safe to call from the window thread.
#pragma once
#include "ppc.h"
#include <cstdio>
#include <mutex>
#include <string>

class ScreenWatch {
public:
    explicit ScreenWatch(Cpu& cpu, bool log = false, std::function<int()> frame = {}) : cpu_(cpu), log_(log), frame_(frame) {
        // chain, do not replace, an existing hook
        prev_ = cpu.call_hook;
        cpu.call_hook = [this](u32 target, u32 caller, int kind) {
            if (target == 0x80053388u || target == 0x8003C968u || target == 0x8003CC08u) on_call(target);
            if (prev_) prev_(target, caller, kind);
        };
    }
    std::string describe() { std::lock_guard<std::mutex> lk(m_); return text_; }
private:
    void on_call(u32 target) {
        char b[96];
        if (target == 0x80053388u) snprintf(b, sizeof b, "mode switch -> %d%s", (int)cpu_.r[4], cpu_.r[4] == 1 ? " (title)" : cpu_.r[4] == 2 ? " (front-end menu?)" : "");
        else if (target == 0x8003C968u) snprintf(b, sizeof b, "title frame, state %d", (int)cpu_.mem.rd32(cpu_.r[3] + 0xee4));
        else snprintf(b, sizeof b, "mode-2 (front-end menu?) frame");
        std::lock_guard<std::mutex> lk(m_);
        if (text_ != b) { text_ = b; if (log_) fprintf(stderr, "[screen] frame %d (step %llu): %s\n", frame_ ? frame_() : -1, (unsigned long long)cpu_.steps, b); }
    }
    Cpu& cpu_; bool log_; std::function<int()> frame_; std::mutex m_; std::string text_ = "booting"; std::function<void(u32, u32, int)> prev_;
};
