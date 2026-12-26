// shell_aurora.cpp - Aurora window + frame loop pieces (plan step 4). GX output is a clear colour that changes with the frame
// counter, so a still window means the game stopped, not that nothing is drawn yet (the GX bridge is step 5).
#include "shell.h"
#include "platform.h"
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>
#include <aurora/imgui.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <SDL3/SDL_scancode.h>
#include <mutex>
#include <cstring>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_messagebox.h>
#include <cmath>
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <chrono>
#include <regex>
#include <thread>
#include <vector>
#include <cstdio>
#include <sys/stat.h>
#include <ctime>
#include <cfloat>
#include <atomic>
#include <cstdlib>

namespace {
#ifdef __APPLE__
const char* const kPictureKeys = "F9 / Cmd+G"; const char* const kQuitLabel = "Quit to Launcher";
#else
const char* const kPictureKeys = "F9 / Ctrl+G"; const char* const kQuitLabel = "Quit";
#endif
bool g_starting = false;   // inside shell::init: a fatal error means that no window could be opened
void log_cb(AuroraLogLevel level, const char* module, const char* message, unsigned int) {
    static const char* names[] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};
    // the game probes its save files (Tak2a/b/c.sav) on every card scan; a missing one is the normal "no save yet" answer, not an error
    if (level == LOG_ERROR && module && strcmp(module, "aurora::card") == 0 && message && strncmp(message, "Failed to open file", 18) == 0) level = LOG_INFO;
    fprintf(level >= LOG_ERROR ? stderr : stdout, "[%s: %s;%s]\n", names[level], module, message);
#ifndef __APPLE__
    if (g_starting) {   // the reason comes as an error, before the fatal "Error creating window"
        static std::string reason; if (level == LOG_ERROR) reason = message;
        if (level == LOG_FATAL) {
            const bool display = reason.find("initializing SDL") == std::string::npos;
            const std::string t = display ? "The game cannot start: no usable graphics driver was found (" + (reason.empty() ? std::string(message) : reason) + "). It needs a graphics card with a Vulkan driver; vulkaninfo tells whether there is one."
                                          : "The game cannot start: there is no desktop to open its window on (" + reason + "). Start it from a Wayland or X11 session.";
            fprintf(stderr, "tak2: %s\n", t.c_str()); fflush(nullptr); if (display) ::shell::error_box(t);
            _Exit(1);
        }
    }
#endif
    if (level == LOG_FATAL && message && (strstr(message, "Device lost") || strstr(message, "SURFACE_LOST"))) {   // nothing in the game is wrong: no core dump
        fprintf(stderr, "tak2: The window or the graphics driver went away, so the game ended. What was saved to the memory card or a save state is kept.\n"); fflush(nullptr); _Exit(1); }
    if (level == LOG_FATAL) { fprintf(stderr, "tak2: The renderer stopped the game: %s What was saved to the memory card or a save state is kept.\n", message); fflush(stdout); abort(); }
}
bool g_paused = false, g_quit = false;

// ---- touch controls (iOS / Android, or `--touch` anywhere): a virtual stick on the left, buttons on the right, drawn over the 640x480 game picture ----
bool g_touch = false;
struct TouchBtn { const char* name; unsigned mask; float cx, cy, r; unsigned col; };   // positions in 640x480 game coordinates
const TouchBtn kTouchBtns[] = {
    {"A", 0x0100, 560, 330, 44, 0x30C050}, {"B", 0x0200, 490, 385, 30, 0xD04040}, {"X", 0x0400, 625, 280, 26, 0xB0B0B0}, {"Y", 0x0800, 520, 270, 26, 0xB0B0B0},
    {"Z", 0x0010, 600, 215, 22, 0x4060D0}, {"START", 0x1000, 320, 455, 24, 0x909090}};
const float kStickCx = 110, kStickCy = 360, kStickR = 78;
struct Finger { long long id; float x, y; };     // x, y in game coordinates
std::vector<Finger> g_fingers; std::mutex g_touchm; int g_win_w = 960, g_win_h = 720;
void touch_event(const SDL_Event& ev) {
    if (ev.type != SDL_EVENT_FINGER_DOWN && ev.type != SDL_EVENT_FINGER_MOTION && ev.type != SDL_EVENT_FINGER_UP && ev.type != SDL_EVENT_FINGER_CANCELED) return;
    std::lock_guard<std::mutex> lk(g_touchm);
    long long id = (long long)ev.tfinger.fingerID; float x = ev.tfinger.x * 640.f, y = ev.tfinger.y * 480.f;
    for (size_t i = 0; i < g_fingers.size(); i++) if (g_fingers[i].id == id) { g_fingers.erase(g_fingers.begin() + i); break; }
    if (ev.type == SDL_EVENT_FINGER_DOWN || ev.type == SDL_EVENT_FINGER_MOTION) g_fingers.push_back({id, x, y});
}
// applies the touch state on top of the PAD state `b` (12-byte PADStatus layout, big-endian button word in b[0..1])
void touch_apply(unsigned char* b) {
    std::lock_guard<std::mutex> lk(g_touchm);
    unsigned btn = (b[0] << 8) | b[1];
    for (auto& f : g_fingers) {
        for (auto& t : kTouchBtns) { float dx = f.x - t.cx, dy = f.y - t.cy; if (dx * dx + dy * dy <= t.r * t.r * 1.6f) btn |= t.mask; }
        float dx = f.x - kStickCx, dy = f.y - kStickCy;
        if (f.x < 260 && dx * dx + dy * dy < kStickR * kStickR * 4.f) {   // the stick follows a finger anywhere in the left zone near it
            float len = sqrtf(dx * dx + dy * dy); if (len > kStickR) { dx *= kStickR / len; dy *= kStickR / len; }
            b[2] = (unsigned char)(signed char)(dx / kStickR * 100.f); b[3] = (unsigned char)(signed char)(-dy / kStickR * 100.f);
        }
    }
    b[0] = (btn >> 8) & 0x1f; b[1] = btn & 0xff;
}
void draw_touch_overlay() {   // ImGui foreground draw list (Aurora runs the ImGui frame around aurora_begin_frame/end_frame); mixing GX API calls with the raw game stream clashes
    ImDrawList* dl = ImGui::GetForegroundDrawList(); ImVec2 ds = ImGui::GetIO().DisplaySize;
    float sc = std::min(ds.x / 640.f, ds.y / 480.f), ox = (ds.x - 640.f * sc) * 0.5f, oy = (ds.y - 480.f * sc) * 0.5f;
    auto P = [&](float x, float y) { return ImVec2(ox + x * sc, oy + y * sc); };
    auto C = [](unsigned rgb, unsigned a) { return IM_COL32(rgb >> 16, rgb >> 8 & 255, rgb & 255, a); };
    dl->AddCircleFilled(P(kStickCx, kStickCy), kStickR * sc, C(0x808080, 70), 32);
    float sx = kStickCx, sy = kStickCy;
    { std::lock_guard<std::mutex> lk(g_touchm); for (auto& f : g_fingers) { float dx = f.x - kStickCx, dy = f.y - kStickCy; if (f.x < 260 && dx * dx + dy * dy < kStickR * kStickR * 4.f) { float len = sqrtf(dx * dx + dy * dy); if (len > kStickR) { dx *= kStickR / len; dy *= kStickR / len; } sx = kStickCx + dx; sy = kStickCy + dy; } } }
    dl->AddCircleFilled(P(sx, sy), 34 * sc, C(0xD0D0D0, 130), 24);
    for (auto& t : kTouchBtns) { dl->AddCircleFilled(P(t.cx, t.cy), t.r * sc, C(t.col, 120), 24); ImVec2 tp = P(t.cx, t.cy); ImVec2 ts = ImGui::CalcTextSize(t.name); dl->AddText(ImVec2(tp.x - ts.x * 0.5f, tp.y - ts.y * 0.5f), IM_COL32(255, 255, 255, 220), t.name); }
}
constexpr int kPads = PAD_MAX_CONTROLLERS;
std::mutex g_padm; unsigned char g_pad[kPads][12] = {};   // the PADStatus of the four ports
std::mutex g_hudm; std::string g_hud; std::chrono::steady_clock::time_point g_hud_until; bool g_hud_timed = false;
std::atomic<int> g_state_req{0}; std::atomic<int> g_state_slot{1};   // F5 save / F8 load the current slot, F6/F7 previous/next slot (8 slots)
static void slot_step(int d) { int v = g_state_slot.load() + d; if (v < 1) v = 8; if (v > 8) v = 1; g_state_slot = v; ::shell::set_hud_timed("Save slot " + std::to_string(v), 1.5); }
static const auto g_shell_t0 = std::chrono::steady_clock::now();
static bool g_pad_back = false;   // controller combo: hold Back/Create/Share, then R1 = save, L1 = load, D-pad left/right = slot
static void note_req(int r) { if (r == 2) fprintf(stderr, "[statekey] load requested t=%.0f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - g_shell_t0).count()); else if (r == 1) fprintf(stderr, "[statekey] save requested t=%.0f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - g_shell_t0).count()); }
void key_event(const SDL_Event& ev) {
    if (::shell::menu_event(ev)) return;
    if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || ev.type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
        bool down = ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        static bool combo_used = false;
        if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) { if (down) combo_used = false; else if (g_pad_back && !combo_used) ::shell::menu_toggle_from_pad(); g_pad_back = down; return; }   // a Back tap alone opens / closes the pause menu
        if (!down || !g_pad_back) return;
        combo_used = true;
        switch (ev.gbutton.button) {
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: g_state_req = 1; note_req(1); break;
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: g_state_req = 2; note_req(2); break;
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: slot_step(-1); break;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: slot_step(1); break;
        default: break;
        }
        return;
    }
    if (ev.type != SDL_EVENT_KEY_DOWN || ev.key.repeat) return;
    bool cmd = (ev.key.mod & (SDL_KMOD_GUI | SDL_KMOD_CTRL)) != 0;   // Cmd on a Mac (Ctrl elsewhere): no Fn needed
    switch (ev.key.scancode) {
    case SDL_SCANCODE_F5: g_state_req = 1; note_req(1); break;
    case SDL_SCANCODE_F8: g_state_req = 2; note_req(2); break;
    case SDL_SCANCODE_F6: slot_step(-1); break;
    case SDL_SCANCODE_F7: slot_step(1); break;
    case SDL_SCANCODE_S: if (cmd) g_state_req = 1; note_req(1); break;
    case SDL_SCANCODE_L: if (cmd) g_state_req = 2; note_req(2); break;
    case SDL_SCANCODE_F9: ::shell::toggle_picture(); break;
    case SDL_SCANCODE_F11: ::shell::toggle_fullscreen(); break;
    case SDL_SCANCODE_G: if (cmd) ::shell::toggle_picture(); break;
    case SDL_SCANCODE_LEFTBRACKET: if (cmd) slot_step(-1); break;
    case SDL_SCANCODE_RIGHTBRACKET: if (cmd) slot_step(1); break;
    default:
        if (cmd && ev.key.scancode >= SDL_SCANCODE_1 && ev.key.scancode <= SDL_SCANCODE_8) { g_state_slot = 1 + (ev.key.scancode - SDL_SCANCODE_1); ::shell::set_hud_timed("Save slot " + std::to_string(g_state_slot.load()), 1.5); }
        break;
    }
}
void draw_hud() { std::string t; { std::lock_guard<std::mutex> lk(g_hudm); if (g_hud_timed && std::chrono::steady_clock::now() > g_hud_until) { g_hud.clear(); g_hud_timed = false; } t = g_hud; } if (t.empty()) return; ImDrawList* dl = ImGui::GetForegroundDrawList(); ImVec2 sz = ImGui::CalcTextSize(t.c_str()); dl->AddRectFilled(ImVec2(6, 6), ImVec2(14 + sz.x, 14 + sz.y), IM_COL32(0, 0, 0, 160)); dl->AddText(ImVec2(10, 10), IM_COL32(255, 255, 80, 255), t.c_str()); }
}

#ifdef __APPLE__
void mac_install_menu(const char* saves_dir);
void mac_count_drawables(); int mac_drawables_shown(); int mac_drawables_never_shown();
#endif
namespace shell {
void set_present_skip(bool skip) { aurora_set_present_skip(skip); }
void set_present_time(std::chrono::steady_clock::time_point t) { aurora_set_present_time(std::chrono::duration_cast<std::chrono::nanoseconds>(t.time_since_epoch()).count()); }
std::chrono::nanoseconds render_time() { return std::chrono::nanoseconds(aurora_render_time()); }
double ms_since_start() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - g_shell_t0).count(); }
void inject_key(const std::string& name) {
    SDL_Scancode sc = SDL_SCANCODE_UNKNOWN; SDL_Keymod mod = SDL_KMOD_NONE; std::string k = name;
    if (k.rfind("SHOT_", 0) == 0) { const char* d = getenv("TAK2_WINDOW_SHOTS"); if (d) { aurora_request_screenshot((std::string("window:") + d + "/" + k.substr(5) + ".png").c_str()); fprintf(stderr, "[statekey] window shot %s\n", k.c_str()); } return; }   // test: capture the window (game + overlays)
    if (k.rfind("CMD_", 0) == 0) { mod = SDL_KMOD_GUI; k = k.substr(4); }
    if (k == "F5") sc = SDL_SCANCODE_F5; else if (k == "F6") sc = SDL_SCANCODE_F6; else if (k == "F7") sc = SDL_SCANCODE_F7; else if (k == "F8") sc = SDL_SCANCODE_F8;
    else if (k == "S") sc = SDL_SCANCODE_S; else if (k == "L") sc = SDL_SCANCODE_L; else if (k == "G") sc = SDL_SCANCODE_G; else if (k == "F9") sc = SDL_SCANCODE_F9; else if (k == "F11") sc = SDL_SCANCODE_F11; else if (k == "ESC") sc = SDL_SCANCODE_ESCAPE; else if (k == "UP") sc = SDL_SCANCODE_UP; else if (k == "DOWN") sc = SDL_SCANCODE_DOWN; else if (k == "ENTER") sc = SDL_SCANCODE_RETURN; else if (k.size() == 1 && k[0] >= '1' && k[0] <= '8') sc = (SDL_Scancode)(SDL_SCANCODE_1 + (k[0] - '1'));
    if (sc == SDL_SCANCODE_UNKNOWN) { fprintf(stderr, "[statekey] unknown key %s\n", name.c_str()); return; }
    for (int down = 1; down >= 0; down--) { SDL_Event ev{}; ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP; ev.key.scancode = sc; ev.key.mod = mod; ev.key.down = down; ev.key.repeat = false; SDL_PushEvent(&ev); }
    fprintf(stderr, "[statekey] injected %s t=%.0f ms\n", name.c_str(), ms_since_start());
}
struct MovieKey { std::string movie, key; int ms; bool done; }; static std::vector<MovieKey> g_movie_keys;
void movie_key(const std::string& movie, int ms, const std::string& key) { g_movie_keys.push_back({movie, key, ms, false}); }
int take_state_request(int* slot) { int r = g_state_req.exchange(0); if (slot) *slot = g_state_slot.load(); return r; }
void set_hud_timed(const std::string& text, double seconds) { std::lock_guard<std::mutex> lk(g_hudm); g_hud = text; g_hud_timed = true; g_hud_until = std::chrono::steady_clock::now() + std::chrono::milliseconds((long)(seconds * 1000)); }
static int g_efb_w = 640;   // logical frame buffer width (set_display)
static SDL_Window* g_sdl_window = nullptr;
static int g_key_port = 0;   // the port (player - 1) that the keyboard plays
void preset_keyboard_player(int player) { g_key_port = std::clamp(player, 1, kPads) - 1; }
static bool g_pre_fullscreen = false; static std::function<void(const std::string&, const std::string&)> g_on_setting;
void preset_fullscreen(bool on) { g_pre_fullscreen = on; }
void on_setting(std::function<void(const std::string&, const std::string&)> fn) { g_on_setting = std::move(fn); }
static void setting(const char* key, const std::string& value) { if (g_on_setting) g_on_setting(key, value); }
void error_box(const std::string& text) { if (!getenv("AURORA_HIDDEN") && !getenv("AURORA_OFFSCREEN") && !getenv("TAK2_NO_BOX")) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Tak 2", text.c_str(), nullptr); }
static int g_pre_w = 0, g_pre_h = 0, g_pre_msaa = 1, g_pre_aniso = 0;
void preset_quality(int msaa, int aniso) { g_pre_msaa = msaa; g_pre_aniso = aniso; }
// enhanced lighting (2026-10-12): the game's GX lights, colours, attenuation, material and ambient evaluated per pixel instead of per vertex (Aurora shader
// option; the original per-vertex shaders are untouched while it is off). Part of the enhanced picture: F9 / Cmd+G original turns it off, enhanced back on.
static bool g_light_pp = false, g_light_spec = false;
void preset_lighting(bool per_pixel, bool specular) { g_light_pp = per_pixel; g_light_spec = specular; aurora_set_lighting(per_pixel, per_pixel && specular); }
bool lighting_per_pixel() { return g_light_pp; }
void preset_window(int w, int h) { g_pre_w = w; g_pre_h = h; }
bool init(int argc, char** argv, const char* title) {
    AuroraConfig cfg = {};
    cfg.appName = title;
    cfg.logCallback = &log_cb;
    cfg.logLevel = LOG_WARNING;
    if (const char* al = getenv("TAK2_AURORA_LOG")) if (!strcmp(al, "info")) cfg.logLevel = LOG_INFO;   // surface / present-mode / swapchain messages (presentation diagnosis)
    cfg.vsync = true;
    cfg.msaa = g_pre_msaa > 1 ? g_pre_msaa : 1; cfg.maxTextureAnisotropy = 16;
    cfg.windowWidth = g_pre_w ? g_pre_w : 960; cfg.windowHeight = g_pre_h ? g_pre_h : 720;
    cfg.mem1Size = 0; cfg.mem2Size = 0;   // the game's memory is the runtime's own guest reservation, not Aurora's
    cfg.startFullscreen = g_pre_fullscreen;
#ifdef __linux__
    // Aurora's own files: controller and keyboard bindings are settings, the compiled pipelines a cache. The app id joins the window to tak2.desktop (icon, name)
    const std::string conf = platform::xdg_dir("XDG_CONFIG_HOME", ".config"), cache = platform::xdg_dir("XDG_CACHE_HOME", ".cache");
    if (!conf.empty()) { platform::make_dirs(conf); platform::make_dirs(cache); cfg.userPath = conf.c_str(); cfg.cachePath = cache.c_str(); }
    SDL_SetHint(SDL_HINT_APP_ID, "tak2"); SDL_SetHint(SDL_HINT_APP_NAME, title);
#endif
    g_starting = true; AuroraInfo info = aurora_initialize(argc, argv, &cfg); g_starting = false;
    if (info.window == nullptr) return false;
#ifdef __linux__
    // A Wayland compositor stops taking pictures from a window that is out of sight, and with vsync the renderer then waits for it and the game hangs. Without
    // vsync Vulkan's mailbox mode replaces the waiting picture: no waiting and no tearing either; the frame loop keeps the 59.94 Hz itself.
    if (const char* vd = SDL_GetCurrentVideoDriver()) if (!strcmp(vd, "wayland") && !getenv("TAK2_VSYNC")) aurora_enable_vsync(false);   // TAK2_VSYNC=1: keep it (for comparisons)
#endif
    g_sdl_window = (SDL_Window*)info.window;
#ifdef __APPLE__
    mac_count_drawables();   // on-screen frame counter (presented handlers), see [present]
#endif
#ifdef __APPLE__
    if (const char* am = getenv("TAK2_APP_MENU")) if (*am) mac_install_menu(am);   // the one-click app's menu (runtime/src/mac_menu.mm); test runs never set it
#endif
    if (const char* wp = getenv("TAK2_WINDOW_POS")) { int x = 0, y = 0; if (sscanf(wp, "%d,%d", &x, &y) == 2) SDL_SetWindowPosition((SDL_Window*)info.window, x, y); }   // test runs: a small window in a corner (TAK2_WINDOW_SIZE=WxH)
    AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);   // bars beside or above the picture in a window (or a screen) of another shape; without this call Aurora stretches it
    GXInit(nullptr, 0);   // Aurora's GX API keeps shadow registers that only GXInit fills with their ids: without it every API-side BP write (the movie player's TEV/texture/scissor state) lands in register 0 and the movies render with whatever state the game left
    // Keyboard layout. Gamepads are picked up by Aurora automatically with its default mapping, the first one on port 0.
    // arrows = D-pad, WASD = left stick, I/J/K/L = right stick, Return = A, Backspace = B, X = X, C = Y, Space = Start, V = Z, Q = L, E = R
    if (g_pre_aniso > 1) aurora_set_force_anisotropy((uint16_t)g_pre_aniso);
    PADInit();
    PADSetKeyboardActive((u32)g_key_port, TRUE);
    struct { s32 sc; PADButton b; } kb[] = {
        {SDL_SCANCODE_RETURN, PAD_BUTTON_A}, {SDL_SCANCODE_BACKSPACE, PAD_BUTTON_B}, {SDL_SCANCODE_X, PAD_BUTTON_X}, {SDL_SCANCODE_C, PAD_BUTTON_Y},
        {SDL_SCANCODE_SPACE, PAD_BUTTON_START}, {SDL_SCANCODE_V, PAD_TRIGGER_Z}, {SDL_SCANCODE_Q, PAD_TRIGGER_L}, {SDL_SCANCODE_E, PAD_TRIGGER_R},
        {SDL_SCANCODE_UP, PAD_BUTTON_UP}, {SDL_SCANCODE_DOWN, PAD_BUTTON_DOWN}, {SDL_SCANCODE_LEFT, PAD_BUTTON_LEFT}, {SDL_SCANCODE_RIGHT, PAD_BUTTON_RIGHT}};
    for (auto& k : kb) PADSetKeyButtonBinding((u32)g_key_port, {k.sc, k.b});
    struct { s32 sc; PADAxis a; } ax[] = {
        {SDL_SCANCODE_D, PAD_AXIS_LEFT_X_POS}, {SDL_SCANCODE_A, PAD_AXIS_LEFT_X_NEG}, {SDL_SCANCODE_W, PAD_AXIS_LEFT_Y_POS}, {SDL_SCANCODE_S, PAD_AXIS_LEFT_Y_NEG},
        {SDL_SCANCODE_L, PAD_AXIS_RIGHT_X_POS}, {SDL_SCANCODE_J, PAD_AXIS_RIGHT_X_NEG}, {SDL_SCANCODE_I, PAD_AXIS_RIGHT_Y_POS}, {SDL_SCANCODE_K, PAD_AXIS_RIGHT_Y_NEG}};
    for (auto& k : ax) PADSetKeyAxisBinding((u32)g_key_port, {k.sc, k.a, 100});
    return true;
}

static std::atomic<unsigned> g_motors{0}; static bool g_in_movie = false;
void set_motors(unsigned ports) { g_motors = ports; }
static void drive_motors() {
    static unsigned running = 0;
    const unsigned want = g_paused || g_quit || g_in_movie || ::shell::menu_open() ? 0 : g_motors.load();
    for (int port = 0; port < kPads; port++) if ((want ^ running) >> port & 1) PADControlMotor((u32)port, want >> port & 1 ? PAD_MOTOR_RUMBLE : PAD_MOTOR_STOP_HARD);
    running = want;
}

// a fifth controller has no port until one of the first four is pulled out
static void seat_waiting_pads() {
    int n = 0; SDL_JoystickID* ids = SDL_GetGamepads(&n); if (!ids) return;
    for (int i = 0, port = 0; i < n; i++) {
        SDL_Gamepad* pad = SDL_GetGamepadFromID(ids[i]); if (!pad) continue;
        if (const int at = SDL_GetGamepadPlayerIndex(pad); at >= 0 && at < kPads) continue;
        while (port < kPads && PADGetName((u32)port)) port++;
        if (port == kPads) break;
        SDL_SetGamepadPlayerIndex(pad, port);
    }
    SDL_free(ids);
}

bool pump() {
    for (const AuroraEvent* e = aurora_update(); e && e->type != AURORA_NONE; ++e) {
        if (e->type == AURORA_EXIT) g_quit = true;
        else if (e->type == AURORA_PAUSED) g_paused = true;
        else if (e->type == AURORA_UNPAUSED) g_paused = false;
        else if (e->type == AURORA_SDL_EVENT) { touch_event(e->sdl); key_event(e->sdl); if (e->sdl.type == SDL_EVENT_GAMEPAD_REMOVED) seat_waiting_pads(); }
    }
    {   // a real controller appeared / changed: log it and give the left shoulder button the digital L (Aurora leaves L/R on the analog triggers only)
        static std::string last_pad[kPads];
        for (int port = 0; port < kPads; port++) {
            const char* nm = PADGetName((u32)port); std::string cur = nm ? nm : ""; if (cur == last_pad[port]) continue;
            last_pad[port] = cur; fprintf(stderr, "[pad] port %d: %s\n", port, !cur.empty() ? cur.c_str() : port == g_key_port ? "(none; keyboard active)" : "(none)");
            u32 n = 0; PADButtonMapping* m = PADGetButtonMappings((u32)port, &n);
            if (m && !cur.empty()) for (u32 i = 0; i < n; i++) if (m[i].padButton == PAD_TRIGGER_L && m[i].nativeButton == PAD_NATIVE_BUTTON_INVALID) { PADButtonMapping lm = {(u32)SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, PAD_TRIGGER_L}; PADSetButtonMapping((u32)port, lm); } }
    }
    PADStatus st[kPads] = {};
    PADRead(st);
    unsigned char b[kPads][12] = {}; bool any = false;
    for (int port = 0; port < kPads; port++) {
        unsigned char* o = b[port]; const PADStatus& s = st[port];
        if (s.err != PAD_ERR_NONE) { if (port > 0) o[10] = (unsigned char)PAD_ERR_NO_CONTROLLER; continue; }   // port 0 stays connected: without a controller the game would stop and ask for one
        o[0] = s.button >> 8 & 0x1f; o[1] = s.button & 0xff;
        o[2] = s.stickX; o[3] = s.stickY; o[4] = s.substickX; o[5] = s.substickY;
        o[6] = s.triggerLeft; o[7] = s.triggerRight; o[8] = s.analogA; o[9] = s.analogB;
        any |= o[0] || o[1] || o[6] > 40 || o[7] > 40;
    }
    if (g_touch) touch_apply(b[0]);
    if (!any) ::shell::menu_pad_release();
    drive_motors();
    if (::shell::menu_open() || ::shell::menu_pad_hold()) for (auto& o : b) memset(o, 0, 10);   // pause menu, and until its last button is let go: the game sees neutral controllers
    { std::lock_guard<std::mutex> lk(g_padm); memcpy(g_pad, b, sizeof g_pad); }
    return !g_quit;
}

void read_pads(unsigned char out[4 * 12]) { static_assert(sizeof g_pad == 4 * 12); std::lock_guard<std::mutex> lk(g_padm); memcpy(out, g_pad, sizeof g_pad); }

void request_screenshot(const std::string& path) { aurora_request_screenshot(path.c_str()); }

static int g_last_present_frame = -1; static unsigned g_double_presents = 0;   // a game frame presented twice (the 13:40 placeholder double present): reported at exit
unsigned double_presents() { return g_double_presents; }
std::atomic<int> g_frames_dropped{0};
int frames_dropped() { return g_frames_dropped.load(); }
#ifdef __APPLE__
int frames_on_screen() { return mac_drawables_shown(); }
int frames_never_shown() { return mac_drawables_never_shown(); }
#else
int frames_on_screen() { return 0; }
int frames_never_shown() { return 0; }
#endif
void pictures_counted(int* total, int* distinct) { aurora_picture_counts(total, distinct); }
void picture_kind(int kind) { aurora_set_picture_kind(kind); }
Artifacts artifacts() { AuroraArtifacts a{}; aurora_artifact_stats(&a); Artifacts r; r.last_seq = a.last_seq; r.between_judged = a.between_judged; r.real_judged = a.real_judged; r.gaps = a.gaps;
    r.aba_between_sum = a.aba_between_sum; r.aba_between_max = a.aba_between_max; r.out_between_sum = a.out_between_sum; r.out_between_max = a.out_between_max; r.aba_real_sum = a.aba_real_sum; r.aba_real_max = a.aba_real_max; r.area_between_sum = a.area_between_sum; r.area_between_max = a.area_between_max; return r; }
void look_apply(const float proj[6]);   // look.cpp
bool present(int frame, const std::vector<unsigned char>* gx, bool keep_efb, long look_off, const float* look_proj) {
    if (g_quit) return false;
    if (frame == g_last_present_frame && frame > 0) { if (g_double_presents++ < 5) fprintf(stderr, "[present] frame %d presented twice (%s)\n", frame, gx ? "commands" : "placeholder"); }
    g_last_present_frame = frame;
    aurora_set_efb_keep(keep_efb);   // the frame before ended with a display copy without the clear bit: start from the kept EFB (loading screens draw text over the held picture)
    if (g_paused) return true;
    if (!aurora_begin_frame()) { g_frames_dropped++; return true; }   // Aurora refused the frame (no free frame slot / mapped staging buffer, surface not presentable): counted, see [present]
    if (gx) {
        if (look_off >= 0 && look_off <= (long)gx->size() && look_proj && look_active() && !picture_original()) {   // the Look runs between the 3D scene and the 2D
            if (look_off > 0) GXCmdBytes(gx->data(), (u32)look_off);
            look_apply(look_proj);
            if ((size_t)look_off < gx->size()) GXCmdBytes(gx->data() + look_off, (u32)(gx->size() - look_off));
        } else if (!gx->empty()) GXCmdBytes(gx->data(), (u32)gx->size());
        if (g_touch) draw_touch_overlay();
        draw_hud();
        draw_menu();
#ifdef __linux__
        {   // the mouse has no use in the game: out of sight 2 s after its last move
            static ImVec2 at; static auto moved = std::chrono::steady_clock::now(); const ImVec2 m = ImGui::GetIO().MousePos;
            if (m.x != at.x || m.y != at.y || menu_open()) { at = m; moved = std::chrono::steady_clock::now(); }
            if (std::chrono::steady_clock::now() - moved > std::chrono::seconds(2)) ImGui::SetMouseCursor(ImGuiMouseCursor_None);
        }
#endif
        aurora_end_frame();
        return true;
    }
    float t = (frame % 240) / 240.0f;
    GXColor c = {(unsigned char)(24 + 40 * t), (unsigned char)(24 + 20 * (1 - t)), (unsigned char)(60 + 60 * t), 255};
    GXSetCopyClear(c, GX_MAX_Z24);
    aurora_end_frame();
    return true;
}

// ---- movie playback (plan step 7): ffmpeg decodes (its Bink 1 decoder reads the game's revision-i files), we show RGBA frames as a GX quad ----
namespace {
void to_gc_rgba8(const unsigned char* src, int w, int h, std::vector<unsigned char>& out) {   // GC RGBA8: 4x4 tiles, 32 bytes of AR then 32 bytes of GB
    out.resize((size_t)w * h * 4);
    unsigned char* o = out.data();
    for (int ty = 0; ty < h; ty += 4) for (int tx = 0; tx < w; tx += 4) {
        for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) { const unsigned char* p = src + ((size_t)(ty + y) * w + tx + x) * 4; *o++ = p[3]; *o++ = p[0]; }
        for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) { const unsigned char* p = src + ((size_t)(ty + y) * w + tx + x) * 4; *o++ = p[1]; *o++ = p[2]; }
    }
}
bool read_full(FILE* f, unsigned char* d, size_t n) { size_t got = 0; while (got < n) { size_t r = fread(d + got, 1, n - got, f); if (r == 0) return false; got += r; } return true; }
}

void audio_hold(bool on);
bool play_movie(const std::string& file, const std::string& ffmpeg, bool realtime, int frame_id, bool any_button) {
    struct Hold { Hold() { audio_hold(true); g_in_movie = true; } ~Hold() { audio_hold(false); g_in_movie = false; } } hold_guard;
    // dimensions and frame rate from ffmpeg's banner
    int w = 0, h = 0; double fps = 30;
    { std::string cmd = "\"" + ffmpeg + "\" -nostdin -hide_banner -i \"" + file + "\" 2>&1"; FILE* p = platform::pipe_open(cmd.c_str(), "r"); if (!p) return false; std::string all; char b[512]; while (fgets(b, sizeof b, p)) all += b; platform::pipe_close(p);
      std::smatch m; if (std::regex_search(all, m, std::regex("Video:[^\\n]*?, (\\d+)x(\\d+)"))) { w = atoi(m[1].str().c_str()); h = atoi(m[2].str().c_str()); }
      if (std::regex_search(all, m, std::regex("([0-9.]+) fps"))) fps = atof(m[1].str().c_str()); }
    if (w <= 0 || h <= 0 || (w & 3) || (h & 3)) { fprintf(stderr, "[movie] FAILED %s: cannot read the movie with \"%s\" (ffmpeg missing or not executable): the movie is skipped\n", file.c_str(), ffmpeg.c_str()); return false; }
    FILE* vp = platform::pipe_open(("\"" + ffmpeg + "\" -nostdin -loglevel quiet -i \"" + file + "\" -an -f rawvideo -pix_fmt rgba -").c_str(), "r");
    if (!vp) return false;
    SDL_AudioStream* as = nullptr; FILE* ap = nullptr; std::thread at; bool stop_audio = false; unsigned long long audio_bytes = 0;
    if (realtime) {
        SDL_InitSubSystem(SDL_INIT_AUDIO); SDL_AudioSpec spec; spec.format = SDL_AUDIO_S16; spec.channels = 2; spec.freq = 48000;
        as = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr); if (as && getenv("TAK2_AUDIO_MUTE")) SDL_SetAudioStreamGain(as, 0.f);
        ap = platform::pipe_open(("\"" + ffmpeg + "\" -nostdin -loglevel quiet -i \"" + file + "\" -vn -f s16le -ar 48000 -ac 2 -").c_str(), "r");
        if (as && ap) { SDL_ResumeAudioStreamDevice(as); at = std::thread([&] { std::vector<unsigned char> buf(16384); size_t n; while (!stop_audio && (n = fread(buf.data(), 1, buf.size(), ap)) > 0) { audio_bytes += n; SDL_PutAudioStreamData(as, buf.data(), (int)n); while (!stop_audio && SDL_GetAudioStreamQueued(as) > 48000 * 4) SDL_Delay(5); } }); }
    }
    std::vector<unsigned char> rgba((size_t)w * h * 4), gc;
    auto t0 = std::chrono::steady_clock::now(); long frame = 0; bool ok = true; bool skipped = false; bool skip_armed = false; const char* reason = "end of file"; long expect_frames = 0; double expect_fps = fps;
    { FILE* hf = fopen(file.c_str(), "rb"); if (hf) { unsigned char h[40] = {0}; if (fread(h, 1, 40, hf) == 40) { expect_frames = h[8] | h[9] << 8 | h[10] << 16 | (long)h[11] << 24; unsigned num = h[28] | h[29] << 8 | h[30] << 16 | (unsigned)h[31] << 24, den = h[32] | h[33] << 8 | h[34] << 16 | (unsigned)h[35] << 24; if (den) expect_fps = (double)num / den; } fclose(hf); } }   // Bink header: frame count, frame rate
    const float vw = (float)g_efb_w, vh = 480.f, sc = std::min(640.f / w, vh / h), qw = w * sc, qh = h * sc, x0 = (vw - qw) / 2, y0 = (vh - qh) / 2;   // widescreen: the logical frame buffer is wider than 640, the movie stays a centred 4:3 box
    while (read_full(vp, rgba.data(), rgba.size())) {
        if (!pump()) { ok = false; reason = "window closed"; break; }
        for (auto& mk : g_movie_keys) if (!mk.done && std::chrono::steady_clock::now() - t0 >= std::chrono::milliseconds(mk.ms)) {   // MOVIE may list alternatives: A|B
            size_t p0 = 0; bool hit = false; while (p0 <= mk.movie.size()) { size_t p1 = mk.movie.find('|', p0); if (p1 == std::string::npos) p1 = mk.movie.size(); std::string nm = mk.movie.substr(p0, p1 - p0); if (!nm.empty() && file.find(nm) != std::string::npos) hit = true; p0 = p1 + 1; }
            if (hit) { mk.done = true; inject_key(mk.key); } }
        if (g_state_req.load() == 2) { skipped = true; reason = "state load requested"; break; }   // F8 during a movie: stop it now (the intro is 105 s), the load runs at the next retrace
        {   // START skips a movie; where the game lets any button do it, any button of the first controller. Only a fresh press: one still held from the menu must not end the movie at its first frame
            std::lock_guard<std::mutex> lk(g_padm); const bool st = (g_pad[0][0] & 0x10) != 0, dn = st || (any_button && (g_pad[0][0] || g_pad[0][1]));
            if (!dn) skip_armed = true; else if (skip_armed) { skipped = true; reason = st ? "START pressed" : "button pressed"; break; } }
        if (getenv("TAK2_MOVIEDBG") && frame % 100 == 0) { unsigned long long s = 0; for (size_t i = 0; i < rgba.size(); i += 4) s += rgba[i] + rgba[i + 1] + rgba[i + 2]; fprintf(stderr, "[movie] frame %ld decoded mean %.1f (%dx%d)\n", frame, (double)s / (rgba.size() / 4 * 3), w, h); }
        to_gc_rgba8(rgba.data(), w, h, gc);
        if (realtime) std::this_thread::sleep_until(t0 + std::chrono::microseconds((long long)(frame * 1e6 / fps)));
        frame++;
        aurora_set_efb_keep(false);   // every movie frame is a full picture: clear (the game's EFB-keep state is restored by its next display copy)
        if (g_paused || !aurora_begin_frame()) continue;
        if (const char* sp = getenv("TAK2_MOVIE_SHOT")) { if (frame == 30 || frame == 150) { std::string base = file.substr(file.find_last_of("/\\") + 1); char fn[700]; snprintf(fn, sizeof fn, "%s_%s_%ld.png", sp, base.c_str(), frame); aurora_request_screenshot(fn); } }
        GXSetViewport(0, 0, vw, vh, 0, 1); GXSetScissor(0, 0, (u32)vw, 480);
        float proj[16] = {2 / vw, 0, 0, -1, 0, -2 / vh, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1};   // pixels (y down) -> clip space, row-major
        GXSetViewport(0.f, 0.f, vw, 480.f, 0.f, 1.f); GXSetScissor(0, 0, (u32)vw, 480);   // the previous game frame may have left a smaller viewport (a movie then shows a black strip)
        GXSetProjectionFull(proj);
        float mv[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}; GXLoadPosMtxImm(mv, GX_PNMTX0); GXSetCurrentMtx(GX_PNMTX0);
        GXClearVtxDesc(); GXSetVtxDesc(GX_VA_POS, GX_DIRECT); GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0); GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumChans(1); GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumTexGens(1); GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetNumTevStages(1); GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0); GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY); GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE); GXSetCullMode(GX_CULL_NONE); GXSetColorUpdate(GX_TRUE); GXSetAlphaUpdate(GX_FALSE);
        // the game's state is still loaded (the bridge re-sends it after the movie): everything that could tint or kill a textured quad goes back to defaults
        { GXColor fogc = {0, 0, 0, 0}; GXSetFog(GX_FOG_NONE, 0.f, 1.f, 0.1f, 1.f, fogc); GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0); GXSetNumIndStages(0); GXSetTevDirect(GX_TEVSTAGE0);
          GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0); GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA); GXSetZCompLoc(GX_TRUE); GXSetDstAlpha(GX_FALSE, 0);
          GXSetClipMode(GX_CLIP_ENABLE); GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0); GXColor white = {255, 255, 255, 255}; GXSetChanMatColor(GX_COLOR0A0, white); GXSetChanAmbColor(GX_COLOR0A0, white);
          GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_1); GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1); GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY); }
        GXColor black = {0, 0, 0, 255}; GXSetCopyClear(black, GX_MAX_Z24);
        GXTexObj tex; GXInitTexObj(&tex, gc.data(), w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE); GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1); GXLoadTexObj(&tex, GX_TEXMAP0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2f32(x0, y0); GXTexCoord2f32(0, 0); GXPosition2f32(x0 + qw, y0); GXTexCoord2f32(1, 0);
        GXPosition2f32(x0 + qw, y0 + qh); GXTexCoord2f32(1, 1); GXPosition2f32(x0, y0 + qh); GXTexCoord2f32(0, 1);
        GXEnd();
        { static const char* fm = getenv("TAK2_FRAMEMEAN"); if (fm && frame_id >= 0) { char fn[700]; snprintf(fn, sizeof fn, "mean:%s|%d", fm, frame_id); aurora_request_screenshot(fn); } }   // the movie's frames are presented frames too (the release gate's transition check needs the picture the game fades from)
        aurora_end_frame();
    }
    stop_audio = true; if (at.joinable()) at.join();
    if (!skipped && ok && expect_frames > 0 && frame + 2 < expect_frames) reason = "decoder stream ended early";
    { double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(), fsec = expect_fps > 0 ? expect_frames / expect_fps : 0.0; fprintf(stderr, "[movie] done %s presented %ld of %ld frames, %.1f fps, wall %.1f s (file %.1f s), %s, START-skipped=%d, audio %.1f s of %.1f s, ended by: %s\n", file.c_str(), frame, expect_frames, expect_fps, wall, fsec, realtime ? "paced" : "unpaced", skipped ? 1 : 0, audio_bytes / (48000.0 * 4), fsec, reason); }
    if (as) SDL_DestroyAudioStream(as);
    platform::pipe_close(vp); if (ap) platform::pipe_close(ap);
    return ok;
}

void touch_enable(bool on) { g_touch = on; if (on) SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "1"); }
void set_title(const std::string& t) { if (SDL_Window* w = aurora_get_window()) SDL_SetWindowTitle(w, t.c_str()); }
static SDL_AudioStream* g_game_audio = nullptr;
// Game audio path: the emulation thread pushes 32 kHz s16 stereo into a ring (audio_push); the device callback pulls from it, resampling 32 kHz -> the device's own rate with a
// cubic (Catmull-Rom) interpolator and writing float32 in the device's native rate/channel layout (no SDL-side conversion). The ring keeps a target latency: playback starts only
// after PREFILL_MS are buffered, an underrun outputs silence and re-buffers (counted), a ring that grows beyond MAX_MS drops the oldest audio (counted).
namespace {
struct AudioRing {
    std::mutex m; std::vector<short> buf; size_t rd = 0, wr = 0, cap = 0;   // frames (2 shorts each); rd/wr are running counters
    double phase = 0; bool playing = false; int rate = 48000; float last_l = 0, last_r = 0;
    bool hold = false;   // a movie owns the speakers / a state load: the game ring outputs silence and is not counted
    float gain = 0.f;    // output envelope: fades out over 5 ms before a hold/underrun cut, fades in over 20 ms when playback (re)starts (no clicks at the joins)
    bool flushed = true; // the ring was emptied by the last hold release: the resampler history is reset with it
    unsigned underruns = 0, overruns = 0, under_base = 0; size_t max_buffered = 0; uint64_t out_frames = 0;
    uint64_t pushed = 0, consumed = 0, out_base = 0; std::chrono::steady_clock::time_point t_first; bool timed = false;   // rate measurement against the wall clock (32 kHz source frames)
    size_t frames() const { return wr - rd; }
    // The game makes sound by the computer's clock, the card plays it by its own. The resampling step follows the ring's level, so that neither runs away from the other:
    // `level` is the smoothed level (seconds), `target` where it shall be, `drift` the learnt difference of the two clocks
    double level = 0, target = 0, drift = 0;
    void start_level() { level = target = (double)frames() / 32000; }
    double follow(double dt) {   // the factor for the step of the next dt seconds, at most 1.5 % off
        constexpr double kLevel = 0.1, kSettle = 4, kEase = 0.002;   // s, s, s per s: a fuller ring (after a loaded state) empties so slowly that it cannot be heard
        level += ((double)frames() / 32000 - level) * std::min(1.0, dt / 0.5); if (target > kLevel) target = std::max(kLevel, target - kEase * dt);
        const double off = level - target; drift = std::clamp(drift + std::clamp(off, -0.04, 0.04) * dt / (4 * kSettle * kSettle), -0.01, 0.01);
        return 1 + drift + std::clamp(off / kSettle, -0.005, 0.005);
    }
    uint64_t post_load_at = 0; bool post_load_pending = false;
    bool mark_armed = true; uint64_t mark_end = 0; unsigned mark_base = 0;   // underruns in the first 2 s of playback after the first start and after every hold release ([audio] start: line)
    int prefill_ms = 0;   // after a hold release (state load, movie end) the first restart prefills kPostLoadPrefillMs: the first frames after a load take 80-220 ms of emulation even with overrides off (2026-10-11 main-menu cases)   // one log line 1 s after a hold release: the underruns a state load (and its refill) caused
};
AudioRing g_ring;
FILE* g_devwav = nullptr; uint64_t g_devwav_frames = 0; int g_devwav_rate = 0;   // TAK2_DEVICE_WAV: the exact samples handed to the device (after resampling, the ring and the envelope), s16 stereo
void devwav_write(const float* o, int n) {
    static bool init = false; if (!init) { init = true; if (const char* p = getenv("TAK2_DEVICE_WAV")) { g_devwav = fopen(p, "wb"); if (g_devwav) { unsigned char h[44] = {0}; fwrite(h, 1, 44, g_devwav); g_devwav_rate = g_ring.rate; } } }
    if (!g_devwav) { g_devwav_frames += (uint64_t)n; return; }   // the device frame count also times the [audio] start / post-load lines without a capture
    std::vector<short> b((size_t)n * 2); for (int i = 0; i < n * 2; i++) { float v = o[i] * 32767.f; b[i] = (short)std::max(-32768.f, std::min(32767.f, v)); }
    fwrite(b.data(), 2, b.size(), g_devwav); g_devwav_frames += (uint64_t)n;
}
bool g_clock_sink = false; std::atomic<bool> g_sink_quit{false}; std::thread g_sink_thread;   // TAK2_AUDIO_CLOCK: no device, a thread pulls at exactly 48 kHz by the steady clock (SDL's dummy driver sleeps whole milliseconds and drifts)
constexpr int kSrcRate = 32000, kPrefillMs = 100, kMaxMs = 400, kPostLoadPrefillMs = 300;   // generous: the machine may be loaded by other processes
void SDLCALL audio_cb(void*, SDL_AudioStream* st, int additional, int) {
    AudioRing& R = g_ring;
    int n = additional / (int)(2 * sizeof(float)); if (n <= 0) return;
    std::vector<float> out((size_t)n * 2);
    std::lock_guard<std::mutex> lk(R.m);
    double step = (double)kSrcRate / R.rate;
    static const bool nofade = getenv("TAK2_AUDIO_NOFADE") != nullptr;   // debugging / gate self-test: the old hard cut and full-amplitude restart
    // TAK2_AUDIO_OLDSTART: the start-up behaviour before 2026-10-12 (20 ms fade-in, hard cut at an underrun, no hold for a --load-state launch), for comparisons.
    // Now: every (re)start fades in over 100 ms, and a ring running dry ducks out over the last ~5 ms it still holds instead of cutting to silence (a click).
    static const bool oldstart = getenv("TAK2_AUDIO_OLDSTART") != nullptr;
    const float g_down = nofade ? 1.0f : 1.0f / (0.005f * R.rate), g_up = nofade ? 1.0f : 1.0f / ((oldstart ? 0.020f : 0.100f) * R.rate);
    const size_t low = (nofade || oldstart) ? 4 : (size_t)kSrcRate * 5 / 1000;
    if (R.hold && (R.gain <= 0.f || !R.playing || R.frames() < 4)) { R.gain = 0.f; R.playing = false; R.rd = R.wr; R.phase = 0; devwav_write(out.data(), n); if (st) SDL_PutAudioStreamData(st, out.data(), n * 2 * (int)sizeof(float)); return; }   // silent (out is zero-filled); queued samples are dropped
    if (R.hold) {   // hold just requested while playing: finish a 5 ms fade-out on the samples still queued, then go silent
        auto at0 = [&](size_t i, int ch) -> float { return R.buf[(i % R.cap) * 2 + ch] * (1.0f / 32768.0f); };
        for (int k = 0; k < n; k++) {
            if (R.gain <= 0.f || R.frames() < 4) { R.gain = 0.f; out[2 * k] = out[2 * k + 1] = 0.f; continue; }
            float t = (float)R.phase; float l[4], r[4];
            for (int j = 0; j < 4; j++) { l[j] = at0(R.rd + j, 0); r[j] = at0(R.rd + j, 1); }
            auto cr = [&](const float* y) { return y[1] + 0.5f * t * (y[2] - y[0] + t * (2.f * y[0] - 5.f * y[1] + 4.f * y[2] - y[3] + t * (3.f * (y[1] - y[2]) + y[3] - y[0]))); };
            out[2 * k] = cr(l) * R.gain; out[2 * k + 1] = cr(r) * R.gain; R.gain = std::max(0.f, R.gain - g_down);
            R.phase += step; size_t adv = (size_t)R.phase; R.phase -= (double)adv; R.rd += adv;
        }
        if (R.gain <= 0.f) { R.playing = false; R.rd = R.wr; R.phase = 0; }
        devwav_write(out.data(), n); if (st) SDL_PutAudioStreamData(st, out.data(), n * 2 * (int)sizeof(float));
        return;
    }
    auto at = [&](size_t i, int ch) -> float { return R.buf[(i % R.cap) * 2 + ch] * (1.0f / 32768.0f); };
    if (R.playing) step *= R.follow((double)n / R.rate);
    R.out_frames += (uint64_t)n; if (!R.under_base && R.out_frames > (uint64_t)R.rate * 4) R.under_base = R.underruns + 1;   // start-up (first 4 s) excluded from the underrun count the gate checks
    for (int k = 0; k < n; k++) {
        if (!R.playing) {
            if (R.frames() >= (size_t)kSrcRate * (R.prefill_ms ? R.prefill_ms : kPrefillMs) / 1000) { R.playing = true; R.gain = 0.f; R.prefill_ms = 0; R.start_level();   // every (re)start fades in
                if (R.mark_armed) { R.mark_armed = false; R.mark_base = R.underruns; R.mark_end = g_devwav_frames + (uint64_t)k + (uint64_t)R.rate * 2; } }
            else { out[2 * k] = out[2 * k + 1] = 0.f; continue; }
        }
        if (R.frames() < 4 || (R.frames() < low && R.gain <= 0.f)) { R.playing = false; R.underruns++; R.phase = 0; R.gain = 0.f; out[2 * k] = out[2 * k + 1] = 0.f; continue; }
        const bool duck = R.frames() < low;   // running dry: fade out on what is left (counted as an underrun when it reaches 0)
        // interpolate between rd+1 and rd+2 using rd..rd+3 (rd keeps one frame of history)
        float t = (float)R.phase; float l[4], r[4];
        for (int j = 0; j < 4; j++) { l[j] = at(R.rd + j, 0); r[j] = at(R.rd + j, 1); }
        auto cr = [&](const float* y) { return y[1] + 0.5f * t * (y[2] - y[0] + t * (2.f * y[0] - 5.f * y[1] + 4.f * y[2] - y[3] + t * (3.f * (y[1] - y[2]) + y[3] - y[0]))); };
        out[2 * k] = cr(l) * R.gain; out[2 * k + 1] = cr(r) * R.gain; if (duck) R.gain = std::max(0.f, R.gain - g_down); else if (R.gain < 1.f) R.gain = std::min(1.f, R.gain + g_up);
        R.phase += step; size_t adv = (size_t)R.phase; R.phase -= (double)adv; R.rd += adv; R.consumed += adv;
        if (R.frames() > R.max_buffered) R.max_buffered = R.frames();
    }
    devwav_write(out.data(), n); if (st) SDL_PutAudioStreamData(st, out.data(), n * 2 * (int)sizeof(float));
    if (R.mark_end && g_devwav_frames >= R.mark_end) { R.mark_end = 0; fprintf(stderr, "[audio] start: %u underruns in the first 2 s of playback (after the first start / a state load)\n", R.underruns - R.mark_base); }
    if (R.post_load_pending && g_devwav_frames >= R.post_load_at) { R.post_load_pending = false; fprintf(stderr, "[audio] post-load at device frame %llu underruns %u overruns %u\n", (unsigned long long)g_devwav_frames, R.underruns, R.overruns); }
}
}
void audio_hold(bool on) { std::lock_guard<std::mutex> lk(g_ring.m); if (!on && g_ring.hold) { g_ring.post_load_at = g_devwav_frames + (uint64_t)g_ring.rate; g_ring.post_load_pending = true; g_ring.prefill_ms = kPostLoadPrefillMs; g_ring.mark_armed = true; } if (on != g_ring.hold) fprintf(stderr, "[audio] hold %s at device frame %llu rate %d underruns %u overruns %u\n", on ? "on" : "off", (unsigned long long)g_devwav_frames, g_ring.rate, g_ring.underruns, g_ring.overruns); g_ring.hold = on; if (!on) { g_ring.rd = g_ring.wr; g_ring.playing = false; g_ring.phase = 0; g_ring.gain = 0.f; } }   // release: pre-hold samples dropped, resampler reset, playback restarts with a fade-in
bool audio_open() {
    if (getenv("TAK2_AUDIO_CLOCK")) {   // release-gate runs: measure the ring against an exact clock, as a real device's clock would (SDL's dummy driver is not real time)
        g_ring.rate = 48000; g_ring.cap = (size_t)kSrcRate * 2; g_ring.buf.assign(g_ring.cap * 2, 0); g_clock_sink = true;
        g_sink_thread = std::thread([] { auto t0 = std::chrono::steady_clock::now(); uint64_t delivered = 0; while (!g_sink_quit.load()) { std::this_thread::sleep_for(std::chrono::milliseconds(5)); double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); uint64_t target = (uint64_t)(el * 48000.0); if (target > delivered) { audio_cb(nullptr, nullptr, (int)((target - delivered) * 2 * sizeof(float)), 0); delivered = target; } } });
        fprintf(stderr, "[audio] clocked sink (no device): 48000 Hz exact, game 32 kHz resampled in the app, prefill %d ms\n", kPrefillMs);
        return true;
    }
    // Aurora initialises only EVENTS|VIDEO|GAMEPAD...: without this call SDL_OpenAudioDeviceStream fails ("Audio subsystem is not initialized") and a windowed run is silent
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) { fprintf(stderr, "[audio] SDL audio init failed: %s\n", SDL_GetError()); return false; }
    SDL_AudioSpec dev = {}; int dframes = 0;
    if (!SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &dev, &dframes) || dev.freq <= 0) { dev.freq = 48000; }
    g_ring.rate = dev.freq; g_ring.cap = (size_t)kSrcRate * 2; g_ring.buf.assign(g_ring.cap * 2, 0);
    SDL_AudioSpec spec = {}; spec.format = SDL_AUDIO_F32; spec.channels = 2; spec.freq = dev.freq;
    g_game_audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audio_cb, nullptr);
    if (!g_game_audio) { fprintf(stderr, "[audio] cannot open the playback device: %s\n", SDL_GetError()); return false; }
    if (getenv("TAK2_AUDIO_MUTE")) SDL_SetAudioStreamGain(g_game_audio, 0.f);   // offscreen measurement against the real device clock, silently
    SDL_ResumeAudioStreamDevice(g_game_audio);
    fprintf(stderr, "[audio] playback open: %s, %d Hz f32 stereo (device buffer %d frames), game 32 kHz resampled in the app, prefill %d ms\n", SDL_GetAudioDeviceName(SDL_GetAudioStreamDevice(g_game_audio)), dev.freq, dframes, kPrefillMs);
    return true;
}
void devwav_close() { if (!g_devwav) return; unsigned data = (unsigned)(g_devwav_frames * 4), riff = data + 36, sr = (unsigned)g_devwav_rate, br = sr * 4; unsigned char h[44] = {'R','I','F','F',0,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,2,0,0,0,0,0,0,0,0,0,4,0,16,0,'d','a','t','a'}; memcpy(h + 4, &riff, 4); memcpy(h + 24, &sr, 4); memcpy(h + 28, &br, 4); memcpy(h + 40, &data, 4); fseek(g_devwav, 0, SEEK_SET); fwrite(h, 1, 44, g_devwav); fclose(g_devwav); g_devwav = nullptr; }
void audio_close() { devwav_close(); if (g_clock_sink) { g_sink_quit = true; if (g_sink_thread.joinable()) g_sink_thread.join(); } }
void audio_push(const short* lr, size_t frames) {
    if (!g_game_audio && !g_clock_sink) return;
    AudioRing& R = g_ring; std::lock_guard<std::mutex> lk(R.m);
    if (!R.timed) { R.timed = true; R.t_first = std::chrono::steady_clock::now(); R.out_base = R.out_frames; }
    R.pushed += frames;
    if (R.frames() + frames > (size_t)kSrcRate * kMaxMs / 1000) { size_t drop = R.frames() + frames - (size_t)kSrcRate * kMaxMs / 1000; R.rd += drop; R.overruns++; }
    for (size_t i = 0; i < frames; i++) { size_t w = (R.wr + i) % R.cap; R.buf[w * 2] = lr[2 * i]; R.buf[w * 2 + 1] = lr[2 * i + 1]; }
    R.wr += frames;
}
void audio_rates(double* producer, double* consumer, double* secs) {   // 32 kHz frames per wall-clock second: what the game pushed and what the device would have pulled (output frames scaled by the resampling step)
    AudioRing& R = g_ring; std::lock_guard<std::mutex> lk(R.m); double el = R.timed ? std::chrono::duration<double>(std::chrono::steady_clock::now() - R.t_first).count() : 0;
    *secs = el; *producer = el > 0 ? R.pushed / el : 0; *consumer = el > 0 ? (double)(R.out_frames - R.out_base) * kSrcRate / R.rate / el : 0; }
void audio_stats(unsigned* underruns, unsigned* overruns, double* max_ms) { std::lock_guard<std::mutex> lk(g_ring.m); *underruns = g_ring.under_base ? g_ring.underruns + 1 - g_ring.under_base : 0; *overruns = g_ring.overruns; *max_ms = g_ring.max_buffered * 1000.0 / kSrcRate; }
bool paused() { return g_paused; }
// F9 / Cmd+G: original <-> enhanced picture for a quick comparison. Enhanced = what the run started with (internal resolution = the window's pixel size
// or --scale N, forced anisotropic filtering); original = the console's 640x480 internal frame and the game's own texture filtering. MSAA is fixed
// when Aurora creates its pipelines, so it stays as launched in both.
static float g_launch_scale = 0.f; static bool g_picture_original = false;
void toggle_fullscreen() {
    if (!g_sdl_window) return;
    const bool on = (SDL_GetWindowFlags(g_sdl_window) & SDL_WINDOW_FULLSCREEN) == 0;
    if (SDL_SetWindowFullscreen(g_sdl_window, on)) setting("fullscreen", on ? "on" : "off"); else fprintf(stderr, "[window] cannot switch full screen: %s\n", SDL_GetError());
}
void request_state(int what) { g_state_req = what; note_req(what); }   // 1 save / 2 load the current slot, as F5 / F8
void toggle_picture() {
    g_picture_original = !g_picture_original;
    if (g_picture_original) { VISetFrameBufferScale(1.0f); aurora_set_force_anisotropy(0); aurora_set_lighting(false, false); set_hud_timed("Picture: original (640x480, game texture filtering, per-vertex lighting)", 2.0); }
    else { VISetFrameBufferScale(g_launch_scale); aurora_set_force_anisotropy(g_pre_aniso > 1 ? (uint16_t)g_pre_aniso : 0); aurora_set_lighting(g_light_pp, g_light_pp && g_light_spec); set_hud_timed(g_light_pp ? "Picture: enhanced (per-pixel lighting)" : "Picture: enhanced", 2.0); }
}
bool picture_original() { return g_picture_original; }
static std::atomic<bool> g_fps60{false};
void set_fps60(bool on) { g_fps60 = on; }
bool fps60() { return g_fps60.load(); }
bool lighting_specular() { return g_light_spec; }
void toggle_specular() { g_light_spec = !g_light_spec; if (!g_picture_original) aurora_set_lighting(g_light_pp, g_light_pp && g_light_spec); set_hud_timed(std::string("Specular highlights: ") + (g_light_spec ? "on" : "off"), 2.0); }
void toggle_lighting() {   // Game menu "Lighting: Original / Per-pixel" (enhanced picture only)
    g_light_pp = !g_light_pp; if (!g_picture_original) aurora_set_lighting(g_light_pp, g_light_pp && g_light_spec);
    set_hud_timed(g_picture_original ? std::string("Lighting: ") + (g_light_pp ? "per-pixel" : "original") + " (applies to the enhanced picture, " + kPictureKeys + ")" : std::string("Lighting: ") + (g_light_pp ? "per-pixel" : "original"), 2.0); }
void set_display(int efb_width, float scale) {
    g_launch_scale = scale > 0.f ? scale : 0.f;
    if (efb_width > 640) g_efb_w = efb_width;
    if (efb_width > 640) {   // the game still renders 480 lines; a wider logical frame buffer makes Aurora keep the window's aspect instead of letterboxing to 4:3
        static GXRenderModeObj rm; memset(&rm, 0, sizeof rm); rm.fbWidth = (u16)efb_width; rm.efbHeight = 480; rm.xfbHeight = 480; rm.viWidth = (u16)efb_width; rm.viHeight = 480; VIConfigure(&rm);
    }
    if (scale > 0.f) VISetFrameBufferScale(scale);
}
void set_hud(const std::string& text) { std::lock_guard<std::mutex> lk(g_hudm); g_hud = text; g_hud_timed = false; }
void set_blackout(bool on) { aurora_set_blackout(on); }
void audio_pause(bool on) { if (!g_game_audio) return; if (on) SDL_PauseAudioStreamDevice(g_game_audio); else SDL_ResumeAudioStreamDevice(g_game_audio); }
void shutdown() { aurora_shutdown(); }

// ---- in-game pause menu (2026-10-12): Esc, or a tap of the controller's Back/Create button (alone: Back held with R1/L1/D-pad stays the save-state
// combo). The emulation stops at its next retrace (the presenter shows the last frame again with the menu on top, audio paused). Pages: Resume, Save
// State (8 slots, time stamps from the slot files), Load State, Settings (picture, lighting, specular, fullscreen), Quit to Launcher. Keys: Up/Down,
// Enter/A choose, Esc/Backspace/B back; the mouse works too. Colours follow the launcher (dark panels, yellow accent). After it closes, the controller
// is held neutral until every button is released, so the press that closed the menu never reaches the game.
namespace {
enum { P_MAIN, P_SAVE, P_LOAD, P_SETTINGS, P_QUIT };
struct MItem { std::string label, value; int id; bool enabled; };
std::atomic<bool> g_menu_open{false}; std::atomic<bool> g_pad_hold{false};
int g_menu_page = P_MAIN, g_menu_sel = 0; std::string g_menu_state_dir; std::vector<ImVec4> g_menu_rects; std::vector<int> g_menu_ids; std::mutex g_menum;
std::string slot_info(int n) {
    if (g_menu_state_dir.empty()) return "";
    struct stat sb; std::string p = g_menu_state_dir + "/slot" + std::to_string(n) + ".t2s";
    if (stat(p.c_str(), &sb) != 0) return "";
    char b[64]; struct tm tmv; time_t t = sb.st_mtime; localtime_r(&t, &tmv); strftime(b, sizeof b, "%a %d %b  %H:%M", &tmv); return b;
}
std::string lvl(float v) { return v <= 0.f ? "Off" : v < 0.4f ? "Low" : v < 0.75f ? "Medium" : "High"; }
float next_lvl(float v) { return v <= 0.f ? 0.3f : v < 0.4f ? 0.6f : v < 0.75f ? 1.0f : 0.f; }   // Off -> Low -> Medium -> High -> Off
std::vector<MItem> menu_items() {
    std::vector<MItem> v;
    switch (g_menu_page) {
    case P_MAIN: v = {{"Resume", "", 1, true}, {"Save State", "", 2, true}, {"Load State", "", 3, true}, {"Settings", "", 4, true}, {kQuitLabel, "", 5, true}}; break;
    case P_SAVE: case P_LOAD:
        for (int n = 1; n <= 8; n++) { std::string inf = slot_info(n); v.push_back({"Slot " + std::to_string(n), inf.empty() ? "empty" : inf, (g_menu_page == P_SAVE ? 100 : 200) + n, g_menu_page == P_SAVE || !inf.empty()}); }
        v.push_back({"Back", "", 9, true}); break;
    case P_SETTINGS:
        v = {{"Picture", shell::picture_original() ? "Original" : "Enhanced", 301, true}, {"Lighting", shell::lighting_per_pixel() ? "Per-pixel" : "Original", 302, true},
             {"Specular highlights", shell::lighting_specular() ? "On" : "Off", 303, shell::lighting_per_pixel()},
             {"Ambient occlusion", lvl(shell::look_settings().ssao), 305, true}, {"Bloom", lvl(shell::look_settings().bloom), 306, true},
             {"Colour", shell::look_settings().grade <= 0.f ? "Off" : shell::look_settings().grade_mode == 1 ? "Vivid" : shell::look_settings().grade_mode == 2 ? "Warm" : "Natural", 307, true},
             {"Sharpening", lvl(shell::look_settings().sharpen), 308, true}, {"Frame rate", shell::fps60() ? "60 (smooth)" : "30 (original)", 309, true}, {"Fullscreen", g_sdl_window && (SDL_GetWindowFlags(g_sdl_window) & SDL_WINDOW_FULLSCREEN) ? "On" : "Off", 304, true}, {"Back", "", 9, true}}; break;
    case P_QUIT: v = {{kQuitLabel, "", 501, true}, {"Cancel", "", 9, true}}; break;
    }
    return v;
}
void menu_set(bool open) {
    if (open == g_menu_open.load()) return;
    g_menu_open = open; g_menu_page = P_MAIN; g_menu_sel = 0; shell::audio_pause(open);
    if (!open) g_pad_hold = true;
    fprintf(stderr, "[menu] %s\n", open ? "open" : "closed");
}
void menu_go(int page) { g_menu_page = page; g_menu_sel = 0; }
void menu_activate(int id) {
    if (id == 1) menu_set(false);
    else if (id == 2) menu_go(P_SAVE); else if (id == 3) menu_go(P_LOAD); else if (id == 4) menu_go(P_SETTINGS); else if (id == 5) menu_go(P_QUIT);
    else if (id == 9) menu_go(P_MAIN);
    else if (id > 100 && id <= 108) { g_state_slot = id - 100; menu_set(false); g_state_req = 1; note_req(1); }   // the save runs at the next retrace (the emulation must run again for it)
    else if (id > 200 && id <= 208) { g_state_slot = id - 200; menu_set(false); g_state_req = 2; note_req(2); }
    else if (id == 309) { shell::set_fps60(!shell::fps60()); shell::setting("framerate", shell::fps60() ? "60" : "30"); shell::set_hud_timed(shell::fps60() ? "Frame rate: 60 (smooth: camera and objects interpolated)" : "Frame rate: 30 (original)", 2.0); }
    else if (id >= 305 && id <= 308) { auto ls = shell::look_settings();
        if (id == 305) ls.ssao = next_lvl(ls.ssao); else if (id == 306) ls.bloom = next_lvl(ls.bloom); else if (id == 308) ls.sharpen = next_lvl(ls.sharpen);
        else { if (ls.grade <= 0.f) { ls.grade = 0.7f; ls.grade_mode = 0; } else if (ls.grade_mode < 2) ls.grade_mode++; else ls.grade = 0.f; }   // Off -> Natural -> Vivid -> Warm -> Off
        shell::set_look_settings(ls);
        auto num = [](float v) { char b[16]; snprintf(b, sizeof b, "%.1f", v); return std::string(v > 0.f ? b : "off"); };
        shell::setting("occlusion", num(ls.ssao)); shell::setting("bloom", num(ls.bloom)); shell::setting("sharpening", num(ls.sharpen));
        shell::setting("colour", ls.grade > 0.f ? std::string(ls.grade_mode == 1 ? "vivid:" : ls.grade_mode == 2 ? "warm:" : "natural:") + num(ls.grade) : "off"); }
    else if (id == 301) shell::toggle_picture(); else if (id == 302) { shell::toggle_lighting(); shell::setting("lighting", shell::lighting_per_pixel() ? "pixel" : "original"); } else if (id == 303) { shell::toggle_specular(); shell::setting("specular", shell::lighting_specular() ? "on" : "off"); } else if (id == 304) shell::toggle_fullscreen();
    else if (id == 501) { fprintf(stderr, "[menu] quit\n"); g_quit = true; }
}
void menu_move(int d) { auto v = menu_items(); int n = (int)v.size(); for (int k = 0; k < n; k++) { g_menu_sel = (g_menu_sel + d + n) % n; if (v[g_menu_sel].enabled) break; } }
void menu_choose() { auto v = menu_items(); if (g_menu_sel >= 0 && g_menu_sel < (int)v.size() && v[g_menu_sel].enabled) menu_activate(v[g_menu_sel].id); }
void menu_back() { if (g_menu_page == P_MAIN) menu_set(false); else menu_go(P_MAIN); }
}
bool menu_open() { return g_menu_open.load(); }
bool menu_pad_hold() { return g_pad_hold.load(); }
void menu_pad_release() { g_pad_hold = false; }
void set_menu_state_dir(const std::string& d) { g_menu_state_dir = d; }
bool menu_event(const SDL_Event& ev) {   // true = consumed by the menu
    std::lock_guard<std::mutex> lk(g_menum);
    if (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat && ev.key.scancode == SDL_SCANCODE_ESCAPE && !g_menu_open) { menu_set(true); return true; }
    if (!g_menu_open) return false;
    if (ev.type == SDL_EVENT_KEY_DOWN) {
        switch (ev.key.scancode) {
        case SDL_SCANCODE_UP: menu_move(-1); break; case SDL_SCANCODE_DOWN: menu_move(1); break;
        case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: case SDL_SCANCODE_SPACE: if (!ev.key.repeat) menu_choose(); break;
        case SDL_SCANCODE_ESCAPE: case SDL_SCANCODE_BACKSPACE: if (!ev.key.repeat) menu_back(); break;
        default: return false;   // Cmd+Q, F-keys etc. keep working
        }
        return true;
    }
    if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        switch (ev.gbutton.button) {
        case SDL_GAMEPAD_BUTTON_DPAD_UP: menu_move(-1); break; case SDL_GAMEPAD_BUTTON_DPAD_DOWN: menu_move(1); break;
        case SDL_GAMEPAD_BUTTON_SOUTH: menu_choose(); break; case SDL_GAMEPAD_BUTTON_EAST: menu_back(); break;
        case SDL_GAMEPAD_BUTTON_START: menu_set(false); break; default: break;
        }
        return true;
    }
    if (ev.type == SDL_EVENT_MOUSE_MOTION || ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        float mx = ev.type == SDL_EVENT_MOUSE_MOTION ? ev.motion.x : ev.button.x, my = ev.type == SDL_EVENT_MOUSE_MOTION ? ev.motion.y : ev.button.y;
        auto v = menu_items();
        for (size_t i = 0; i < g_menu_rects.size() && i < v.size(); i++) { const ImVec4& r = g_menu_rects[i]; if (mx >= r.x && mx <= r.z && my >= r.y && my <= r.w && v[i].enabled) { g_menu_sel = (int)i; if (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN && ev.button.button == SDL_BUTTON_LEFT) menu_choose(); break; } }
        return true;
    }
    return false;
}
void menu_toggle_from_pad() { std::lock_guard<std::mutex> lk(g_menum); menu_set(!g_menu_open.load()); }
void draw_menu() {
    std::lock_guard<std::mutex> lk(g_menum);
    if (!g_menu_open) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList(); ImVec2 ds = ImGui::GetIO().DisplaySize; ImFont* f = ImGui::GetFont();
    const ImU32 accent = IM_COL32(255, 201, 60, 255), panel = IM_COL32(12, 15, 22, 238), item = IM_COL32(32, 36, 46, 255), white = IM_COL32(255, 255, 255, 255), dim = IM_COL32(255, 255, 255, 120), dark = IM_COL32(12, 15, 22, 255);
    dl->AddRectFilled(ImVec2(0, 0), ds, IM_COL32(0, 0, 0, 140));
    auto v = menu_items(); if (g_menu_sel >= (int)v.size()) g_menu_sel = 0;
    float sc = std::clamp(ds.y / 720.f, 0.75f, 2.0f), pad = 26.f * sc, gap = 8.f * sc, pw = 520.f * sc;
    float ih = std::min(44.f * sc, (ds.y * 0.94f - pad * 2 - 76.f * sc) / (float)v.size() - gap), fs = std::min(22.f * sc, ih * 0.55f);   // long pages (Settings) shrink to fit the window
    float ph = pad * 2 + 46.f * sc + v.size() * (ih + gap) + 30.f * sc, px = (ds.x - pw) / 2, py = std::max(10.f, (ds.y - ph) / 2);
    dl->AddRectFilled(ImVec2(px, py), ImVec2(px + pw, py + ph), panel, 16.f * sc);
    dl->AddRect(ImVec2(px, py), ImVec2(px + pw, py + ph), IM_COL32(255, 201, 60, 70), 16.f * sc, 0, 1.5f * sc);
    static const char* titles[] = {"Paused", "Save State", "Load State", "Settings", "Quit?"};
    dl->AddText(f, 30.f * sc, ImVec2(px + pad, py + pad - 4.f * sc), accent, titles[g_menu_page]);
    float y = py + pad + 46.f * sc; g_menu_rects.clear();
    for (size_t i = 0; i < v.size(); i++) {
        bool sel = (int)i == g_menu_sel; ImVec2 a(px + pad, y), b(px + pw - pad, y + ih);
        dl->AddRectFilled(a, b, sel ? accent : item, 10.f * sc);
        ImU32 tc = !v[i].enabled ? dim : sel ? dark : white;
        dl->AddText(f, fs, ImVec2(a.x + 16.f * sc, a.y + (ih - fs) / 2), tc, v[i].label.c_str());
        if (!v[i].value.empty()) { ImVec2 vs = f->CalcTextSizeA(fs * 0.85f, FLT_MAX, 0.f, v[i].value.c_str()); dl->AddText(f, fs * 0.85f, ImVec2(b.x - 16.f * sc - vs.x, a.y + (ih - fs * 0.85f) / 2), sel ? dark : (v[i].enabled ? IM_COL32(255, 201, 60, 220) : dim), v[i].value.c_str()); }
        g_menu_rects.push_back(ImVec4(a.x, a.y, b.x, b.y)); y += ih + gap;
    }
    const char* hint = "Up/Down select   Enter / A choose   Esc / B back";
    dl->AddText(f, 15.f * sc, ImVec2(px + pad, py + ph - pad + 2.f * sc), dim, hint);
}
}
