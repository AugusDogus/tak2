// The whole-game AOT candidate (CMake target tak2_aot) keeps its own card/save-state folders (card-aot, states-aot, + "-experimental" with
// --overrides), so a test of it can never write the player's real card or states, nor the experimental build's.
#ifndef TAK2_FOLDER_TAG
#define TAK2_FOLDER_TAG ""
#endif
#include <csignal>
#include <pthread.h>
#include <time.h>
#ifdef __linux__
#include <unistd.h>
#endif
#include <filesystem>
#include <sys/stat.h>
// main_aurora - Milestone A: the real game code (DOL on the interpreter, host-built overrides optional) running behind an Aurora window.
// Threads: the main thread owns the window and the frame loop (SDL/Metal want the main thread on macOS); the game runs on one emulation
// thread (which is the guest's main OS thread; further guest threads are host threads created by OsHle). Every VIWaitForRetrace that
// completes a frame hands the baton to the main thread, which pumps events, renders and releases the game: the window paces the game.
//   tak2 --dol main.dol --env build/port/env --iso disc.iso [--headless] [--frames N] [--seconds S] [--overrides] [--steps N]
#include "boot.h"
#include "screen.h"
#ifdef TAK2_HOST_OVERRIDES
#include "verify.h"
#endif
#include "shell.h"
#include "settings.h"
#include <atomic>
#include "platform.h"
#include <algorithm>
#include "replay.h"
#include <chrono>
#include <condition_variable>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <deque>
#include <set>
#include <vector>
#include <memory>
#include <mutex>
#include <thread>
#ifdef TAK2_HOST_OVERRIDES
void install_host_overrides(Cpu&);
std::vector<unsigned> host_override_addrs();
std::vector<std::pair<unsigned, int>> host_override_kinds();
void gm_bind(Cpu&, GuestMem&);
#endif
// TAK2_TEXTWATCH=1: log every guest write into the game's .text (0x80003100-0x80344A60, cached or uncached mirror), once per 32-byte line with the
// writing pc. Whole-game AOT translates .text ahead of time, so any self-modification must be known (2026-10-11).
static double g_game_fps = 0;   // DISTINCT pictures per second (the presented image read back; [present])
static int g_ip_done_s = -1, g_ip_late_s = 0, g_ip_skip_s = 0;   // 60 fps: in-between pictures / ticks without one (presenter late, camera cut) in the last second, for the title
static double g_game_speed = 0;   // game clock: guest seconds per real second ([present]); 1.00 = normal speed
static void install_textwatch(GuestMem& mem, Cpu& cpu) {
    if (!getenv("TAK2_TEXTWATCH")) return;
    static std::set<u32> seen; static Cpu* c = &cpu;
    mem.write_hook = [](u32 a, int sz, u32 v) {
        u32 p = (a & 0x0fffffffu) | 0x80000000u;
        if (p < 0x80344A60u && (uint64_t)p + (u32)sz > 0x80003100u && seen.insert(std::max(p, 0x80003100u) & ~31u).second)
            fprintf(stderr, "[textwatch] write %08X size %d value %08X at pc %08X\n", a, sz, v, c->pc);
    };
    fprintf(stderr, "[textwatch] on\n");
}


#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include <sys/stat.h>
// the ffmpeg that decodes the Bink movies: $TAK2_FFMPEG, else a copy next to the executable (or in the app bundle's Resources), else the one on the PATH
static std::string find_ffmpeg() {
    if (const char* e = getenv("TAK2_FFMPEG")) return e;
    std::string dir;
#if defined(__APPLE__)
    char buf[4096]; uint32_t n = sizeof buf; if (_NSGetExecutablePath(buf, &n) == 0) dir = buf;
#elif defined(__linux__)
    char buf[4096]; ssize_t n = readlink("/proc/self/exe", buf, sizeof buf - 1); if (n > 0) { buf[n] = 0; dir = buf; }
#endif
    size_t sl = dir.rfind('/'); if (sl != std::string::npos) {
        dir = dir.substr(0, sl);
        for (const char* rel : {"/ffmpeg", "/../Resources/ffmpeg", "/../Resources/rt/ffmpeg"}) { std::string c = dir + rel; struct stat st; if (stat(c.c_str(), &st) == 0) return c; }
    }
    return "ffmpeg";
}
// TAK2_PACELOG=FILE: one line per retrace (ms): when the emulation began and ended it, its CPU time, when the window thread took it and was done with it, its CPU time, what
// the in-between picture cost, the render thread's time for the last picture and the lead. CPU time below wall time: the thread waited or had no core
static double now_ms() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static double cpu_ms() { struct timespec t; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t); return t.tv_sec * 1000.0 + t.tv_nsec / 1e6; }
struct PaceRow { double emu0 = 0, emu1 = 0, emu_cpu = 0; };
static PaceRow g_pace[64]; static FILE* g_pacelog = nullptr;
static std::mutex g_movie_m; static std::condition_variable g_movie_cv;

void install_crash_backtrace();

static std::atomic<unsigned long long> g_native_calls{0}; static int g_native_active = 0;
static volatile u32 g_ov_ring[64]; static volatile unsigned g_ov_ringn = 0;   // the last native overrides entered (printed at a halt / crash: all-on discovery)
static std::vector<u32> g_ov_active;   // stack of native overrides being executed (entered, not yet returned)
extern void (*g_crash_extra)(FILE*);
static void print_ov_ring(FILE* f) { unsigned n = g_ov_ringn; fprintf(f, "[ovring] last native functions entered (oldest first):"); for (unsigned k = n > 64 ? n - 64 : 0; k < n; k++) fprintf(f, " %08X", g_ov_ring[k % 64]); fprintf(f, "\n"); }   // --fps HUD: decompiled (native) functions running
static bool g_in_loop = false;   // the window loop runs
static std::function<int(int)> g_sched;   // TAK2_ANCHOR schedule shift (frame -> effective frame)
int main(int argc, char** argv) {
#ifdef __linux__
    platform::tune_malloc();
#endif
    install_crash_backtrace();
    static Settings settings;   // --config FILE: its options come first, those of the command line win
    std::vector<std::string> argv_all(argv, argv + 1);
    for (int i = 1; i + 1 < argc; i++) if (std::string(argv[i]) == "--config") { settings.open(argv[i + 1]); for (auto& o : settings.options()) argv_all.push_back(o); break; }
    argv_all.insert(argv_all.end(), argv + 1, argv + argc);
    std::vector<char*> argv_ptr; for (auto& a : argv_all) argv_ptr.push_back(a.data()); argv_ptr.push_back(nullptr);
    argc = (int)argv_all.size(); argv = argv_ptr.data();
    std::string new_disc; int win_w = 0, win_h = 0; bool stereo = true;
    std::vector<std::pair<int, std::string>> key_at, key_after;
    bool light_pp = false, light_spec = false, wide_proj_only = false;   // --fps60 (shell::fps60): 60 fps by interpolation (interp.h), enhanced picture only
    std::string look_spec;   // --look "ssao=0.6,bloom=0.4,grade=vivid:0.7,sharpen=0.3" (enhanced Look post-process; strengths 0..1, absent = off)
    bool fmv_off = false; struct StateAt { int frame; bool save; int slot; }; std::vector<StateAt> state_at; bool wide_effects = true; int msaa_n = 0, aniso_n = -1; int aspect_w = 640; float scale_n = 0; std::string dump_tex_dir, repl_tex_dir; bool show_fps = false; std::string save_state_path, load_state_path; int save_state_frame = -1; std::string rec_path, replay_path; int hash_every = 0, hash_from = 0; std::string wav_path, goto_name, card_dir = "tak2_saves"; bool no_aot = false, no_card = false, force_card = false, touch = false, fast_clock = false; int tele_frame = -1; float tele_x = 0, tele_y = 0, tele_z = 0; int goto_frame = -1; bool mute = false; std::string dolp, envd, isop, shot_pat; std::vector<int> shot_frames; struct Press { int frame, hold; unsigned mask; int port; }; std::vector<Press> presses; bool headless = false, overrides = false, screen_log = false, verify_ov = false, visible = false, fast = false, native_ax = true, tail = false, fmv = false, shot_exit = false, native_gx = true, gx_log = false; int max_frames = 0; double max_seconds = 0; u64 steps = ~0ull;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--dol" && i + 1 < argc) dolp = argv[++i]; else if (a == "--env" && i + 1 < argc) envd = argv[++i]; else if (a == "--iso" && i + 1 < argc) isop = argv[++i];
        else if (a == "--config" && i + 1 < argc) i++;   // read above
        else if (a == "--disc" && i + 1 < argc) isop = new_disc = argv[++i];   // --iso, and the settings file remembers it
        else if (a == "--window-size" && i + 1 < argc) sscanf(argv[++i], "%dx%d", &win_w, &win_h);
        else if (a == "--fullscreen") shell::preset_fullscreen(true);
        else if (a == "--sound" && i + 1 < argc) stereo = std::string(argv[++i]) != "mono";
        else if (a == "--keyboard-player" && i + 1 < argc) shell::preset_keyboard_player(atoi(argv[++i]));
        else if (a == "--record" && i + 1 < argc) rec_path = argv[++i]; else if (a == "--replay" && i + 1 < argc) replay_path = argv[++i]; else if (a == "--hash-every" && i + 1 < argc) hash_every = atoi(argv[++i]); else if (a == "--hash-from" && i + 1 < argc) hash_from = atoi(argv[++i]);
        else if (a == "--save-state" && i + 1 < argc) { std::string v = argv[++i]; size_t c = v.rfind(':'); if (c == std::string::npos) { fprintf(stderr, "--save-state FILE:FRAME\n"); return 2; } save_state_path = v.substr(0, c); save_state_frame = atoi(v.c_str() + c + 1); } else if (a == "--load-state" && i + 1 < argc) load_state_path = argv[++i];
        else if (a == "--lighting" && i + 1 < argc) light_pp = std::string(argv[++i]) == "pixel"; else if (a == "--look" && i + 1 < argc) look_spec = argv[++i]; else if (a == "--fps60") shell::set_fps60(true); else if (a == "--wide-projection-only") wide_proj_only = true; else if (a == "--specular") light_spec = true; else if (a == "--wide-effects") wide_effects = true; else if (a == "--no-wide-effects") wide_effects = false; else if (a == "--fps") show_fps = true; else if (a == "--dump-textures") { dump_tex_dir = (i + 1 < argc && argv[i + 1][0] != '-') ? argv[++i] : "textures/dump"; } else if (a == "--textures" && i + 1 < argc) repl_tex_dir = argv[++i]; else if (a == "--aspect" && i + 1 < argc) { std::string v = argv[++i]; int an = 0, ad = 0; if (sscanf(v.c_str(), "%d:%d", &an, &ad) == 2 && ad > 0 && an > ad * 4 / 3) aspect_w = 480 * an / ad; else if (v != "4:3") fprintf(stderr, "--aspect: use 4:3 (default) or a wider ratio such as 16:9, 16:10, 21:9\n"); } else if (a == "--scale" && i + 1 < argc) scale_n = (float)atof(argv[++i]); else if (a == "--msaa" && i + 1 < argc) msaa_n = atoi(argv[++i]); else if (a == "--aniso" && i + 1 < argc) aniso_n = atoi(argv[++i]);
        else if (a == "--screenshot" && i + 1 < argc) { shot_pat = argv[++i]; native_gx = true; }
        else if (a == "--shot-frames" && i + 1 < argc) { std::string l = argv[++i]; size_t p = 0; while (p < l.size()) { size_t q = l.find(',', p); if (q == std::string::npos) q = l.size(); shot_frames.push_back(atoi(l.substr(p, q - p).c_str())); p = q + 1; } }
        else if (a == "--key-at" && i + 1 < argc) { std::string v = argv[++i]; size_t c = v.find(':'); key_at.push_back({atoi(v.substr(0, c).c_str()), v.substr(c + 1)}); }   // FRAME:KEY  (F5/F8/CMD_S/CMD_L/CMD_1..): a real SDL key event when frame FRAME is presented
        else if (a == "--key-movie" && i + 1 < argc) { std::string v = argv[++i]; size_t c1 = v.find(':'), c2 = v.find(':', c1 + 1); shell::movie_key(v.substr(0, c1), atoi(v.substr(c1 + 1, c2 - c1 - 1).c_str()), v.substr(c2 + 1)); }   // MOVIE:MS:KEY
        else if (a == "--key-after" && i + 1 < argc) { std::string v = argv[++i]; size_t c = v.find(':'); key_after.push_back({atoi(v.substr(0, c).c_str()), v.substr(c + 1)}); }   // MS:KEY: by wall clock (works during movies)
        else if (a == "--press" && i + 1 < argc) {   // FRAME:BUTTON[+BUTTON...][:HOLD]  e.g. 620:A:3 or 700:DOWN+A; P2+A: the second player
            std::string l = argv[++i]; int f = atoi(l.c_str()); size_t c1 = l.find(':'); std::string names = c1 == std::string::npos ? "" : l.substr(c1 + 1); int hold = 3;
            size_t c2 = names.find(':'); if (c2 != std::string::npos) { hold = atoi(names.c_str() + c2 + 1); names = names.substr(0, c2); }
            static const std::pair<const char*, unsigned> bn[] = {{"LEFT", 1}, {"RIGHT", 2}, {"DOWN", 4}, {"UP", 8}, {"Z", 0x10}, {"R", 0x20}, {"L", 0x40}, {"A", 0x100}, {"B", 0x200}, {"X", 0x400}, {"Y", 0x800}, {"START", 0x1000}, {"SRIGHT", 0x10000}, {"SLEFT", 0x20000}, {"SUP", 0x40000}, {"SDOWN", 0x80000}};   // S* = left stick full deflection
            unsigned mask = 0; int port = 0; size_t p = 0; while (p <= names.size()) { size_t q = names.find('+', p); if (q == std::string::npos) q = names.size(); std::string t = names.substr(p, q - p); if (t == "P2") port = 1; for (auto& b : bn) if (t == b.first) mask |= b.second; p = q + 1; }
            presses.push_back({f, hold, mask, port});
        }
        else if (a == "--window") visible = true; else if (a == "--no-aot") no_aot = true; else if (a == "--fast-clock") fast_clock = true; else if (a == "--touch") touch = true; else if (a == "--no-card") no_card = true; else if (a == "--card") force_card = true; else if (a == "--card-dir" && i + 1 < argc) card_dir = argv[++i]; else if (a == "--wav" && i + 1 < argc) wav_path = argv[++i]; else if (a == "--tele" && i + 4 < argc) { tele_frame = atoi(argv[++i]); tele_x = (float)atof(argv[++i]); tele_y = (float)atof(argv[++i]); tele_z = (float)atof(argv[++i]); } else if (a == "--goto-level" && i + 2 < argc) { goto_name = argv[++i]; goto_frame = atoi(argv[++i]); } else if (a == "--mute") mute = true; else if (a == "--fast") fast = true; else if (a == "--verify-overrides") { verify_ov = true; overrides = true; } else if (a == "--stub-gx") native_gx = false; else if (a == "--stub-ax") native_ax = false; else if (a == "--fmv") fmv = true; else if (a == "--no-fmv") { fmv = false; fmv_off = true; } else if (a == "--shot-exit") shot_exit = true; else if (a == "--state-at" && i + 1 < argc) { int f = 0, sl = 1; char kind[8] = {0}; if (sscanf(argv[++i], "%d:%7[a-z]:%d", &f, kind, &sl) >= 2) state_at.push_back({f, kind[0] == 's', sl}); }   // --state-at FRAME:save|load:SLOT (scripted save states, what F5/F8 do)
        else if (a == "--native-ax") native_ax = true; else if (a == "--trace-tail") tail = true;
        else if (a == "--native-gx") native_gx = true; else if (a == "--gx-log") gx_log = native_gx = true; else if (a == "--screen-log") screen_log = true; else if (a == "--headless") headless = true; else if (a == "--overrides") overrides = true;
        else if (a == "--frames" && i + 1 < argc) max_frames = atoi(argv[++i]); else if (a == "--seconds" && i + 1 < argc) max_seconds = atof(argv[++i]);
        else if (a == "--steps" && i + 1 < argc) steps = strtoull(argv[++i], 0, 10);
        else {
            static const std::set<std::string> with_value = {"--dol", "--env", "--iso", "--config", "--disc", "--window-size", "--sound", "--keyboard-player", "--record", "--replay", "--hash-every", "--hash-from", "--save-state", "--load-state", "--lighting", "--look", "--textures", "--aspect", "--scale", "--msaa", "--aniso",
                "--screenshot", "--shot-frames", "--key-at", "--key-movie", "--key-after", "--press", "--card-dir", "--wav", "--tele", "--goto-level", "--state-at", "--frames", "--seconds", "--steps"};
            fprintf(stderr, with_value.count(a) ? "tak2: the option %s needs a value after it.\n" : "tak2: unknown option %s. The options are in runtime/README.md; tak2 --help lists those of the player.\n", a.c_str()); return 2;
        }
    }
    if (card_dir == "tak2_saves") { const char* home = getenv("HOME"); if (home && *home) {   // default: a per-user folder that survives rebuilding or moving the launcher (--card-dir overrides)
#ifdef __APPLE__
            card_dir = std::string(home) + (std::string("/Library/Application Support/Tak2/card") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));   // --overrides never writes the player's real card (a save written with overrides ON was corrupt, 2026-10-06)
#elif defined(__linux__)
            card_dir = platform::xdg_dir("XDG_DATA_HOME", ".local/share") + (std::string("/card") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));
#else
            card_dir = std::string(home) + (std::string("/.local/share/tak2/card") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));
#endif
        } }
    if (!fmv && !fmv_off) { std::string ff = find_ffmpeg(); struct stat st2; if (ff != "ffmpeg" && stat(ff.c_str(), &st2) == 0) { fmv = true; fprintf(stderr, "[movie] ffmpeg found (%s): the Bink movies play (use --no-fmv to skip them)\n", ff.c_str()); } }   // a release ships ffmpeg next to the executable: the movies are part of the game, not an option
    if (dolp.empty() || envd.empty() || isop.empty()) { fprintf(stderr, "usage: tak2 --dol main.dol --env DIR --iso disc.iso [--headless] [--frames N] [--seconds S] [--overrides] [--steps N] [--screen-log] [--native-gx] [--gx-log] [--press FRAME:BUTTONS[:HOLD]] [--fmv] [--window (visible window; default is a hidden offscreen one)] [--fast (do not pace to 59.94 Hz, for automated runs)] [--screenshot PATTERN (printf-style, frame number) --shot-frames F1,F2,...]\n"); return 2; }

    if (!visible) { platform::set_env("AURORA_HIDDEN", "1"); install_crash_backtrace(); }
    if (std::string why = Disc::problem(isop, dolp); !why.empty()) {
        if (settings.active()) why += " Start the game once with \"tak2 --disc PATH/TO/Tak2.iso\" to tell it where the image is.";
        fprintf(stderr, "tak2: %s\n", why.c_str()); shell::error_box(why); return 1;
    }
#ifdef __linux__
    if (!no_card && !headless && (visible || force_card)) {   // the game itself only says that there is no memory card, or offers to format one with damaged contents
        const std::string card = card_dir + "/MemoryCardA.USA.raw"; std::error_code ec;
        if (std::filesystem::exists(card, ec) && access(card.c_str(), R_OK | W_OK) != 0) {
            const std::string t = "The memory card " + card + " cannot be opened (" + strerror(errno) + "). The game starts without it: nothing can be loaded or saved until its permissions are right.";
            fprintf(stderr, "tak2: %s\n", t.c_str()); shell::error_box(t); }
    }
#endif
    if (settings.active()) {
        if (!new_disc.empty()) { settings.set("disc", std::filesystem::absolute(new_disc).string()); settings.save_if_changed(); }
        shell::on_setting([](const std::string& k, const std::string& v) { settings.set(k, v); settings.save_if_changed(); });
    }
    if (msaa_n <= 0) msaa_n = visible ? 4 : 1;       // windowed default: 4x MSAA + 16x anisotropic (offscreen test runs keep 1 / the game's setting so shots stay comparable)
    if (aniso_n < 0) aniso_n = visible ? 16 : 0;
    if (!headless) shell::preset_quality(msaa_n, aniso_n);
    if (light_pp || light_spec) shell::preset_lighting(light_pp, light_spec);
    if (!look_spec.empty()) { shell::LookSettings ls; std::string v = look_spec + ","; size_t q = 0;
        while (q < v.size()) { size_t e = v.find(',', q), eq = v.find('=', q); if (eq < e) { std::string k = v.substr(q, eq - q), val = v.substr(eq + 1, e - eq - 1);
                if (k == "grade") { size_t c = val.find(':'); std::string m = val.substr(0, c); ls.grade_mode = m == "vivid" ? 1 : m == "warm" ? 2 : 0; ls.grade = c == std::string::npos ? 1.f : (float)atof(val.c_str() + c + 1); }
                else { float f = (float)atof(val.c_str()); if (k == "ssao") ls.ssao = f; else if (k == "bloom") ls.bloom = f; else if (k == "sharpen") ls.sharpen = f; } }
            q = e + 1; }
        shell::preset_look(ls); fprintf(stderr, "[look] ssao %.2f bloom %.2f grade %s %.2f sharpen %.2f\n", ls.ssao, ls.bloom, ls.grade_mode == 1 ? "vivid" : ls.grade_mode == 2 ? "warm" : "natural", ls.grade, ls.sharpen); }   // --lighting pixel [--specular]: enhanced per-pixel lighting (default: the original per-vertex lighting)
    if (!headless && win_h > 0 && !getenv("TAK2_WINDOW_SIZE")) shell::preset_window(aspect_w > 640 ? win_h * aspect_w / 480 : win_w, win_h);
    else if (!headless && (aspect_w > 640 || getenv("TAK2_WINDOW_SIZE"))) shell::preset_window(getenv("TAK2_WINDOW_SIZE") ? atoi(getenv("TAK2_WINDOW_SIZE")) : 720 * aspect_w / 480, getenv("TAK2_WINDOW_SIZE") && strchr(getenv("TAK2_WINDOW_SIZE"), 'x') ? atoi(strchr(getenv("TAK2_WINDOW_SIZE"), 'x') + 1) : 720);
    if (!headless && !shell::init(argc, argv, "Tak 2")) { fprintf(stderr, "window init failed\n"); return 1; }
#ifdef TAK2_MOBILE
    touch = true;
#endif
    if (!headless && touch) shell::touch_enable(true);
    if (!headless) shell::set_display(aspect_w, scale_n);

    if (const char* p = getenv("TAK2_PACELOG")) g_pacelog = fopen(p, "w");
    Game g; if (!dump_tex_dir.empty()) { platform::make_dirs(dump_tex_dir); g.gx.tex.dump_dir = dump_tex_dir; } if (repl_tex_dir.empty() && getenv("TAK2_TEXTURES")) repl_tex_dir = getenv("TAK2_TEXTURES"); if (!repl_tex_dir.empty()) g.gx.tex.repl_dir = repl_tex_dir; g.native_gx = native_gx; g.gx.wide_w = aspect_w; g.gx.wide_drop_composites = !wide_effects; g.native_ax = native_ax; g.gx.enable_translate(native_gx && !headless);
    try { g.init(dolp, envd, isop); } catch (std::exception& e) { fprintf(stderr, "fatal: %s\n", e.what()); return 1; }
    if (!g.have_disc) { fprintf(stderr, "cannot open disc image %s\n", isop.c_str()); return 1; }
    FILE* wavf = nullptr; unsigned wav_bytes = 0;   // --wav FILE: capture the game audio (works offscreen); a visible run also plays it unless --mute
    if (!wav_path.empty()) { wavf = fopen(wav_path.c_str(), "wb"); if (wavf) { unsigned char h[44] = {}; fwrite(h, 1, 44, wavf); } }
    bool play_audio = (visible || getenv("TAK2_PLAY_AUDIO")) && !mute && shell::audio_open();   // TAK2_PLAY_AUDIO=1: open the audio device (SDL_AUDIODRIVER=dummy in tests) without a window, so the whole windowed audio path runs offscreen
    if (wavf || play_audio) g.os.audio_out = [&](const s16* lr, size_t n) { if (wavf) { fwrite(lr, 4, n, wavf); wav_bytes += (unsigned)(n * 4); } if (play_audio) shell::audio_push(lr, n); };
    static std::atomic<int> new_sound{-1};   // the player chose mono (0) or stereo (1) in the game's options: noted by the emulation thread, written to the settings by the window thread
    if (!headless) g.os.on_motors = [](unsigned ports) { shell::set_motors(ports); };
    g.os.stereo = stereo; g.os.on_sound_mode = [](bool s) { new_sound = s; };
    g.os.opt.aram = g.os.opt.alarms = g.os.opt.pad = true; g.os.opt.ax = native_ax; g.os.opt.dvd_delay = true; g.os.opt.fast_clock = fast_clock || getenv("TAK2_FAST_CLOCK") != nullptr;
    { bool paced = (visible || getenv("TAK2_PLAY_AUDIO")) && !fast; g.os.opt.audio_wall = paced && replay_path.empty() && !hash_every && !verify_ov; if (const char* aw = getenv("TAK2_AUDIO_WALL")) g.os.opt.audio_wall = atoi(aw) != 0; }   // paced runs: AX on the wall clock (the console's AI DMA); replays/hashes keep the frame cadence (deterministic)
    InputTape tape_rec, tape_play; bool replaying = false;
    if (!replay_path.empty()) { if (!tape_play.load_any(replay_path)) { fprintf(stderr, "cannot read replay file %s\n", replay_path.c_str()); return 1; } replaying = true; fprintf(stderr, "[replay] %s: %zu frames\n", replay_path.c_str(), tape_play.frames.size()); }
    // TAK2_ANCHOR=NAME:FRAME: everything scheduled after FRAME (presses, bot stages, --state-at) is shifted by how late or early the file NAME actually
    // opens (the gate route's later steps follow the MeetsDJ cutscene, whose start depends on when the tutorial dummy is hit; a frame-fixed schedule then
    // missed control in the first dream world). Until NAME opens, those steps wait.
    static std::string anc_name; static int anc_nom = -1; static int anc_shift = 0; static bool anc_seen = false;
    if (const char* an = getenv("TAK2_ANCHOR")) { std::string v = an; size_t c2 = v.rfind(':'); if (c2 != std::string::npos) { anc_name = v.substr(0, c2); anc_nom = atoi(v.c_str() + c2 + 1); } }
    if (anc_nom >= 0) g_on_open = [&](int f, const std::string& nm) { if (anc_seen) return; std::string a1 = nm, b1 = anc_name; for (auto& ch : a1) ch = tolower(ch); for (auto& ch : b1) ch = tolower(ch);
        if (a1.size() >= b1.size() && a1.compare(a1.size() - b1.size(), b1.size(), b1) == 0) { anc_seen = true; anc_shift = f - anc_nom; fprintf(stderr, "[anchor] %s opened at f%d (scheduled f%d): later steps shifted by %+d frames\n", nm.c_str(), f, anc_nom, anc_shift); } };
    auto sched = [&](int f) -> int { if (anc_nom < 0 || f <= anc_nom) return f; return anc_seen ? f + anc_shift : INT_MAX / 2; };
    g_sched = sched;
    g.os.pad_source = [&](u8* st) {   // st[0..11]: port 1, which the scripted input below plays too
        if (!headless) shell::read_pads(st);
        int fr = g.os.frames(); unsigned mask = 0;
        for (auto& p : presses) { int pf = sched(p.frame); const bool on = fr >= pf && fr < pf + p.hold; if (p.port == 0) { if (on) mask |= p.mask; continue; }
            u8* s = st + 12 * p.port; if (s[10] == 0xff) memset(s, 0, 12);   // the second player's controller is there from the start
            if (on) { s[0] |= p.mask >> 8 & 0x1f; s[1] |= p.mask & 0xff; if (p.mask & 0x10000) s[2] = 100; if (p.mask & 0x20000) s[2] = (u8)-100; if (p.mask & 0x40000) s[3] = 100; if (p.mask & 0x80000) s[3] = (u8)-100; } }
        // TAK2_BOT="F0:X:Z[:TOL[:EVERY[:BUTTONS]]];F1:X:Z..." closed-loop input driver (reads Tak's position from guest memory). The stage with the largest F <= current frame is active: steer Tak (analog stick;
        // camera mapping measured in ST1N1) to the world point (X, Z); within TOL (default 0.3) release the stick and tap BUTTONS (default B) for 5 frames every EVERY frames (default 70; 0 = never).
        // A stage whose target is more than 400 units away (Tak was moved to another area) idles. Stage with X=nan: just tap buttons in place.
        struct BotStage { int f0; float x, z, tol; int every; unsigned btn; std::vector<unsigned> seq; unsigned mvbtn = 0; };
        static std::vector<BotStage> bot; static bool bot_init = false;
        if (!bot_init) { bot_init = true; if (const char* bt = getenv("TAK2_BOT")) { std::string sp = bt; size_t q = 0; while (q < sp.size()) { size_t e = sp.find(';', q); if (e == std::string::npos) e = sp.size(); std::string it = sp.substr(q, e - q); q = e + 1;
            BotStage b2{0, 0, 0, 0.3f, 70, 0x200}; char bn2[32] = {0}, mv2[16] = {0}; int n = sscanf(it.c_str(), "%d:%f:%f:%f:%d:%31[^:]:%15s", &b2.f0, &b2.x, &b2.z, &b2.tol, &b2.every, bn2, mv2); if (n >= 7) { std::string mv = mv2; if (mv == "A") b2.mvbtn = 0x100; else if (mv == "B") b2.mvbtn = 0x200; else if (mv == "X") b2.mvbtn = 0x400; else if (mv == "Y") b2.mvbtn = 0x800; } if (n >= 3) { if (n >= 6) { unsigned m = 0; static const std::pair<const char*, unsigned> bb[] = {{"A", 0x100}, {"B", 0x200}, {"X", 0x400}, {"Y", 0x800}, {"Z", 0x10}, {"R", 0x20}, {"L", 0x40}, {"START", 0x1000}}; std::string nm = bn2; size_t p = 0; while (p <= nm.size()) { size_t qq = nm.find('+', p); if (qq == std::string::npos) qq = nm.size(); for (auto& x : bb) if (nm.substr(p, qq - p) == x.first) m |= x.second; p = qq + 1; } b2.btn = m; }
              if (n >= 6) { std::string all = bn2; size_t p = 0; while (p <= all.size()) { size_t qq = all.find(',', p); if (qq == std::string::npos) qq = all.size(); std::string one = all.substr(p, qq - p); unsigned m = 0; static const std::pair<const char*, unsigned> bb2[] = {{"A", 0x100}, {"B", 0x200}, {"X", 0x400}, {"Y", 0x800}, {"Z", 0x10}, {"R", 0x20}, {"L", 0x40}, {"START", 0x1000}}; size_t p2 = 0; while (p2 <= one.size()) { size_t q3 = one.find('+', p2); if (q3 == std::string::npos) q3 = one.size(); for (auto& x : bb2) if (one.substr(p2, q3 - p2) == x.first) m |= x.second; p2 = q3 + 1; } b2.seq.push_back(m); p = qq + 1; } } bot.push_back(b2); } } } }
        if (!bot.empty()) { const BotStage* cur = nullptr; for (auto& b2 : bot) if (fr >= sched(b2.f0) && (!cur || b2.f0 >= cur->f0)) cur = &b2;
            u32 gl4 = g.mem.rd32(0x80404F64u); u32 pl = gl4 ? g.mem.rd32(gl4 + 0x3dc) : 0;
            if (cur && pl && g.mem.is_ram(pl + 0x40)) { auto Fv = [&](u32 o) { u32 w = g.mem.rd32(pl + o); float x; memcpy(&x, &w, 4); return x; };
                bool here = true, tap = false; float dx = 0, dz = 0, d = 0; if (std::isnan(cur->x)) tap = true; else { dx = cur->x - Fv(0x34); dz = cur->z - Fv(0x3c); d = std::sqrt(dx * dx + dz * dz); if (d > 400.f) here = false; else tap = d <= cur->tol; }
                // adaptive stick->world mapping (the camera yaw differs per area): world step ~ M * stick; M is nudged towards the direction Tak actually moved over the last 6 frames while a stick was held
              static float M[2][2] = {{-0.88f, 1.02f}, {0.88f, 0.88f}}; static float hx[8], hz[8], hsx[8], hsy[8]; static int hn = 0; { float px = Fv(0x34), pz = Fv(0x3c), py = Fv(0x38); static float lastpy = 0; int i = hn++ & 7; hx[i] = px; hz[i] = pz; hsx[i] = st[2] ? (s8)st[2] / 100.f : hsx[(i + 7) & 7]; hsy[i] = st[3] ? (s8)st[3] / 100.f : hsy[(i + 7) & 7];
                  if (hn > 8 && std::fabs(py - lastpy) < 0.15f) { int j = (hn - 6) & 7; float ddx = px - hx[j], ddz = pz - hz[j]; float ax = 0, ay = 0; for (int k = 0; k < 6; k++) { ax += hsx[(j + k) & 7]; ay += hsy[(j + k) & 7]; } ax /= 6; ay /= 6; float sm = std::sqrt(ax * ax + ay * ay), dm = std::sqrt(ddx * ddx + ddz * ddz);
                      if (sm > 0.5f && dm > 0.15f) { float px2 = M[0][0] * ax + M[0][1] * ay, pz2 = M[1][0] * ax + M[1][1] * ay, pm = std::sqrt(px2 * px2 + pz2 * pz2); float tx = ddx / dm * pm, tz = ddz / dm * pm; float k2 = 0.08f / (sm * sm); M[0][0] += k2 * (tx - px2) * ax; M[0][1] += k2 * (tx - px2) * ay; M[1][0] += k2 * (tz - pz2) * ax; M[1][1] += k2 * (tz - pz2) * ay; } } lastpy = py; }
              float det = M[0][0] * M[1][1] - M[0][1] * M[1][0]; if (std::fabs(det) < 1e-3f) det = 1e-3f;
              if (here && !tap) { float sx = (dx * M[1][1] - M[0][1] * dz) / det, sy = (M[0][0] * dz - dx * M[1][0]) / det; float m = std::sqrt(sx * sx + sy * sy); if (m > 1e-4f) { float k = std::min(1.f, std::max(0.65f, d / 2.0f)) * 100.f / m; int ix = (int)(sx * k), iy = (int)(sy * k); st[2] = (u8)(s8)std::max(-100, std::min(100, ix)); st[3] = (u8)(s8)std::max(-100, std::min(100, iy)); } if (cur->mvbtn && (fr - cur->f0) % 45 < 6) { unsigned b = (st[0] << 8 | st[1]) | cur->mvbtn; st[0] = b >> 8; st[1] = b & 0xff; } }
                else if (here && tap && cur->every > 0 && (fr - sched(cur->f0)) % cur->every < 5) { unsigned b = (st[0] << 8 | st[1]) | (cur->seq.empty() ? cur->btn : cur->seq[((fr - sched(cur->f0)) / cur->every) % cur->seq.size()]); st[0] = b >> 8; st[1] = b & 0xff; } } }
        // TAK2_FUZZ=SEED[:FIRSTFRAME]: random input for robustness runs: a new stick direction every 20-60 frames, random A/B/X/Y/Z/L/R taps (A and B most often). Deterministic per seed.
        { static int fz = -2; static unsigned fseed = 0; static int ff0 = 3000; static unsigned long long rs = 0; static int seg_end = 0; static int sx = 0, sy = 0;
          if (fz == -2) { fz = -1; if (const char* fe = getenv("TAK2_FUZZ")) { int a2 = 0, b2 = 3000; if (sscanf(fe, "%d:%d", &a2, &b2) >= 1) { fz = 1; fseed = a2; if (sscanf(fe, "%d:%d", &a2, &b2) == 2) ff0 = b2; rs = 0x9E3779B97F4A7C15ull * (fseed + 1); } } }
          if (fz == 1 && fr >= ff0) { auto rnd = [&]() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (unsigned)(rs >> 11); };
              if (fr >= seg_end) { seg_end = fr + 20 + rnd() % 41; unsigned r = rnd() % 10; if (r < 2) sx = sy = 0; else { double ang = (rnd() % 360) * 3.14159265 / 180.0; sx = (int)(100 * std::cos(ang)); sy = (int)(100 * std::sin(ang)); } }
              st[2] = (u8)(s8)sx; st[3] = (u8)(s8)sy;
              static unsigned cur_btn = 0; if (fr % 20 == 0) { unsigned r = rnd() % 14; cur_btn = r < 3 ? 0x100 : r < 6 ? 0x200 : r == 6 ? 0x400 : r == 7 ? 0x800 : r == 8 ? 0x10 : r == 9 ? 0x40 : r == 10 ? 0x20 : r == 11 ? (1u << (rnd() % 4)) : 0; }   // r == 11: a D-pad tap (menus)
              if (fr % 700 == 350) cur_btn = 0x1000;   // START every ~12 s: pause menus, Options, Save Game screens get reached too
              if (cur_btn && fr % 20 < 5) { unsigned b3 = (st[0] << 8 | st[1]) | cur_btn; st[0] = b3 >> 8; st[1] = b3 & 0xff; } } }
        if (mask) { unsigned b = (st[0] << 8 | st[1]) | (mask & 0xffff); st[0] = b >> 8; st[1] = b & 0xff;
            if (mask & 0x10000) st[2] = 100; if (mask & 0x20000) st[2] = (u8)-100; if (mask & 0x40000) st[3] = 100; if (mask & 0x80000) st[3] = (u8)-100; }
        if (replaying) { for (int port = 1; port < 4; port++) { memset(st + 12 * port, 0, 12); st[12 * port + 10] = 0xff; } if (!(tape_play.v2 ? tape_play.get2(fr, st) : tape_play.get(fr, st))) memset(st, 0, 12); }   // the tape is the whole truth: keyboard, bots and presses are ignored
        else if (!rec_path.empty()) { tape_rec.put(fr, st); tape_rec.put2(fr, st); }
    };
    install_textwatch(g.mem, g.cpu);   // any mode (TAK2_TEXTWATCH)
#ifdef TAK2_HOST_OVERRIDES
    std::unique_ptr<OverrideVerifier> ver;
    if (overrides) {
        g_crash_extra = print_ov_ring;
        signal(SIGUSR1, [](int) { print_ov_ring(stderr); fflush(stderr); });   // a harness that found this run hung asks for the ring before killing it (its own child, by PID)
        gm_bind(g.cpu, g.mem); install_host_overrides(g.cpu);
        if (FILE* df = fopen("runtime/overrides_disabled.txt", "r")) { unsigned a2; char ln[256]; while (fgets(ln, sizeof ln, df)) if (sscanf(ln, "%x", &a2) == 1 && ln[0] != '#') g.cpu.hle.erase(a2); fclose(df); }   // known-bad overrides (docs/port/bad_overrides.md)
        if (!verify_ov) {   // plain --overrides: only the functions the live verifier enabled (runtime/overrides_enabled.txt; produced by --verify-overrides)
            std::set<unsigned> okset; if (FILE* f = fopen(getenv("TAK2_ENABLED_LIST") ? getenv("TAK2_ENABLED_LIST") : "runtime/overrides_enabled.txt", "r")) { unsigned a; while (fscanf(f, "%x", &a) == 1) okset.insert(a); fclose(f); }
            const char* only2 = getenv("TAK2_OVERRIDES_ONLY");   // debugging: restrict to these addresses (hex, space separated), e.g. for tools/port/ddmin.py
            for (unsigned a : host_override_addrs()) { char b2[16]; snprintf(b2, sizeof b2, "%08X", a); if (!okset.count(a) || (only2 && !strstr(only2, b2))) g.cpu.hle.erase(a); }
            for (unsigned a2 : host_override_addrs()) if (g.cpu.hle.count(a2)) g_native_active++;
            fprintf(stderr, "host overrides active: %d (enabled list %zu)\n", g_native_active, okset.size());
            static bool voidret_on = getenv("TAK2_VOIDRET") != nullptr; static std::set<u32> voidset; static std::unordered_map<u32, int> retreads;
            if (voidret_on) { std::string base = getenv("TAK2_VOIDRET"); if (base == "1") base = "build/port"; unsigned x, y;
                if (FILE* f = fopen((base + "/void_overrides.txt").c_str(), "r")) { while (fscanf(f, "%x", &x) == 1) voidset.insert(x); fclose(f); }
                if (FILE* f = fopen((base + "/ret_reads.tsv").c_str(), "r")) { while (fscanf(f, "%x %u", &x, &y) == 2) retreads[x] = (int)y; fclose(f); }
                fprintf(stderr, "[voidret] %zu void overrides, %zu result-reading return sites\n", voidset.size(), retreads.size()); }
            for (unsigned a2 : host_override_addrs()) { auto it = g.cpu.hle.find(a2); if (it == g.cpu.hle.end()) continue; HleFn orig = it->second;   // count active overrides per guest thread (save states wait until none is running)
                it->second = [orig, &g, a2](Cpu& c) -> HleRet { g_native_calls.fetch_add(1, std::memory_order_relaxed); g_ov_ring[g_ov_ringn++ % 64] = a2;
                    { static int lo = -1, hi = -1; static bool init = false; if (!init) { init = true; if (const char* ol = getenv("TAK2_OVLOG")) sscanf(ol, "%d:%d", &lo, &hi); } if (lo >= 0) { int f = g.os.frames(); if (f >= lo && f <= hi) fprintf(stderr, "[ovcall] f%d %08X\n", f, a2); } }   /* TAK2_OVLOG=FROM:TO: native calls in that frame window */
                    OsHle::Thread* t = g.os.current(); t->ov_depth++; g_ov_active.push_back(a2); struct Dec { OsHle::Thread* t; ~Dec() { t->ov_depth--; if (!g_ov_active.empty()) g_ov_active.pop_back(); } } d{t};   // g_ov_active: native overrides currently running (diagnostics: who made a typed call)
                    { static const bool spchk = getenv("TAK2_SPCHECK") != nullptr;   // TAK2_SPCHECK: a native override must return with the guest r1 (and r13/r2) it was entered with
                      if (spchk) { u32 nv0[20]; double fv0[18]; nv0[0] = c.r[1]; nv0[1] = c.r[2]; nv0[2] = c.r[13]; for (int k = 14; k < 32; k++) nv0[k - 11] = c.r[k]; for (int k = 14; k < 32; k++) fv0[k - 14] = c.f[k];
                        HleRet hr0 = orig(c);
                        u32 nv1[20]; nv1[0] = c.r[1]; nv1[1] = c.r[2]; nv1[2] = c.r[13]; for (int k = 14; k < 32; k++) nv1[k - 11] = c.r[k];
                        for (int k = 0; k < 21; k++) { bool bad = k < 21 && (k < 3 ? nv0[k] != nv1[k] : (k < 21 && nv0[k] != nv1[k])); if (k >= 3 && k - 11 + 11 > 20) break; if (bad) { static std::set<std::pair<u32, int>> seen; int reg = k == 0 ? 1 : k == 1 ? 2 : k == 2 ? 13 : k + 11; if (seen.insert({a2, reg}).second) fprintf(stderr, "[spcheck] fn_%08X returned with r%d %08X (entered %08X), frame %d\n", a2, reg, nv1[k], nv0[k], g.os.frames()); } }
                        for (int k = 14; k < 32; k++) if (memcmp(&fv0[k - 14], &c.f[k], 8) != 0) { static std::set<std::pair<u32, int>> seenf; if (seenf.insert({a2, k}).second) fprintf(stderr, "[spcheck] fn_%08X returned with f%d changed, frame %d\n", a2, k, g.os.frames()); }
                        return hr0; } }
                    if (!voidret_on) return orig(c);
                    extern int g_gm_cur_want; const bool native_wants = c.lr == 0x80000004u && g_gm_cur_want;   // called from host code that uses the result
                    u32 ra = c.lr; HleRet hr = orig(c);   // TAK2_VOIDRET: a void native override returning to a site that reads r3/f1 (the original returned a value there)
                    if (voidset.count(a2) && native_wants) { static std::set<u32> seenn; if (seenn.insert(a2).second) fprintf(stderr, "[voidret] fn_%08X declared void; its result is read by native code (a typed host call from native fn_%08X)\n", a2, g_ov_active.size() >= 2 ? g_ov_active[g_ov_active.size() - 2] : 0u); }
                    if (voidset.count(a2)) {   // follow pass-through sites up the stack back-chain (the caller's frame: back chain at 0(r1), its saved LR at 4(back chain))
                        u32 site = ra, sp = c.r[1]; int pass = 3, lvl = 0;
                        for (; lvl < 4; lvl++) { auto it2 = retreads.find(site); if (it2 == retreads.end()) break; int m = it2->second;
                            int rd = ((pass & 1) && (m & 1) ? 1 : 0) | ((pass & 2) && (m & 2) ? 2 : 0);
                            if (rd) { static std::set<std::pair<u32, u32>> seen; if (seen.insert({a2, site}).second) fprintf(stderr, "[voidret] fn_%08X declared void; its result is read at %08X (%s, %d level%s up from %08X)\n", a2, site, rd == 1 ? "r3" : rd == 2 ? "f1" : "r3 and f1", lvl, lvl == 1 ? "" : "s", ra); break; }
                            pass = ((pass & 1) && (m & 4) ? 1 : 0) | ((pass & 2) && (m & 8) ? 2 : 0); if (!pass || !g.mem.is_ram(sp)) break;
                            u32 bc = g.mem.rd32(sp); if (!g.mem.is_ram(bc + 4)) break; site = g.mem.rd32(bc + 4); sp = bc; } }
                    return hr; }; }
        }
        if (verify_ov && getenv("TAK2_OVERRIDES_ONLY")) { const char* o3 = getenv("TAK2_OVERRIDES_ONLY"); int kept = 0;   // verify only these (failing-input capture for one function)
            for (unsigned a3 : host_override_addrs()) { char b3[16]; snprintf(b3, sizeof b3, "%08X", a3); if (!strstr(o3, b3)) g.cpu.hle.erase(a3); else kept++; }
            fprintf(stderr, "[verify] restricted to %d override(s) (TAK2_OVERRIDES_ONLY)\n", kept); }
        if (verify_ov) { ver.reset(new OverrideVerifier(g.cpu, g.mem, g.os, native_gx ? &g.gx : nullptr, getenv("TAK2_VERIFY_NEED") ? atoi(getenv("TAK2_VERIFY_NEED")) : 12)); for (auto& kv : host_override_kinds()) ver->kinds[kv.first] = kv.second; const char* only = getenv("TAK2_VERIFY_ONLY"); for (unsigned a : host_override_addrs()) { if (only) { char b[16]; snprintf(b, sizeof b, "%08X", a); if (!strstr(only, b)) { g.cpu.hle.erase(a); continue; } } ver->wrap(a); } }
    }
#else
    if (overrides) fprintf(stderr, "this build has no host overrides; running interpreted\n");
#endif

    // The movies: the game queues them with FmvQueue__AddMovie(queue, name, skippable) and plays them with FmvQueue__PlayNext(queue, done), in the idle title screen with
    // its twin FmvQueue__PlayNextIdle. Both are replaced: without movies (--no-fmv, no ffmpeg) by "done, nothing to play", else the window thread plays them (ffmpeg decodes).
    struct Movie { std::string name; bool any_button; }; std::vector<Movie> movie_queue;
    std::string movie_req; bool movie_any_button = false, movie_pending = false, movies_over = false;   // guarded by g_movie_m; movies_over: the window loop has ended and plays no more movies
    constexpr u32 kAddMovie = 0x8023857Cu, kPlayNext = 0x802386CCu, kPlayNextIdle = 0x802387BCu;
    const bool movies = fmv && !headless;
    if (!movies) for (u32 play : {kPlayNext, kPlayNextIdle}) g.cpu.set_hle(play, [&g](Cpu& e) -> HleRet { g.mem.wr32(e.r[4], 1); return HleRet{true, 0}; });
    else {
        g.cpu.set_hle(kAddMovie, [&](Cpu& e) -> HleRet { movie_queue.push_back({g.mem.cstr(e.r[4]), e.r[5] != 0}); if (getenv("TAK2_MOVIEDBG")) fprintf(stderr, "[movie] queued %s\n", movie_queue.back().name.c_str()); return HleRet{true, 0}; });
        for (u32 play : {kPlayNext, kPlayNextIdle}) g.cpu.set_hle(play, [&](Cpu& e) -> HleRet {
            for (auto& [nm, any_button] : movie_queue) {
                std::string full = nm;
                if (nm.find('.') == std::string::npos && !nm.empty()) full = std::string("data_gcn/fmv/") + (char)tolower(nm[0]) + "/" + nm + ".bik";   // the game's own naming (see the DVD log: data_gcn/fmv/t/thq.bik)
                int ent = g.disc.entry(full);
                if (ent < 0) { fprintf(stderr, "movie %s: not on the disc\n", nm.c_str()); continue; }
                static const std::string dir = "/tmp/tak2_fmv-" + std::to_string(getpid()) + "/"; platform::make_dirs(dir);   // its own folder: two running games do not share it
                std::string out = dir + full.substr(full.find_last_of("/\\") + 1);
                { FILE* f = fopen(out.c_str(), "wb"); if (!f) { fprintf(stderr, "[movie] cannot write %s; the movie is skipped\n", out.c_str()); continue; }
                  auto data = g.disc.read(ent, 0, g.disc.ents()[ent].b); fwrite(data.data(), 1, data.size(), f); fclose(f); }
                std::unique_lock<std::mutex> lk(g_movie_m);
                shell::audio_hold(true);   // before this thread blocks: otherwise the ring drains while the renderer thread is still getting to the movie (a counted underrun)
                movie_req = out; movie_any_button = any_button; movie_pending = true; g_movie_cv.notify_all();
                g_movie_cv.wait(lk, [&] { return !movie_pending || movies_over; }); g.os.audio_resync();
                { std::error_code ec; std::filesystem::remove(out, ec); std::filesystem::remove(dir, ec); }
                lk.unlock(); g.gx.resync(); lk.lock();   // the player drew through the renderer directly: re-establish the game's GX state
            }
            movie_queue.clear();
            g.mem.wr32(e.r[4], 1); return HleRet{true, 0};
        });
    }
    std::map<u32, int> gxcalls; std::mutex gxm;
    if (gx_log) { auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (t >= 0x8031D000u && t < 0x803279A8u && !(c >= 0x8031D000u && c < 0x803279A8u)) gxcalls[t]++; if (prev) prev(t, c, k); }; }
    // last 48 calls, printed after a halt (--trace-tail): the quickest way to see what the game was doing
    struct Rec { u32 t, c; int k; u64 step; }; std::vector<Rec> ring(48); size_t ringn = 0;
    if (tail) { auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { ring[ringn++ % ring.size()] = {t, c, k, g.cpu.steps}; if (prev) prev(t, c, k); }; }
    // TAK2_WATCH=ADDR[-ADDR2]: print every guest write to the range with the writer's pc/lr (finds memory corruption)
    if (const char* w = getenv("TAK2_WATCH")) {
        u32 lo = strtoul(w, 0, 16), hi = lo + 4; if (const char* d = strchr(w, '-')) hi = strtoul(d + 1, 0, 16);
        static int trace_left = 0; static const int trace_n = getenv("TAK2_WATCH_TRACE") ? atoi(getenv("TAK2_WATCH_TRACE")) : 0; static int trace_rounds = 0;
        g.mem.write_hook = [&, lo, hi](u32 a, int n, u32 v) { if (a < hi && a + n > lo) { fprintf(stderr, "[watch] write %08X size %d val %08X pc %08X lr %08X step %llu\n", a, n, v, g.cpu.pc, g.cpu.lr, (unsigned long long)g.cpu.steps); static const char* tv = getenv("TAK2_WATCH_TRACE_VAL"); static const int tfrom = getenv("TAK2_WATCH_TRACE_FROM") ? atoi(getenv("TAK2_WATCH_TRACE_FROM")) : 0; if (trace_n && trace_rounds < 2 && g.os.frames() >= tfrom && (!tv || v == (u32)strtoul(tv, 0, 0))) { trace_left = trace_n; trace_rounds++; } } };
        if (trace_n) { auto prevh = g.cpu.call_hook; g.cpu.call_hook = [&, prevh](u32 t, u32 c, int k) { if (trace_left > 0) { trace_left--; fprintf(stderr, "[wtrace] call %08X from %08X kind %d r1 %08X\n", t, c, k, g.cpu.r[1]); } if (prevh) prevh(t, c, k); }; }   // TAK2_WATCH_TRACE=N: the next N calls after a watched write (first 2 hits)
    }
    // TAK2_CALLSET=F0-F1: unique call targets (with counts) between retraces F0 and F1, printed at F1 (what runs during an attack, a menu press...)
    int cs_f0 = -1, cs_f1 = -1, cs_now = 0; std::map<u32, u64> csset;
    if (const char* cs = getenv("TAK2_CALLSET")) { sscanf(cs, "%d-%d", &cs_f0, &cs_f1); auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (cs_now >= cs_f0 && cs_now < cs_f1) csset[t]++; if (prev) prev(t, c, k); }; }
    // TAK2_HPWATCH=1: report every 32-bit write that changes an exact 100.0f (an actor's full health at +0x7c) to another float: finds the damage code (pc/lr of the writer)
    if (getenv("TAK2_HPWATCH")) { auto prevw = g.mem.write_hook; g.mem.write_hook = [&, prevw](u32 a, int n, u32 v) { if (n == 4 && a >= 0x80400000u && a < 0x81800000u && v != 0x42C80000u && g.mem.rd32(a) == 0x42C80000u) { float fv; memcpy(&fv, &v, 4); u32 vt0 = g.mem.rd32(a - 0x7c + 0x30); if (fv >= 0.f && fv < 99.99f && vt0 >= 0x80340000u && vt0 < 0x80400000u) fprintf(stderr, "[hp] f%d write %08X val %g pc %08X lr %08X\n", g.os.frames(), a, fv, g.cpu.pc, g.cpu.lr); } if (prevw) prevw(a, n, v); }; }
    std::map<u32, u64> axcalls;
    if (getenv("TAK2_AXCALLS")) { auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (t >= 0x8030FDD4u && t < 0x80315BD4u) axcalls[t]++; if (prev) prev(t, c, k); }; }
    // TAK2_NATIVELOG=1: log every call into the game's script-native functions (docs/port/natives.tsv, from tools/port/natives.py) with the frame; =2 also prints r3-r5
    std::map<u32, std::string> native_names; std::map<std::string, int> native_counts;
    if (const char* nl = getenv("TAK2_NATIVELOG")) { int lvl = atoi(nl);
        if (FILE* nf = fopen("docs/port/natives.tsv", "r")) { char ln[256]; while (fgets(ln, sizeof ln, nf)) { unsigned a2; char nm[200]; if (sscanf(ln, "%x\t%199s", &a2, nm) == 2) native_names[a2] = nm; } fclose(nf); }
        auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev, lvl](u32 t, u32 c, int k) { auto it = native_names.find(t); if (it != native_names.end()) { native_counts[it->second]++;
                if (lvl >= 2 || native_counts[it->second] == 1) {
                    std::string stk;   // lvl>=3: the script VM stack of the calling thread (top 4 entries; type 4 = string); natives pop their arguments from it
                    if (lvl >= 3) { u32 ctx = g.cpu.r[3], ti = g.cpu.r[4]; if (g.mem.is_ram(ctx + 0xf0 + ti * 4)) { u32 th = g.mem.rd32(ctx + 0xf0 + ti * 4); if (g.mem.is_ram(th + 0x38)) { int sp = (s8)g.mem.rd8(th + 8); u32 vals = g.mem.rd32(th + 0x30), tys = g.mem.rd32(th + 0x34);
                        for (int k = 0; k < 4 && sp - k >= 0 && g.mem.is_ram(vals + 4 * (sp - k)); k++) { u32 v = g.mem.rd32(vals + 4 * (sp - k)), ty = g.mem.rd8(tys + sp - k); char b2[96]; if ((ty == 4 || ty == 5 || ty == 3) && g.mem.is_ram(v) && g.mem.rd8(v) >= 0x20 && g.mem.rd8(v) < 0x7f) snprintf(b2, sizeof b2, " \"%s\"", g.mem.cstr(v, 40).c_str()); else { float fv; memcpy(&fv, &v, 4); snprintf(b2, sizeof b2, " t%u:%d/%g", ty, (int)v, fv); } stk += b2; } } } }
                    fprintf(stderr, "[native] f%d %s(%08X, %08X, %08X)%s\n", g.os.frames(), it->second.c_str(), g.cpu.r[3], g.cpu.r[4], g.cpu.r[5], stk.c_str()); } } if (lvl >= 3 && t == 0x802AB564u) { auto n2 = native_names.find(c & ~0xffu); (void)n2; fprintf(stderr, "[ret] f%d from %08X value %d\n", g.os.frames(), c, (int)g.cpu.r[5]); } if (prev) prev(t, c, k); }; }
    // TAK2_OBJTRACE=ADDR:FRAME: during that frame, log every call whose r3 is ADDR (or within 0x600 of it): which functions touch this object (update / render)
    unsigned ot_addr = 0; int ot_frame = -1; if (const char* ot = getenv("TAK2_OBJTRACE")) sscanf(ot, "%x:%d", &ot_addr, &ot_frame);
    if (ot_frame >= 0) { auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (g.os.frames() == ot_frame && (g.cpu.r[3] - ot_addr < 0x600u || g.cpu.r[4] - ot_addr < 0x600u || g.cpu.r[5] - ot_addr < 0x600u)) fprintf(stderr, "[obj] f%d call %08X from %08X r3=%08X r4=%08X r5=%08X\n", ot_frame, t, c, g.cpu.r[3], g.cpu.r[4], g.cpu.r[5]); if (prev) prev(t, c, k); }; }
#ifdef TAK2_AOT
    if (!no_aot) { extern void install_aot(Cpu&); extern int aot_count(); install_aot(g.cpu); fprintf(stderr, "ahead-of-time translated functions: %d\n", aot_count()); }
#endif
    if (!no_card && !headless && (visible || force_card)) { extern void install_card_hle(Cpu&, GuestMem&, const std::string&); install_card_hle(g.cpu, g.mem, card_dir); }   // --no-card: the game sees an empty slot
    std::unique_ptr<ScreenWatch> screen; if (screen_log || !settings.active()) screen.reset(new ScreenWatch(g.cpu, screen_log, [&] { return g.os.frames(); }));   // a hook on every call of the game: not for the player's runs
    std::mutex m; std::condition_variable cv; std::vector<unsigned char> cmds; bool have_cmds = false, cmds_keep = false; long cmds_look = -1; float cmds_proj[6] = {}; std::vector<interp::MtxRec> cmds_recs; std::vector<interp::ArrRec> cmds_arrs; std::vector<interp::DrawRec> cmds_draws;
    interp::View cmds_view;   // 60 fps: the game's view matrix when the frame was finished (0x803D5FB8, see below)
    int requested = 0, presented = 0; bool quit = false, emu_done = false; double fps_c = 0, fps_w = 0, fps_max = 0, fps_hz = 0;
    auto t0 = std::chrono::steady_clock::now();
    static const bool gate = getenv("TAK2_GATELOG") != nullptr;
    if (!headless) g.os.on_black = [](bool b) { shell::set_blackout(b); };
    if (gate && !getenv("TAK2_NATIVELOG")) { static std::map<u32, std::string> gnames; static std::set<std::string> gseen;
        if (FILE* nf = fopen("docs/port/natives.tsv", "r")) { char ln[256]; while (fgets(ln, sizeof ln, nf)) { unsigned a2; char nm[200]; if (sscanf(ln, "%x\t%199s", &a2, nm) == 2) gnames[a2] = nm; } fclose(nf); }
        auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c, int k) { if (prev) prev(t, c, k); auto it = gnames.find(t); if (it == gnames.end()) return;
            const std::string& nm = it->second; bool always = nm == "Game__ShowCustomHint" || nm == "Avatar__SetSpawnPointPos" || nm == "Game__SwitchToLevel" || nm.rfind("SaveGame__", 0) == 0; if (always || (gseen.insert(nm).second && (nm.rfind("Dummy__", 0) == 0 || nm.rfind("Blobbie", 0) == 0)))
                fprintf(stderr, "[gate] native f%d %s\n", g.os.frames(), nm.c_str()); }; }   // release gate: state/event lines on stderr, parsed by tools/port/release_gate.py
    static bool calllog_on = false; static FILE* calllog_f = nullptr; static long calllog_n = 0;
    // TAK2_CALLLOG=FILE:N: log the first N guest calls (target caller step) after a state was saved / loaded (debugging save-state fidelity)
    if (const char* cl = getenv("TAK2_CALLLOG")) { std::string v = cl; size_t c = v.rfind(':'); calllog_f = fopen(v.substr(0, c).c_str(), "w"); calllog_n = atol(v.c_str() + c + 1);
        auto prev = g.cpu.call_hook; g.cpu.call_hook = [&, prev](u32 t, u32 c2, int k) { if (calllog_on && calllog_n > 0) { fprintf(calllog_f, "%08X %08X %d\n", t, c2, k); calllog_n--; } if (prev) prev(t, c2, k); }; }
    // ---- save states (docs/port/record_howto.md): file = "T2STATE3" + OS/CPU/ARAM block + GX register block + MEM1 (zero pages elided) ----
    // player slots: F5 save / F8 load / F6-F7 slot (8), files in the per-user states folder (TAK2_STATE_DIR overrides); --state-at scripts the same
    std::string state_dir; { const char* sd = getenv("TAK2_STATE_DIR"); const char* home = getenv("HOME"); if (sd && *sd) state_dir = sd; else if (home && *home) {
#ifdef __APPLE__
            state_dir = std::string(home) + (std::string("/Library/Application Support/Tak2/states") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));   // same for save states
#elif defined(__linux__)
            state_dir = platform::xdg_dir("XDG_DATA_HOME", ".local/share") + (std::string("/states") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));
#else
            state_dir = std::string(home) + (std::string("/.local/share/tak2/states") + TAK2_FOLDER_TAG + (overrides ? "-experimental" : ""));
#endif
        } else state_dir = "tak2_states"; std::error_code ec; std::filesystem::create_directories(state_dir, ec); }
    if (!headless) shell::set_menu_state_dir(state_dir);
    auto slot_path = [&](int slot) { return state_dir + "/slot" + std::to_string(slot) + ".t2s"; };
    std::string snap_path = save_state_path, reload_path; int snap_slot = 0, reload_slot = 0;
    std::chrono::steady_clock::time_point load_t0; bool load_timing = false; std::atomic<bool> first_frame_pending{false}, present_after_load{false};
    // state-load presentation (2026-10-06): before the restore the last frame is shown again with "Loading slot N..." (repaint_req); after it the first
    // kLoadHide frames render hidden (Aurora skips the window) so the game's frame-feedback effects converge; the first VISIBLE frame is the correct picture
    std::atomic<int> repaint_req{0}, hide_frames{0}; constexpr int kLoadHide = 15;   // [loadtime]: where a state load spends its time
    g.os.snapshot_cb = [&] {
        fprintf(stderr, "[state] AX frames mixed before this save: %llu\n", (unsigned long long)g.os.axdsp_frames());   // aligns a --wav of this run with one of a run loading the state
        BinW w; w.bytes("T2STATE3", 8); g.os.dump(w); g.gx.dump(w); w.bytes(g.mem.locked_cache(), 0x4000);
        std::vector<unsigned char> ram(0x3800000); g.mem.read_bytes(0x7E000000u, ram.data(), ram.size());
        for (size_t o = 0; o < ram.size(); o += 4096) { bool z = true; for (size_t k = 0; k < 4096 && z; k += 8) { uint64_t q; memcpy(&q, &ram[o + k], 8); z = q == 0; } w.u8(z ? 0 : 1); if (!z) w.bytes(&ram[o], 4096); }
        fprintf(stderr, "[hash] f%d ram=%016llx aram=%016llx (saved)\n", g.os.frames(), (unsigned long long)hash_bytes(ram.data(), ram.size()), (unsigned long long)hash_bytes(g.os.aram().data(), g.os.aram().size()));
        FILE* sf = fopen(snap_path.c_str(), "wb"); if (sf) { fwrite(w.b.data(), 1, w.b.size(), sf); fclose(sf); fprintf(stderr, "[state] saved %s at frame %d (%zu bytes)\n", snap_path.c_str(), g.os.frames(), w.b.size()); if (snap_slot && !headless) shell::set_hud_timed("State saved: slot " + std::to_string(snap_slot), 2.0); }
        else { fprintf(stderr, "[state] cannot write %s\n", snap_path.c_str()); if (snap_slot && !headless) shell::set_hud_timed("Cannot write slot " + std::to_string(snap_slot), 2.0); }
        calllog_on = true;
    };
    auto load_state_from = [&](const std::string& path) -> bool {
        std::vector<unsigned char> fb; if (FILE* lf = fopen(path.c_str(), "rb")) { fseek(lf, 0, SEEK_END); long n = ftell(lf); fseek(lf, 0, SEEK_SET); fb.resize(n); if (fread(fb.data(), 1, n, lf) != (size_t)n) fb.clear(); fclose(lf); }
        if (load_timing) fprintf(stderr, "[loadtime] file read (%zu bytes) +%.0f ms\n", fb.size(), std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - load_t0).count());
        BinR r(fb.data(), fb.size()); char mg[8] = {0}; if (fb.size() >= 8) r.bytes(mg, 8);
        if (fb.empty() || memcmp(mg, "T2STATE3", 8) != 0 || !g.os.load(r) || !g.gx.load(r)) { fprintf(stderr, "cannot load state %s\n", path.c_str()); return false; }
        r.bytes(g.mem.locked_cache(), 0x4000);
        std::vector<unsigned char> ram(0x3800000, 0); for (size_t o = 0; o < ram.size(); o += 4096) if (r.u8()) r.bytes(&ram[o], 4096);
        if (!r.ok) { fprintf(stderr, "state file truncated\n"); return false; }
        g.mem.write_bytes(0x7E000000u, ram.data(), ram.size());
        { std::vector<unsigned char> hb(0x3800000); g.mem.read_bytes(0x7E000000u, hb.data(), hb.size()); fprintf(stderr, "[hash] f%d ram=%016llx aram=%016llx (just loaded)\n", g.os.frames(), (unsigned long long)hash_bytes(hb.data(), hb.size()), (unsigned long long)hash_bytes(g.os.aram().data(), g.os.aram().size())); }
        fprintf(stderr, "[state] loaded %s: frame %d\n", path.c_str(), g.os.frames()); calllog_on = true; return true;
    };
    if (!load_state_path.empty() && !load_state_from(load_state_path)) return 1;
    // a launch straight into a state (the app's Level Select / Continue) holds the speakers like an in-game load: the first frames of a level take long
    // (texture uploads, pipelines), and starting the music on a 100 ms buffer then ran it dry (crackle, 2026-10-12). Released after kLoadHide presented frames
    // with the post-load prefill and a fade-in (shell audio ring). TAK2_AUDIO_OLDSTART=1: the old start.
    int start_hold = (!load_state_path.empty() && !headless && !getenv("TAK2_AUDIO_OLDSTART")) ? 15 : 0; if (start_hold) shell::audio_hold(true);
    g.os.on_retrace = [&](int frame) {
        if (first_frame_pending.exchange(false)) fprintf(stderr, "[loadtime] first retrace after the load f%d +%.0f ms\n", frame, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - load_t0).count());
        {   // save states: F5/F8 (main thread) or --state-at (scripted); a save is a snapshot at the end of this retrace, a load ends the run and the emulation thread restarts from the file
            int slot = 0, req = headless ? 0 : shell::take_state_request(&slot);
            for (auto& sa : state_at) if (sa.frame >= 0 && g_sched && g_sched(sa.frame) == frame) { req = sa.save ? 1 : 2; slot = sa.slot; sa.frame = -1; }
            if (replaying && tape_play.v2) { int es = 0; int e = tape_play.event_at(frame, &es); if (e) { req = e; slot = es; fprintf(stderr, "[replay] tape event %s slot %d at f%d\n", e == 1 ? "save" : "load", es, frame); } else if (req) req = 0; }   // a replay performs exactly the recorded saves/loads
            if (req && !rec_path.empty()) tape_rec.event2(frame, req, slot);   // each scripted entry fires once (a load rewinds the frame counter)
            if (req == 1) { snap_path = slot_path(slot); snap_slot = slot; g.os.request_snapshot(); }
            else if (req == 2) { std::string pth = slot_path(slot); struct stat sb; if (stat(pth.c_str(), &sb) == 0) { reload_path = pth; reload_slot = slot; load_t0 = std::chrono::steady_clock::now(); fprintf(stderr, "[loadtime] request at f%d\n", frame); if (!headless) shell::set_hud_timed("Loading slot " + std::to_string(slot) + "...", 30.0); return false; } else { fprintf(stderr, "[state] slot %d is empty\n", slot); if (!headless) shell::set_hud_timed("Slot " + std::to_string(slot) + " is empty", 2.0); } }
        }
        if (!movies) if (const u32 game = g.mem.rd32(0x80404EDCu); g.mem.is_ram(game)) g.mem.wr32(game + 0xE4, 0);   // gGame->idleTime: after 30 s without input the title stops its music for a demo movie; without movies it just goes on
        if (gate) {   // emulation-thread CPU time per retrace (immune to other processes on the machine): the frame-time budget the gate checks
            { static thread_local struct timespec last = {0, 0}; struct timespec now; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &now);   // per guest host thread: each thread measures its own CPU between its own retraces; the gate reads the thread with the most frames
            if (frame > 300 && (last.tv_sec || last.tv_nsec)) { double ms = (now.tv_sec - last.tv_sec) * 1000.0 + (now.tv_nsec - last.tv_nsec) / 1e6; static thread_local int tot = 0, o33 = 0, lastf = 0; static thread_local double mx = 0; int span = frame - lastf; lastf = frame; double per_game_frame = span > 0 ? ms * 2.0 / span : ms; tot++; if (per_game_frame > 33.4) o33++; mx = std::max(mx, per_game_frame);   // 30 Hz game: budget 33.3 ms of this thread's CPU per two retraces
                if (per_game_frame > 50) fprintf(stderr, "[gate] slow f%d cpu %.1f ms\n", frame, per_game_frame); if (frame % 600 < 2) fprintf(stderr, "[gate] cpu n=%d over33=%d max=%.1f\n", tot, o33, mx); }
            last = now; }
        }
        if (getenv("TAK2_SWAPDBG") && frame >= 2585 && frame <= 2610) fprintf(stderr, "[swap] f%d flag %u cnt %u cnt2 %u\n", frame, g.mem.rd32(0x80405860u), g.mem.rd32(0x804060A0u), g.mem.rd32(0x80405864u));
        if (gate && frame % 6 == 0) {
            u32 gl4 = g.mem.rd32(0x80404F64u); u32 pl = gl4 ? g.mem.rd32(gl4 + 0x3dc) : 0; float tx = 0, ty = 0, tz = 0;
            if (pl && g.mem.is_ram(pl + 0x40)) { auto Fv = [&](u32 o) { u32 w = g.mem.rd32(pl + o); float x; memcpy(&x, &w, 4); return x; }; tx = Fv(0x34); ty = Fv(0x38); tz = Fv(0x3c); }
            u32 gl2 = g.mem.rd32(0x80404EDCu); int hc = -1, hb = -1; if (gl2 && g.mem.is_ram(gl2 + 0x516c + 0x330)) { hc = (int)g.mem.rd32(gl2 + 0x516c + 0x324); hb = (int)g.mem.rd32(gl2 + 0x516c + 0x32c); }
            int csp = 0; { u32 mg = gl2 ? g.mem.rd32(gl2 + 0x54a0) : 0; if (mg && g.mem.is_ram(mg + 0x4c)) csp = (g.mem.rd32(mg + 0x4c) >> 11) & 1; }
            unsigned aun = 0, aov = 0; double abuf = 0; if (!headless) shell::audio_stats(&aun, &aov, &abuf);
            fprintf(stderr, "[gate] f%d tak %.1f %.1f %.1f hint %d %d ax %llu cs %d un %u ov %u bl %.0f ld %llu\n", frame, tx, ty, tz, hc, hb, (unsigned long long)g.os.audio_ticks, csp, aun, aov, abuf, (unsigned long long)g.os.audio_loud);
        }
        if (hash_every > 0 && frame >= hash_from && frame % hash_every == 0) { static std::vector<unsigned char> hb(0x3800000); g.mem.read_bytes(0x7E000000u, hb.data(), hb.size());
            static const bool nostack = getenv("TAK2_HASH_NOSTACK") != nullptr;   // overrides ON vs OFF: thread stacks (dead bytes host code leaves) and the harness scratch ring are not game state
            if (nostack) {
                auto zero = [&](u32 lo, u32 hi) { if (hi <= lo) return; if (lo < 0x7E000000u) lo = 0x7E000000u; if (hi > 0x81800000u) hi = 0x81800000u; if (hi > lo) memset(hb.data() + (lo - 0x7E000000u), 0, hi - lo); };
                zero(0x80002800u, 0x80003000u);
                zero(0x804074E0u, 0x80417500u);   // the boot (main) thread's stack: _stack_end .. _stack_addr (+0x20, ldscript); its OSThread has no stack bounds
                for (auto& t : g.os.threads()) {
                    u32 hi = t->sp + 0x100, lo = t->sp - 0x10000;
                    if (t->ptr && g.mem.is_ram(t->ptr + 0x308)) { u32 sb = g.mem.rd32(t->ptr + 0x304), se = g.mem.rd32(t->ptr + 0x308); if (sb > se && sb - se < 0x100000 && g.mem.is_ram(se)) { hi = sb + 0x100; lo = se; } }
                    zero(lo, hi);
                }
            }
            if (const char* re = getenv("TAK2_RAMDUMP_EVERY")) { int ev = atoi(re); const char* dir = strchr(re, ':'); if (ev > 0 && dir && frame % ev == 0) { char pn[600]; snprintf(pn, sizeof pn, "%s/f%d.bin", dir + 1, frame); if (FILE* fp = fopen(pn, "wb")) { fwrite(hb.data(), 1, hb.size(), fp); fclose(fp); } } }   // checkpoints for ov_compare's RAM channel
            if (const char* rd = getenv("TAK2_RAMDUMP")) { int df = atoi(rd); const char* pth = strchr(rd, ':'); if (df == frame && pth) { FILE* fp = fopen(pth + 1, "wb"); if (fp) { fwrite(hb.data(), 1, hb.size(), fp); fclose(fp); } } }   // TAK2_RAMDUMP=FRAME:path: the hashed bytes (0x7E000000..), to diff ON vs OFF
            uint64_t h1 = hash_bytes(hb.data(), hb.size()), h2 = hash_bytes(g.os.aram().data(), g.os.aram().size());
            fprintf(stderr, "[hash] f%d ram=%016llx aram=%016llx steps=%llu\n", frame, (unsigned long long)h1, (unsigned long long)h2, (unsigned long long)g.cpu.steps); }
        if (const char* td = getenv("TAK2_THREADDUMP")) { if (atoi(td) == frame) {   // TAK2_THREADDUMP=FRAME: every guest thread's state, pc, lr, sp, native depth and stack back chain
            static const char* sn[] = {"SUSPENDED", "READY", "RUNNING", "BLOCKED", "DONE", "VI"};
            for (auto& t : g.os.threads()) { u32 pc = t->has_ctx ? t->pc : 0, lr = t->has_ctx ? t->ctx.lr : 0, sp = t->has_ctx ? t->ctx.r[1] : t->sp;
                fprintf(stderr, "[thread] %08X prio %d %s pc %08X lr %08X sp %08X ov_depth %d chain:", t->ptr, t->prio, sn[t->state], pc, lr, sp, t->ov_depth);
                u32 f = sp; for (int k = 0; k < 24 && g.mem.is_ram(f) && f; k++) { u32 nf = g.mem.rd32(f); if (!g.mem.is_ram(nf + 4) || nf <= f) break; fprintf(stderr, " %08X", g.mem.rd32(nf + 4)); f = nf; }
                fprintf(stderr, "\n"); } } }
        if (!rec_path.empty() && frame % 600 == 0) tape_rec.save2(rec_path);
        if (save_state_frame >= 0 && frame == save_state_frame) g.os.request_snapshot();
        cs_now = frame; if (cs_f1 >= 0 && frame == cs_f1) { for (auto& kv : csset) fprintf(stderr, "[callset] %08X %llu\n", kv.first, (unsigned long long)kv.second); csset.clear(); cs_f1 = -1; }
        { static int vs = getenv("TAK2_VSYNCS") ? atoi(getenv("TAK2_VSYNCS")) : 0; if (vs > 0 && frame > 600) g.mem.wr8(0x803D6C40u, (u8)vs); }   // experiment: retraces per game frame (the game sets 2 = 30 Hz)
        if (const char* tp = getenv("TAK2_TAKPOS")) { int ev = atoi(tp); if (ev > 0 && frame % ev == 0 && frame > 2000) { u32 gl4 = g.mem.rd32(0x80404F64u); u32 pl = gl4 ? g.mem.rd32(gl4 + 0x3dc) : 0; if (pl && g.mem.is_ram(pl + 0x40)) { auto Fv = [&](u32 o) { u32 w = g.mem.rd32(pl + o); float x; memcpy(&x, &w, 4); return x; }; fprintf(stderr, "[takpos] f%d actor %08X pos %.2f %.2f %.2f hp %.1f clock %.3f s\n", frame, pl, Fv(0x34), Fv(0x38), Fv(0x3c), Fv(0x7c), g.os.ticks() / 40.5e6); } } }
        if (const char* ca = getenv("TAK2_CTXACT")) {   // TAK2_CTXACT="FRAME:ctx,ctx,...": for script contexts print their actor (ctx+0xc8), position (+0x34) and health (+0x7c)
            unsigned fr2 = 0; int off = 0; if (sscanf(ca, "%u:%n", &fr2, &off) >= 1 && (int)fr2 == frame) { std::string sp = ca + off; size_t q = 0; while (q < sp.size()) { size_t e = sp.find(',', q); if (e == std::string::npos) e = sp.size(); u32 cx = strtoul(sp.substr(q, e - q).c_str(), 0, 16); q = e + 1;
                u32 ac = g.mem.rd32(cx + 0xc8); if (!g.mem.is_ram(ac + 0x90)) { fprintf(stderr, "[ctxact] ctx %08X actor %08X (invalid)\n", cx, ac); continue; } auto Fv = [&](u32 o) { u32 w = g.mem.rd32(ac + o); float x; memcpy(&x, &w, 4); return x; };
                fprintf(stderr, "[ctxact] f%d ctx %08X actor %08X vt %08X pos %.1f %.1f %.1f hp %.1f cat %08X\n", frame, cx, ac, g.mem.rd32(ac + 0x30), Fv(0x34), Fv(0x38), Fv(0x3c), Fv(0x7c), g.mem.rd32(ac + 0x10)); } } }
        if (const char* uh = getenv("TAK2_UNHIDE")) {   // TAK2_UNHIDE="FRAME:ACTOR[,..]": make a hidden script-controlled actor visible and collidable (Actor::Hide(actor, 0) through its vtable, collision participation on)
            std::string sp = uh; size_t q = 0; while (q < sp.size()) { size_t e = sp.find(',', q); if (e == std::string::npos) e = sp.size(); unsigned fr2 = 0, ac = 0;
                if (sscanf(sp.substr(q, e - q).c_str(), "%u:%x", &fr2, &ac) == 2 && (int)fr2 == frame) { u32 vt = g.mem.rd32(ac + 0x30); int delta = (s16)g.mem.rd16(vt + 0x60); u32 pfn = g.mem.rd32(vt + 0x64);
                    g.cpu.call_func(pfn, {ac + (u32)delta, 0}); g.mem.wr32(ac + 0x1f8, 1); g.cpu.call_func(0x8020B34Cu, {ac}); fprintf(stderr, "[unhide] frame %d actor %08X\n", frame, ac); }
                q = e + 1; } }
        if (const char* cl = getenv("TAK2_CALL")) {   // TAK2_CALL="FRAME:FUNC:a:b:c:d:e:f[:fFLOAT],...": call a guest function at that retrace; ints are hex (r3..r8), a token fX.Y is the f1 argument (e.g. 4000:8023AF58:8154F1F8:f0.01 marks an actor for death)
            std::string sp = cl; size_t q = 0; while (q < sp.size()) { size_t e = sp.find(',', q); if (e == std::string::npos) e = sp.size(); std::string item = sp.substr(q, e - q); q = e + 1;
                std::vector<std::string> tk; { size_t p = 0; while (p <= item.size()) { size_t c = item.find(':', p); if (c == std::string::npos) c = item.size(); tk.push_back(item.substr(p, c - p)); p = c + 1; } }
                if (tk.size() < 2 || atoi(tk[0].c_str()) != frame) continue;
                u32 ii[8] = {0}; int ni = 0; double ff[1] = {0.0}; unsigned fn = strtoul(tk[1].c_str(), 0, 16);
                for (size_t k = 2; k < tk.size(); k++) { if (tk[k][0] == 'f') ff[0] = atof(tk[k].c_str() + 1); else if (ni < 8) ii[ni++] = strtoul(tk[k].c_str(), 0, 16); }
                u32 r3; double rf; g.cpu.call_with(fn, ii, 8, ff, 1, &r3, &rf); fprintf(stderr, "[call] frame %d %08X(%08X, %08X, %08X, %08X, %08X) -> %08X\n", frame, fn, ii[0], ii[1], ii[2], ii[3], ii[4], r3); } }
        if (tele_frame >= 0 && frame == tele_frame) {   // debugging: Avatar__PlaceInWorld's worker (fn_80111894(object, Vec3f*, heading)) puts Tak somewhere: `--tele FRAME x y z`
            u32 gl3 = g.mem.rd32(0x80404F64u); u32 pl = gl3 ? g.mem.rd32(gl3 + 0x3dc) : 0;
            if (pl) { u32 sa = 0x80002F40u; float v3[3] = {tele_x, tele_y, tele_z}; for (int k = 0; k < 3; k++) { u32 w; memcpy(&w, &v3[k], 4); g.mem.wr32(sa + 4 * k, w); }
                u32 ii[2] = {pl, sa}; double ff[1] = {0.0}; u32 r3; double f1; g.cpu.call_with(0x80111894u, ii, 2, ff, 1, &r3, &f1); fprintf(stderr, "[tele] Tak -> %g %g %g\n", tele_x, tele_y, tele_z); } }
        if (const char* md = getenv("TAK2_MEMDUMP")) { int mf = 0; char mp[400] = {0}; if (sscanf(md, "%d:%399s", &mf, mp) == 2 && mf == frame) {   // frame:path -> raw big-endian guest RAM 0x80000000-0x81800000 (diff two runs to find stray writes)
            if (FILE* df = fopen(mp, "wb")) { std::vector<unsigned char> buf(0x1800000); g.mem.read_bytes(0x80000000u, buf.data(), buf.size()); fwrite(buf.data(), 1, buf.size(), df); fclose(df); } } }
        if (goto_frame >= 0 && frame == goto_frame) {   // debugging: switch level like the script native Game__SwitchToLevel (fn_8001B9FC): `--goto-level ST1D1 FRAME`
            u32 sa = 0x80002F00u; for (size_t i = 0; i <= goto_name.size(); i++) g.mem.wr8(sa + (u32)i, i < goto_name.size() ? (u8)goto_name[i] : 0);
            u32 gl2 = g.mem.rd32(0x80404EDCu); u32 lvl = g.cpu.call_func(0x8005383Cu, {gl2, sa});
            fprintf(stderr, "[goto] level %s -> index %d\n", goto_name.c_str(), (int)lvl);
            g.cpu.call_func(0x80071A1Cu, {g.mem.rd32(gl2 + 0x54a4), lvl});
            u32 sc = g.cpu.call_func(0x80066874u, {}); g.cpu.f[1] = 0.75; g.cpu.call_func(0x80067674u, {sc, 1});
            sc = g.cpu.call_func(0x80066874u, {}); g.cpu.call_func(0x800680E4u, {sc, lvl, 0});
        }
        if (const char* sc = getenv("TAK2_SCAN")) if (atoi(sc) == frame || (atoi(sc) < 0 && frame % -atoi(sc) == 0 && frame > 2000)) {   // heap scan for entity-like objects: unit rotation rows at +0x40/+0x4c/+0x58, position at +0x34
            auto F = [&](u32 a) { u32 w = g.mem.rd32(a); float x; memcpy(&x, &w, 4); return x; };
            auto len = [&](u32 a) { float x = F(a), y = F(a + 4), z = F(a + 8); return x * x + y * y + z * z; };
            for (u32 a = 0x80400000u; a < 0x81800000u; a += 4) { if (!g.mem.is_ram(a + 0x90)) break; u32 vt = g.mem.rd32(a + 0x30); if (vt < 0x80340000u || vt >= 0x80400000u || (vt & 3)) continue;
                float px = F(a + 0x34), py = F(a + 0x38), pz = F(a + 0x3c), hp = F(a + 0x7c); if (!(std::fabs(px) < 1e5f && std::fabs(py) < 1e5f && std::fabs(pz) < 1e5f)) continue;
                float l0 = len(a + 0x40); if (!(l0 > 0.9f && l0 < 1.1f)) continue;
                fprintf(stderr, "[scan] f%d obj %08X vt %08X pos %.1f %.1f %.1f hp %.1f cat %08X\n", frame, a, vt, px, py, pz, hp, g.mem.rd32(a + 0x10)); } }
        if (const char* fs = getenv("TAK2_FIND")) {   // TAK2_FIND=FRAME:text -> addresses of an ASCII string in guest RAM, and 4-byte-aligned words pointing at it
            int ff = 0; char tx[200] = {0}; if (sscanf(fs, "%d:%199s", &ff, tx) == 2 && ff == frame) { size_t tl = strlen(tx); std::vector<unsigned char> buf(0x1800000); g.mem.read_bytes(0x80000000u, buf.data(), buf.size());
                for (size_t i = 0; i + tl < buf.size(); i++) if (memcmp(&buf[i], tx, tl) == 0) { u32 a2 = 0x80000000u + (u32)i; fprintf(stderr, "[find] '%s' at %08X\n", tx, a2);
                    for (size_t j = 0; j + 4 <= buf.size(); j += 4) { u32 w = (u32)buf[j] << 24 | buf[j+1] << 16 | buf[j+2] << 8 | buf[j+3]; if (w == a2) fprintf(stderr, "[find]   ref from %08X\n", 0x80000000u + (u32)j); } } } }
        if (aspect_w == 640) {   // 4:3: a state saved in widescreen carries the widened camera; put the game's 4:3 back (only a value this port wrote: 16:10..21:9)
            u32 cam = g.mem.rd32(0x803D6A18u);
            if (cam >= 0x80000000u && cam < 0x81800000u && g.mem.is_ram(cam + 0x18)) { u32 w = g.mem.rd32(cam + 0x18); float x; memcpy(&x, &w, 4);
                if (x > 1.55f && x < 2.4f && (std::fabs(x - 16.f / 9.f) < 0.01f || std::fabs(x - 1.6f) < 0.01f || std::fabs(x - 7.f / 3.f) < 0.01f)) { float nx = 4.f / 3.f; u32 nw; memcpy(&nw, &nx, 4); g.mem.wr32(cam + 0x18, nw); fprintf(stderr, "[wide] f%d camera %08X aspect %.3f -> 4:3 (a widescreen save state)\n", frame, cam, x); } } }
        if (aspect_w > 640 && !wide_proj_only) {   // widescreen (--wide-projection-only: the 2026-10-05 renderer-only widening, for comparisons): the game's camera aspect (camera object: pointer at 0x803D6A18, aspect at +0x18) set to the window's, so the game builds a
            // Hor+ projection AND culls with the wider view; written only while it holds 4:3 (the field is the game's, every other value is left alone)
            u32 cam = g.mem.rd32(0x803D6A18u);
            if (cam >= 0x80000000u && cam < 0x81800000u && g.mem.is_ram(cam + 0x18)) { u32 w = g.mem.rd32(cam + 0x18); float x; memcpy(&x, &w, 4);
                if (std::fabs(x - 4.f / 3.f) < 0.01f) { float nx = (float)aspect_w / 480.f; u32 nw; memcpy(&nw, &nx, 4); g.mem.wr32(cam + 0x18, nw); static u32 logged = 0; if (logged != cam) { logged = cam; fprintf(stderr, "[wide] f%d camera %08X aspect 4:3 -> %.3f\n", frame, cam, nx); } } } }
        if (const char* pk = getenv("TAK2_POKEF")) { std::string v = pk; size_t q = 0; while (q < v.size()) { size_t e = v.find(',', q); if (e == std::string::npos) e = v.size(); unsigned ad = 0; float fv = 0; if (sscanf(v.substr(q, e - q).c_str(), "%x:%f", &ad, &fv) == 2 && frame > 3300) { u32 w; memcpy(&w, &fv, 4); g.mem.wr32(ad, w); } q = e + 1; } }   // test: TAK2_POKEF=ADDR:float,... written every retrace (aspect experiments)
        if (const char* fs = getenv("TAK2_FINDPTR")) {   // TAK2_FINDPTR=FRAME:LO:HI -> aligned words in MEM1 holding a pointer into [LO, HI)
            int ff = 0; unsigned lo = 0, hi = 0; if (sscanf(fs, "%d:%x:%x", &ff, &lo, &hi) == 3 && ff == frame) { int n = 0; for (u32 a2 = 0x80000000u; a2 < 0x81800000u && n < 80; a2 += 4) { u32 w = g.mem.rd32(a2); if (w >= lo && w < hi) { fprintf(stderr, "[findptr] %08X -> %08X (+%X)\n", a2, w, 0x805867B8u - w); n++; } } } }
        if (const char* fs = getenv("TAK2_FINDF")) {   // TAK2_FINDF=FRAME:value:tol -> aligned floats near value in MEM1 (constants, camera fields)
            int ff = 0; float fv = 0, ft = 0; if (sscanf(fs, "%d:%f:%f", &ff, &fv, &ft) == 3 && ff == frame) { int n = 0; for (u32 a2 = 0x80000000u; a2 < 0x81800000u && n < 60; a2 += 4) { u32 w = g.mem.rd32(a2); float x; memcpy(&x, &w, 4); if (std::fabs(x - fv) <= ft) { fprintf(stderr, "[findf] %08X = %.7f (%08X)\n", a2, x, w); n++; } } } }
        if (const char* fs = getenv("TAK2_FINDVEC")) {   // TAK2_FINDVEC=FRAME:x:y:z:radius -> aligned float triples near that point (hex addr, value)
            int ff = 0; float vx, vy, vz, vr; if (sscanf(fs, "%d:%f:%f:%f:%f", &ff, &vx, &vy, &vz, &vr) == 5 && ff == frame) { std::vector<unsigned char> buf(0x3800000); g.mem.read_bytes(0x7E000000u, buf.data(), buf.size());
                auto fl = [&](size_t j) { u32 w = (u32)buf[j] << 24 | buf[j+1] << 16 | buf[j+2] << 8 | buf[j+3]; float x; memcpy(&x, &w, 4); return x; };
                for (size_t j = 0; j + 12 <= buf.size(); j += 4) { float x = fl(j), y = fl(j + 4), z = fl(j + 8); if (std::fabs(x - vx) < vr && std::fabs(y - vy) < vr && std::fabs(z - vz) < vr && !(x == 0 && y == 0)) fprintf(stderr, "[vec] %08X: %.1f %.1f %.1f\n", 0x7E000000u + (u32)j, x, y, z); } } }
        if (const char* pr = getenv("TAK2_PROBE")) {   // TAK2_PROBE="FRAME:ADDR:LEN[:deref],..." hex addr/len; prints guest words at that frame (state discovery)
            std::string sp = pr; size_t q = 0; while (q < sp.size()) { size_t e = sp.find(',', q); if (e == std::string::npos) e = sp.size(); unsigned fr2 = 0, ad = 0, ln = 0; char dr[8] = {0};
                if (sscanf(sp.substr(q, e - q).c_str(), "%u:%x:%x:%7s", &fr2, &ad, &ln, dr) >= 3 && (int)fr2 == frame) { if (dr[0]) ad = g.mem.rd32(ad);
                    fprintf(stderr, "[probe] frame %d @%08X:", frame, ad); for (unsigned o = 0; o < ln; o += 4) { if (o % 32 == 0) fprintf(stderr, "\n  %04X:", o); fprintf(stderr, " %08X", g.mem.rd32(ad + o)); } fprintf(stderr, "\n"); }
                q = e + 1; } }
        if (gx_log) { std::string s = g.gx.end_frame(frame); if (frame % 30 < 2 || frame < 14) { fprintf(stderr, "%s\n", s.c_str()); fprintf(stderr, "  gx calls: %zu distinct, %d total\n", gxcalls.size(), [&] { int t = 0; for (auto& kv : gxcalls) t += kv.second; return t; }()); } gxcalls.clear(); }
        else if (native_gx) g.gx.end_frame(frame);
        if (native_gx && !headless) { std::vector<unsigned char> out; if (g.gx.take_frame(out)) { std::lock_guard<std::mutex> lk(m); cmds.swap(out); have_cmds = true; cmds_keep = g.gx.display_keep(); cmds_look = g.gx.look_offset(); memcpy(cmds_proj, g.gx.look_proj(), sizeof cmds_proj); cmds_recs.swap(g.gx.frame_mtx());
                    {   // the game's own view matrix: 4x4, column-major, at 0x803D5FB8 (found 2026-10-12 by RAM search: its rotation = the level chunks', its translation =
                        // the chunk drawn without offset; 0x803D5FF8 holds the inverse, a static pointer at 0x804172FC points here). Row-major 3x4: m[i*4+j] = word[j*4+i]
                        interp::View v; bool fin = true; for (int i2 = 0; i2 < 3; i2++) for (int j2 = 0; j2 < 4; j2++) { u32 wv = g.mem.rd32(0x803D5FB8u + 4u * (j2 * 4 + i2)); float fl; memcpy(&fl, &wv, 4); fin &= std::isfinite(fl) && std::fabs(fl) < 1e6f; v.m.m[i2 * 4 + j2] = fl; }
                        v.ok = fin && interp::rigid(v.m); cmds_view = v; } cmds_arrs.swap(g.gx.frame_arrs()); cmds_draws.swap(g.gx.frame_draws()); }
            if (const char* vf2 = getenv("TAK2_VIEWFIND2")) if (frame >= atoi(vf2) && frame < atoi(vf2) + 3 && !cmds_recs.empty()) {   // test: where the game keeps its view
                // the matrix that draws the most vertices (the level geometry: modelview = the view), then RAM is searched for its rotation and the transpose
                // (row strides 3 and 4: the view, its inverse = the camera's world matrix, either storage order) and for pointers to the hits from static data
                // grouped by ROTATION (the level is drawn in chunks: view x a translation each, so they share the view's rotation)
                std::map<std::vector<int>, long> rw; std::map<std::vector<int>, std::vector<u32>> rex;
                for (auto& r : cmds_recs) if (r.kind == 0 && r.main && r.persp) { std::vector<int> k; for (int q : {0, 1, 2, 4, 5, 6, 8, 9, 10}) k.push_back((int)std::lround(r.v[q] * 2000.f)); rw[k] += r.verts; if (!rex.count(k)) { std::vector<u32> m(12); memcpy(m.data(), r.v, 48); rex[k] = m; } }
                std::map<std::vector<u32>, long> w; for (auto& kv : rw) w[rex[kv.first]] = kv.second;
                std::vector<std::pair<long, std::vector<u32>>> top; for (auto& kv : w) top.push_back({kv.second, kv.first}); std::sort(top.begin(), top.end(), [](auto& x, auto& y) { return x.first > y.first; });
                for (size_t q = 0; q < top.size() && q < 3; q++) { float f[12]; memcpy(f, top[q].second.data(), 48); fprintf(stderr, "[viewfind2] f%d #%zu %ld vertices: %.4f %.4f %.4f %.3f / %.4f %.4f %.4f %.3f / %.4f %.4f %.4f %.3f\n", frame, q, top[q].first, f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], f[11]); }
                if (!top.empty()) { float V[12]; memcpy(V, top[0].second.data(), 48); float Rm[9] = {V[0], V[1], V[2], V[4], V[5], V[6], V[8], V[9], V[10]}, Rt[9] = {V[0], V[4], V[8], V[1], V[5], V[9], V[2], V[6], V[10]};
                    auto fa = [&](u32 a2) { u32 x = g.mem.rd32(a2); float fl; memcpy(&fl, &x, 4); return fl; }; auto nr = [](float x, float y) { return std::fabs(x - y) < 2e-3f; };
                    u32 cam = g.mem.rd32(0x803D6A18); fprintf(stderr, "[viewfind2]   camera pointer 803D6A18 -> %08X\n", cam); int hits = 0;
                    for (u32 a2 = 0x80000000u; a2 < 0x817FFFC0u && hits < 24; a2 += 4) { const float f0 = fa(a2);
                        for (int form = 0; form < 2; form++) { const float* M = form ? Rt : Rm; if (!nr(f0, M[0])) continue;
                            for (int st : {3, 4}) { bool ok = true; for (int i = 0; i < 3 && ok; i++) for (int j = 0; j < 3 && ok; j++) ok = nr(fa(a2 + 4 * (i * st + j)), M[i * 3 + j]);
                                if (!ok) continue; hits++;
                                fprintf(stderr, "[viewfind2]   %s stride %d at %08X (camera +%X): after the rows %.3f %.3f %.3f; next words %.3f %.3f %.3f %.3f\n", form ? "TRANSPOSED (camera world rotation)" : "view rotation", st, a2, cam && a2 >= cam ? a2 - cam : 0xFFFFFFFFu,
                                        st == 4 ? fa(a2 + 12) : 0.f, st == 4 ? fa(a2 + 28) : 0.f, st == 4 ? fa(a2 + 44) : 0.f, fa(a2 + 4 * 3 * st), fa(a2 + 4 * 3 * st + 4), fa(a2 + 4 * 3 * st + 8), fa(a2 + 4 * 3 * st + 12));
                                int np = 0; for (u32 pp = 0x80000000u; pp < 0x80500000u && np < 4; pp += 4) { u32 v = g.mem.rd32(pp); if (v >= 0x80000000u && v <= a2 && a2 - v < 0x600) { np++; fprintf(stderr, "[viewfind2]     pointer at %08X -> %08X + %X\n", pp, v, a2 - v); } } } } } } }
            if (const char* vf = getenv("TAK2_VIEWFIND")) if (frame >= atoi(vf) && frame < atoi(vf) + 2) {   // test: the frame's most common position matrix (the level's modelview = the view) and where it sits in guest RAM
                std::map<std::vector<u32>, int> cnt; for (auto& r : cmds_recs) if (r.kind == 0 && r.main && r.persp) { std::vector<u32> k(12); memcpy(k.data(), r.v, 48); cnt[k]++; }
                std::vector<u32> best; int bc = 0; for (auto& kv : cnt) if (kv.second > bc) { bc = kv.second; best = kv.first; }
                if (bc) { float f[12]; memcpy(f, best.data(), 48); fprintf(stderr, "[viewfind] f%d most common matrix x%d of %zu: %.4f %.4f %.4f %.3f / %.4f %.4f %.4f %.3f / %.4f %.4f %.4f %.3f\n", frame, bc, cmds_recs.size(), f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], f[11]);
                    for (u32 a2 = 0x80000000u; a2 + 48 < 0x81800000u; a2 += 4) { if (g.mem.rd32(a2) != best[0]) continue; bool eq = true; for (int q = 1; q < 12 && eq; q++) eq = g.mem.rd32(a2 + 4 * q) == best[q]; if (eq) fprintf(stderr, "[viewfind]   at %08X\n", a2); } } }   g.gx.set_look(shell::look_active()); g.gx.set_interp(shell::fps60() && !shell::picture_original()); }
        { static int s0 = -1, s1 = -1, sms = 0; static bool si = false; if (!si) { si = true; if (const char* st = getenv("TAK2_STALL")) sscanf(st, "%d:%d:%d", &s0, &s1, &sms); }
          if (sms > 0 && frame >= s0 && frame <= s1) std::this_thread::sleep_for(std::chrono::milliseconds(sms)); }   // test: TAK2_STALL=F0:F1:MS stalls the emulation MS ms per retrace (a cold pipeline cache's first frames of a level)
        static thread_local double emu_cpu0 = 0; static double emu_t0 = 0;
        if (g_pacelog) g_pace[frame & 63] = {emu_t0, now_ms(), cpu_ms() - emu_cpu0};
        if (max_frames && frame >= max_frames) return false;
        if (max_seconds > 0 && std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() > max_seconds) return false;
        if (headless) return true;
        std::unique_lock<std::mutex> lk(m);
        requested = frame; cv.notify_all();
        auto tw0 = std::chrono::steady_clock::now();
        while (!(presented >= frame || quit)) { cv.wait_for(lk, std::chrono::milliseconds(3)); if (!(presented >= frame || quit)) { lk.unlock(); g.os.audio_service(); lk.lock(); } }   // keep the AX mix on the clock while the renderer is busy (movie teardown, texture uploads)
        auto tw1 = std::chrono::steady_clock::now(); if (g_pacelog) { emu_t0 = now_ms(); emu_cpu0 = cpu_ms(); }
        {   // frame-time statistics: compute = emulation time between two retraces (guest code, native overrides, GX translation); wait = time spent waiting for the renderer / frame pacing
            static auto last_end = tw1; static double sc = 0, sw = 0, mx = 0; static int n = 0;
            double c = std::chrono::duration<double, std::milli>(tw0 - last_end).count(), w2 = std::chrono::duration<double, std::milli>(tw1 - tw0).count(); last_end = tw1;
            sc += c; sw += w2; mx = std::max(mx, c); n++;
            { static int tot = 0, o16 = 0, o50 = 0; static double gmx = 0; if (frame > 300 && c < 2000) { tot++; if (c > 16.7) o16++; if (c > 50) o50++; gmx = std::max(gmx, c); if (gate && frame % 600 == 0) fprintf(stderr, "[gate] frametime n=%d over16.7=%d over50=%d max=%.1f\n", tot, o16, o50, gmx); } }
            {   // native (decompiled) functions this frame, shown with --fps when overrides are on
                static unsigned long long last_nc = 0; unsigned long long nc = g_native_calls.load(std::memory_order_relaxed); static std::string fps_txt;
                if (show_fps && g_native_active) { char nb[120]; snprintf(nb, sizeof nb, "  |  decomp: %d functions on, %llu native calls this frame", g_native_active, nc - last_nc); shell::set_hud(fps_txt + nb); }
                last_nc = nc;
                if (n >= 60) { char b0[200]; snprintf(b0, sizeof b0, "game %.0f fps  |  retrace %.0f Hz  emu %.1f ms (max %.1f)  wait %.1f ms", g_game_fps, n * 1000.0 / (sc + sw), sc / n, mx, sw / n); fps_txt = b0; }
            }
            if (n >= 60) { fps_c = sc / n; fps_w = sw / n; fps_max = mx; fps_hz = n * 1000.0 / (sc + sw); if (show_fps || getenv("TAK2_FRAMESTATS")) { char b[200]; snprintf(b, sizeof b, "game %.0f fps  |  %.0f Hz  emu %.1f ms (max %.1f)  wait %.1f ms", g_game_fps, fps_hz, fps_c, fps_max, fps_w); if (show_fps && !g_native_active) shell::set_hud(b); if (getenv("TAK2_FRAMESTATS") && frame % 300 < 60) { fprintf(stderr, "[frametime] f%d %s\n", frame, b); if (play_audio) { static unsigned lu = 0, lo = 0; unsigned uu, oo; double mm; shell::audio_stats(&uu, &oo, &mm); fprintf(stderr, "[audio] +%u underruns +%u overruns in the last %d frames, backlog max %.0f ms\n", uu - lu, oo - lo, 60, mm); lu = uu; lo = oo; } } } sc = sw = mx = 0; n = 0; }
        }
        return !quit;
    };

    // TAK2_WATCHDOG=SECONDS: report frame/pc/steps periodically (finds guest spins that never reach a retrace)
    std::atomic<bool> wd_stop{false}; std::thread wd;
    if (const char* w = getenv("TAK2_WATCHDOG")) { double secs = atof(w); wd = std::thread([&, secs] { while (!wd_stop) { std::this_thread::sleep_for(std::chrono::milliseconds((int)(secs * 1000))); fprintf(stderr, "[watchdog] frames %d pc %08X lr %08X steps %llu\n", g.os.frames(), g.cpu.pc, g.cpu.lr, (unsigned long long)g.cpu.steps); fprintf(stderr, "  %s\n", g.os.debug_state().c_str());
            if (getenv("TAK2_WATCHDOG_REGS") && g.cpu.pc == 0x80263368u) { fprintf(stderr, "  r9 %08X r11 %08X r30 %08X flag %08X\n", g.cpu.r[9], g.cpu.r[11], g.cpu.r[30], g.mem.rd32(g.cpu.r[11] + g.cpu.r[9])); u32 o = g.cpu.r[30]; for (int k = 0; k < 0x30; k++) fprintf(stderr, "%s%08X", k % 8 ? " " : "\n  ", g.mem.rd32(o + 4 * k)); fprintf(stderr, "\n"); } } }); }
    // TAK2_PROF=1: sample the guest pc ~every 200 us and print the hottest guest functions (with --seconds/--frames end): where the interpreter spends its time
    extern volatile int g_gx_phase; extern volatile int g_exec_mode; unsigned long long prof_gx = 0, prof_mode[4] = {0, 0, 0, 0}; std::atomic<bool> prof_stop{false}; std::thread prof_thr; std::map<u32, u64> prof_hist; std::map<u32, std::string> prof_names;
    if (getenv("TAK2_PROF")) {
        if (FILE* nf = fopen("docs/port/natives.tsv", "r")) { char ln[256]; while (fgets(ln, sizeof ln, nf)) { unsigned a2; char nm[200]; if (sscanf(ln, "%x\t%199s", &a2, nm) == 2) prof_names[a2] = nm; } fclose(nf); }
        prof_thr = std::thread([&] { while (!prof_stop) { std::this_thread::sleep_for(std::chrono::microseconds(200)); u32 pc = g.cpu.pc; if (g_gx_phase) prof_gx++; prof_mode[g_exec_mode & 3]++; auto it = std::upper_bound(g.cpu.fstarts.begin(), g.cpu.fstarts.end(), pc); if (it != g.cpu.fstarts.begin()) prof_hist[*(it - 1)]++; } }); }
    // TAK2_REGLOG=ADDR[,ADDR..]: print r1/r3/r31/lr (and the object r3 points at) the first 6 times each call target is reached after a save/load
    if (const char* rl = getenv("TAK2_REGLOG")) { std::vector<u32> tg; for (const char* q = rl; *q;) { tg.push_back(strtoul(q, 0, 16)); const char* c = strchr(q, ','); if (!c) break; q = c + 1; }
        auto cnt = std::make_shared<std::map<u32, int>>(); auto prev = g.cpu.call_hook;
        g.cpu.call_hook = [&, tg, cnt, prev](u32 t, u32 c2, int k) { if (calllog_on) for (u32 x : tg) if (x == t && (*cnt)[t]++ < 6) fprintf(stderr, "[reg] target %08X from %08X r1=%08X r3=%08X r31=%08X lr=%08X *(r3+0x388c)=%08X\n", t, c2, g.cpu.r[1], g.cpu.r[3], g.cpu.r[31], g.cpu.lr, g.mem.is_ram(g.cpu.r[3] + 0x388c) ? g.mem.rd32(g.cpu.r[3] + 0x388c) : 0); if (prev) prev(t, c2, k); }; }
    std::string status; bool forget_last = false;   // forget_last (guarded by m): the picture under the menu was drawn from memory that a reset has cleared
    std::thread emu([&] {
        for (;;) {
            status = g.run(steps);
            if (quit) break;
            if (const auto why = g.os.reset_request; why != OsHle::Reset::None) {   // X + B + START, as on the console: the game starts again
                fprintf(stderr, "[reset] the game asked for a reset at f%d\n", g.os.frames());
                shell::set_motors(0); if (!headless) { shell::audio_hold(true); std::this_thread::sleep_for(std::chrono::milliseconds(20)); }   // the 5 ms fade-out
                { std::lock_guard<std::mutex> lk(m); have_cmds = false; cmds.clear(); forget_last = true; }
                { std::lock_guard<std::mutex> lk(g_movie_m); movie_queue.clear(); }
                g.reset(); reload_path.clear();
                if (!headless) { shell::audio_hold(false); shell::set_blackout(false); shell::set_hud_timed(why == OsHle::Reset::ConsoleMenu ? "The console's memory card menu does not exist here: the game was restarted" : "The game was reset (X + B + START)", 4.0); }
                continue;
            }
            if (reload_path.empty()) break;
            auto lms = [&] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - load_t0).count(); };
            fprintf(stderr, "[loadtime] emulation stopped +%.0f ms\n", lms());
            if (!headless) {   // show the last frame once more, now with the HUD, before guest RAM changes (its GX commands read guest memory)
                std::unique_lock<std::mutex> lk(m); repaint_req = 1; cv.notify_all();
                cv.wait_for(lk, std::chrono::milliseconds(300), [&] { return repaint_req.load() == 0 || quit; });
                fprintf(stderr, "[loadtime] pre-load frame repainted with the HUD +%.0f ms\n", lms());
            }
            shell::set_motors(0); if (!headless) shell::audio_hold(true);   // 5 ms fade-out, then silence; the ring is not fed during the reload
            g.os.shutdown(); fprintf(stderr, "[loadtime] guest threads shut down +%.0f ms\n", lms());
            g.os.reopen(); fprintf(stderr, "[loadtime] OS reopened +%.0f ms\n", lms());   // the guest threads are gone; the state file brings its own
            std::string pth = reload_path; reload_path.clear();
            load_timing = true;
            if (!load_state_from(pth)) { shell::set_hud_timed("Cannot load slot " + std::to_string(reload_slot), 2.0); status = "cannot load state"; break; }
            fprintf(stderr, "[loadtime] state restored +%.0f ms\n", lms());
            // the frame counter now holds the SAVED frame, usually lower than the one on screen: the presenter only shows frames above `presented`
            // and the emulation paces itself on `presented >= frame`, so without this the picture froze (and the game ran unpaced) until the counter
            // passed the pre-load frame again: the "30 s load" and the frozen main menu after a load (2026-10-06)
            { std::lock_guard<std::mutex> lk(m); requested = presented = g.os.frames(); have_cmds = false; cmds.clear(); }
            g.gx.resync(); fprintf(stderr, "[loadtime] GX resynced +%.0f ms\n", lms()); g.os.audio_resync(); fprintf(stderr, "[loadtime] audio resynced +%.0f ms\n", lms()); first_frame_pending = true; present_after_load = true; if (!headless) hide_frames = kLoadHide;   // audio is released and "State loaded" shown by the main thread at the first visible frame
        }
        std::lock_guard<std::mutex> lk(m); emu_done = true; cv.notify_all();
    });

    if (headless) emu.join();
    else {
        std::thread key_thr; std::atomic<bool> key_stop{false};
        if (!key_after.empty()) key_thr = std::thread([&] { for (auto& ka : key_after) { while (!key_stop && shell::ms_since_start() < ka.first) std::this_thread::sleep_for(std::chrono::milliseconds(5)); if (key_stop) return; shell::inject_key(ka.second); } });
        struct KeyJoin { std::thread& t; std::atomic<bool>& s; ~KeyJoin() { s = true; if (t.joinable()) t.join(); } } key_join{key_thr, key_stop};
        std::vector<unsigned char> last_cmds; bool last_keep = false; long last_look = -1; float last_proj[6] = {};   // the last presented frame (repainted with the HUD at a state load)
        int last_title = 0; size_t next_shot = 0; int shot_done_at = -1; int shot_wait = 0;
        // The game's retrace is 59.94 Hz (NTSC). Vsync alone follows the display (120 Hz on ProMotion Macs), which would double game speed.
        const auto period = std::chrono::nanoseconds(16683333);
        auto deadline = std::chrono::steady_clock::now();
        // The emulation starts on the next retrace when this one is over, or by `lead` earlier where the last seconds had retraces whose picture took longer than a retrace.
        // Only as much as needed: the controller is read at that start, so the lead delays what the player sees of it.
        auto released = deadline; std::chrono::duration<double, std::milli> lead{0}, render{0};
        double pres_over = 0;   // how far the previous retrace ENDED past its deadline (ms; <= 0 = on time): emulation + render of a retrace did not fit in 16.7 ms
        auto tl = std::chrono::steady_clock::now();
#ifdef __linux__
        // Xlib ends the process by exit() when the window is destroyed from outside or the X server goes away: the static destructors would run beside the other threads and crash
        g_in_loop = true; atexit([] { if (!g_in_loop) return; fprintf(stderr, "tak2: The game's window was destroyed from outside, so the game ended. What was saved to the memory card or a save state is kept.\n"); fflush(nullptr); _Exit(1); });
#endif
        for (;;) {
            bool alive = shell::pump();
            if (int s = new_sound.exchange(-1); s >= 0 && settings.active()) { settings.set("sound", s ? "stereo" : "mono"); settings.save_if_changed(); }
            { static bool was_paused = false; bool p = shell::paused(); if (p != was_paused) { shell::audio_pause(p); was_paused = p; }
              if (p && alive) { std::this_thread::sleep_for(std::chrono::milliseconds(50)); continue; } }
            { std::lock_guard<std::mutex> lk(m); if (forget_last) { forget_last = false; last_cmds.clear(); } }
            if (shell::menu_open() && alive) {   // pause menu: the emulation stops at its next retrace (`presented` does not advance); the last frame is shown again under the menu
                if (native_gx && !last_cmds.empty()) shell::present(0, &last_cmds, last_keep, last_look, last_proj);
                std::this_thread::sleep_for(std::chrono::milliseconds(16)); continue; }   // backgrounded: hold the frame, the emulation thread waits for it
            { std::unique_lock<std::mutex> lk(g_movie_m);
              if (movie_pending) { std::string f = movie_req; const bool any_button = movie_any_button; lk.unlock(); shell::play_movie(f, find_ffmpeg(), visible || getenv("TAK2_PLAY_AUDIO"), presented, any_button); lk.lock(); movie_pending = false; g_movie_cv.notify_all(); } }
            { static int spins = 0; static bool played = false; const char* pm = getenv("TAK2_PLAYMOVIE"); static const int at = getenv("TAK2_PLAYMOVIE_AT") ? atoi(getenv("TAK2_PLAYMOVIE_AT")) : -1; if (pm && !played && (at >= 0 ? presented >= at : ++spins > 120)) { played = true; shell::play_movie(pm, find_ffmpeg(), visible || getenv("TAK2_PLAY_AUDIO")); } }   // debug: play one .bik through the movie path (checks the display layout without the game asking for it)
            int frame = 0; bool need = false, done = false;
            {
                std::unique_lock<std::mutex> lk(m);
                if (!alive) { quit = true; cv.notify_all(); }
                else cv.wait_for(lk, std::chrono::milliseconds(4), [&] { return requested > presented || emu_done || repaint_req.load(); });
                need = alive && requested > presented; frame = requested; done = emu_done;
            }
            if (repaint_req.load()) {   // state load: the pre-load picture once more, with "Loading slot N..." (set at the key press)
                if (native_gx && !last_cmds.empty()) shell::present(0, &last_cmds, last_keep, last_look, last_proj);   // frame 0: a deliberate re-present, not counted as a double present
                std::lock_guard<std::mutex> lk(m); repaint_req = 0; cv.notify_all();
            }
            if (need) {
                const double pl0 = g_pacelog ? now_ms() : 0, plc0 = g_pacelog ? cpu_ms() : 0; double pl_prep = 0;
                std::vector<unsigned char> mine; bool got = false, mine_keep = false; long mine_look = -1; float mine_proj[6] = {}; static int last_png_frame = -1; std::vector<interp::MtxRec> mine_recs; std::vector<interp::ArrRec> mine_arrs; std::vector<interp::DrawRec> mine_draws; interp::View mine_view;
                { std::lock_guard<std::mutex> lk(m); if (have_cmds) { mine.swap(cmds); have_cmds = false; got = true; mine_keep = cmds_keep; mine_look = cmds_look; memcpy(mine_proj, cmds_proj, sizeof mine_proj); mine_recs.swap(cmds_recs); mine_arrs.swap(cmds_arrs); mine_draws.swap(cmds_draws); mine_view = cmds_view; } }
                const bool hidden = hide_frames.load() > 0;   // rendered but not shown (first frames after a state load)
                // 60 fps (interp.h): a new game frame is first shown as the in-between picture (camera halfway from the previous frame), the real frame one
                // retrace later. Screenshots and the per-frame mean samples always come from the real frames.
                static std::map<interp::Key, interp::Affine> ip_prev; static bool ip_pending = false; static std::vector<unsigned char> ip_cmds; static bool ip_keep = false; static long ip_look = -1; static float ip_proj[6] = {};
                static int ip_done = 0, ip_skipped = 0, ip_n = 0, ip_late = 0; static double ip_ms = 0; static double ip_emu = 0, ip_emu_max = 0; static int ip_emu_n = 0; static interp::SigPrev ip_prev_sig; static double ip_jd = 0, ip_ju = 0, ip_jdmax = 0, ip_jumax = 0; static int ip_jn = 0, ip_vn = 0, ip_vseen = 0; static long ip_tb = 0, ip_ts = 0, ip_th = 0; static long ip_obj = 0, ip_cam = 0, ip_arrays = 0, ip_verts = 0; static std::map<interp::AKey, interp::ArrRec> ip_prev_arrs; static std::vector<unsigned char> ip_prev_buf; static std::vector<interp::DrawRec> ip_prev_draws; static long ip_ddraws = 0, ip_dverts = 0; static std::deque<std::vector<std::shared_ptr<std::vector<uint8_t>>>> ip_bufs; static std::map<std::string, int> ip_why; static std::vector<std::string> ip_shots;
                std::vector<unsigned char> between; long between_look = mine_look;
                if (got && native_gx) {
                    { static const bool dbg = getenv("TAK2_INTERPDBG") != nullptr; if (dbg && frame % 60 < 2) fprintf(stderr, "[interpdbg] f%d keep %d hidden %d orig %d menu %d recs %zu\n", frame, (int)mine_keep, (int)hidden, (int)shell::picture_original(), (int)shell::menu_open(), mine_recs.size()); }
                    // never slow the game for the extra picture: when the presenter is really behind its retrace schedule (the previous retrace ended more than
                    // 8 ms after its deadline: emulation + both renders did not fit), this tick shows only its real frame. NOT `now > deadline + 8 ms` here: the
                    // emulation runs in lockstep (it starts a retrace only once the previous one is presented), so at the arrival of a game frame that difference
                    // is the emulation's own compute time for the tick (9-20 ms with the game's logic), not lateness: it flagged every tick and the in-between
                    // pictures never ran (2026-10-12 evening: 30 of 30 ticks 'late' at 1.00x game speed, 30 fps on screen).
                    { double em = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - deadline).count(); ip_emu += em; ip_emu_max = std::max(ip_emu_max, em); ip_emu_n++; }
                    const bool ip_behind = pres_over > 8.0 && !getenv("TAK2_INTERP_NOLATE");
                    if (ip_behind && shell::fps60()) ip_late++;
                    if (shell::fps60() && !ip_behind && !hidden && !shell::picture_original() && !shell::menu_open()) {   // (EFB keep is on in every frame of this game: not a loading-screen sign)
                        auto cur = interp::keyed(mine_recs);
                        { static const bool dbg = getenv("TAK2_INTERPDBG") != nullptr; if (dbg && frame % 60 < 2) { int n0 = 0, n1 = 0, mn = 0, ps = 0; for (auto& r : mine_recs) { (r.kind ? n1 : n0)++; mn += r.main; ps += r.persp; } fprintf(stderr, "[interpdbg] f%d recs pos %d nrm %d main %d persp %d keyed %zu bytes %zu\n", frame, n0, n1, mn, ps, cur.size(), mine.size()); } }
                        static interp::View ip_vprev; static const bool viewmode = getenv("TAK2_INTERP_VIEWMODE") != nullptr; interp::View vcur = mine_view.ok ? mine_view : interp::view_of(mine_recs); interp::View vpass = viewmode ? vcur : interp::View{}; static interp::View vpass_prev;
                        if (mine_view.ok) { ip_vn++; for (const auto& r : mine_recs) if (interp::counted(r) && r.main) { bool same = true; for (int q : {0, 1, 2, 4, 5, 6, 8, 9, 10}) same &= std::fabs(r.v[q] - mine_view.m.m[q]) < 2e-3f; if (same) { ip_vseen++; break; } } } auto ip_t0 = std::chrono::steady_clock::now();
                        if (!ip_prev.empty() && !cur.empty()) { static interp::Affine ip_lastd; static bool ip_has_lastd = false; auto e = interp::estimate(ip_prev, cur, &vpass_prev, &vpass, ip_has_lastd ? &ip_lastd : nullptr);
                            static const bool cam_ram = !(getenv("TAK2_INTERP_CAM") && std::string(getenv("TAK2_INTERP_CAM")) == "vote");   // default: the game's view (TAK2_INTERP_CAM=vote: the old vote)
                            if (cam_ram && ip_vprev.ok && mine_view.ok) {   // the camera from the game's own view matrices (no vote): D = Vprev x Vcur^-1
                                interp::Affine vi; if (interp::inverse(mine_view.m, vi)) { interp::Estimate ev; ev.full = interp::mul(ip_vprev.m, vi); ev.deg = interp::angle_deg(ev.full); ev.dist = interp::move(ev.full); ev.votes = -1;
                                    if (!interp::rigid(ev.full)) ev.why = "view not rigid"; else if (ev.deg > interp::kMaxDeg || ev.dist > interp::kMaxMove) ev.why = "camera jump (cut / teleport)"; else { ev.half = interp::halfway(ev.full); ev.ok = true; }
                                    e = ev; } } if (e.ok) { ip_lastd = e.full; ip_has_lastd = true; } else ip_has_lastd = false; if (getenv("TAK2_INTERPDBG") && getenv("TAK2_INTERPDBG")[0] == '4') { auto ev = interp::estimate(ip_prev, cur); fprintf(stderr, "[camdbg] f%d view-matrix (n %d/%d ok %d/%d): deg %.3f dist %.4f | vote ok %d votes %d/%d second %d: deg %.3f dist %.4f\n", frame, ip_vprev.count, vcur.count, (int)ip_vprev.ok, (int)vcur.ok, e.deg, e.dist, (int)ev.ok, ev.votes, ev.matched, ev.second, ev.deg, ev.dist); } if (getenv("TAK2_INTERPDBG") && (frame % 30 < 2 || getenv("TAK2_INTERPDBG")[0] == '2')) fprintf(stderr, "[interpdbg] f%d ok %d votes %d/%d second %d (deg %.3f dist %.4f) deg %.3f dist %.4f %s\n", frame, (int)e.ok, e.votes, e.matched, e.second, interp::angle_deg(e.second_d), interp::move(e.second_d), e.deg, e.dist, e.why);
                            if (!e.ok && std::string(e.why).rfind("no clear camera", 0) == 0 && !getenv("TAK2_INTERP_STRICT")) {   // ambiguous camera (busy scene): no skip; every matched
                                // matrix follows its own motion (for the static world that IS the camera), unmatched ones stay at the current tick (2026-10-12: skipped
                                // ticks mixed 30 and 60 fps pictures by the waterfall)
                                memset(e.half.m, 0, sizeof e.half.m); e.half.m[0] = e.half.m[5] = e.half.m[10] = 1.f; e.full = e.half; e.ok = true; }
                            if (e.ok && ip_vprev.ok && vcur.ok) { interp::Affine vi; if (interp::inverse(vcur.m, vi)) { interp::Affine dv = interp::mul(ip_vprev.m, vi);   // camera jitter: the used half step vs the view's
                                if (interp::rigid(dv) && interp::angle_deg(dv) < 25.f && interp::move(dv) < 12.f) { interp::Affine hv = interp::halfway(dv), hi; if (interp::inverse(hv, hi)) { interp::Affine dd = interp::mul(e.half, hi);
                                    const double jd = interp::angle_deg(dd), ju = interp::move(dd); ip_jd += jd; ip_ju += ju; ip_jdmax = std::max(ip_jdmax, jd); ip_jumax = std::max(ip_jumax, ju); ip_jn++; } } } }
                            if (e.ok) { static const bool ident = getenv("TAK2_INTERP_IDENTITY") != nullptr; interp::Affine h = e.half; if (getenv("TAK2_INTERP_FULL")) h = e.full; if (const char* yw = getenv("TAK2_INTERP_YAW")) { float r = (float)atof(yw) * 0.0174533f; memset(h.m, 0, sizeof h.m); h.m[0] = cosf(r); h.m[2] = sinf(r); h.m[5] = 1.f; h.m[8] = -sinf(r); h.m[10] = cosf(r); }   /* test: a fixed yaw */ if (ident) { memset(h.m, 0, sizeof h.m); h.m[0] = h.m[5] = h.m[10] = 1.f; } static const bool cam_only = getenv("TAK2_INTERP_CAMERA_ONLY") != nullptr; interp::BuildStats bs; std::vector<std::pair<uint32_t, long>> ip_edits; std::set<uint32_t> frozen = interp::frozen_groups(mine_arrs, ip_prev_arrs); between = interp::build(mine, mine_recs, h, &between_look, cam_only || getenv("TAK2_INTERP_FULL") || getenv("TAK2_INTERP_YAW") || ident ? nullptr : &ip_prev, &bs, getenv("TAK2_INTERP_NOFREEZE") ? nullptr : &frozen, &ip_prev_sig, getenv("TAK2_INTERP_NOTEX") == nullptr, &ip_edits);   // texture matrices blended (TAK2_INTERP_NOTEX: held) ip_done++; ip_tb += bs.tex_blend; ip_ts += bs.tex_same; ip_th += bs.tex_held; ip_obj += bs.objects; ip_cam += bs.camera; if (getenv("TAK2_INTERPDBG") && frame % 30 < 2) fprintf(stderr, "[interpdbg] f%d build: own %d, camera %d (unmatched %d, non-rigid %d, too far %d)\n", frame, bs.objects, bs.camera, bs.unmatched, bs.nonrigid, bs.toofar);
                                static const bool no_vtx = getenv("TAK2_INTERP_NO_VERTICES") != nullptr;   // step 3: skinned characters / particles from blended vertex arrays
                                if (!cam_only && !no_vtx && !ident && !getenv("TAK2_INTERP_FULL") && !getenv("TAK2_INTERP_YAW")) { std::vector<std::shared_ptr<std::vector<uint8_t>>> kb; int na = 0, nv = 0; interp::patch_arrays(between, mine, ip_edits, mine_arrs, ip_prev_arrs, kb, &na, &nv); ip_arrays += na; ip_verts += nv; int nd = 0, ndv = 0; interp::blend_direct(between, ip_prev_buf, ip_prev_draws, mine, mine_draws, ip_edits, &nd, &ndv); ip_ddraws += nd; ip_dverts += ndv; ip_bufs.push_back(std::move(kb)); while (ip_bufs.size() > 4) ip_bufs.pop_front(); } /* TAK2_INTERP_IDENTITY: test, in-between = the real frame */ } else { ip_skipped++; ip_why[e.why]++; } }
                        if (getenv("TAK2_INTERPDBG") && frame % 30 < 2) { auto ak = interp::akeyed(mine_arrs); int ch = 0, same = 0, miss = 0, szd = 0; for (auto& kv : ak) { auto it = ip_prev_arrs.find(kv.first); if (it == ip_prev_arrs.end()) { miss++; if (getenv("TAK2_INTERPDBG")[0] == '3') fprintf(stderr, "[interpdbg]   unmatched array %08X size %u stride %u fmt %u comps %u\n", kv.first.first, kv.second.size, kv.second.stride, kv.second.fmt, kv.second.comps); continue; } if (it->second.size != kv.second.size) { szd++; continue; } if (*it->second.data == *kv.second.data) same++; else ch++; }
                            fprintf(stderr, "[interpdbg] f%d arrays recorded %zu main %zu: changed %d same %d size differs %d unmatched %d\n", frame, mine_arrs.size(), ak.size(), ch, same, szd, miss); }
                        ip_ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - ip_t0).count(); ip_n++;
                        ip_prev.swap(cur); ip_vprev = vcur; vpass_prev = vpass; ip_prev_arrs = interp::akeyed(mine_arrs); ip_prev_buf = mine; ip_prev_draws = mine_draws; ip_prev_sig = interp::sig_prev(mine_recs);
                    } else { ip_prev.clear(); ip_prev_arrs.clear(); ip_prev_buf.clear(); ip_prev_draws.clear(); ip_prev_sig = interp::SigPrev{}; }
                }
                if (g_pacelog) pl_prep = now_ms() - pl0;
                std::vector<std::string> shots_now;
                if (got && !shot_pat.empty() && next_shot < shot_frames.size() && frame >= shot_frames[next_shot]) {
                    char fn[512]; snprintf(fn, sizeof fn, shot_pat.c_str(), shot_frames[next_shot]);
                    shots_now.push_back(fn); next_shot++; if (next_shot == shot_frames.size()) shot_done_at = frame; last_png_frame = frame;
                }
                { static const char* fm = getenv("TAK2_FRAMEMEAN"); if (got && fm && frame != last_png_frame && !hidden) { char fn[700]; snprintf(fn, sizeof fn, "mean:%s|%d", fm, frame); shots_now.push_back(fn); } }
                if (!between.empty()) ip_shots = shots_now; else for (auto& f : shots_now) shell::request_screenshot(f);   // per-frame mean colour + magenta fraction of the presented picture (appended to FILE), for flash detection
                if (hidden) shell::set_present_skip(true);
                std::function<void(int)> seq_second;
                { static int seq_left = -1; static std::string seq_dir; static int seq_from = 0, seq_n = 0;   // TAK2_INTERP_SEQ=DIR:FRAME: capture the next 8 presented pictures from FRAME (real and in-between alternate)
                  if (seq_left < 0) { seq_left = 0; if (const char* q = getenv("TAK2_INTERP_SEQ")) { std::string v = q; size_t c = v.rfind(':'); seq_dir = v.substr(0, c); seq_from = atoi(v.c_str() + c + 1); seq_left = getenv("TAK2_INTERP_SEQ_N") ? atoi(getenv("TAK2_INTERP_SEQ_N")) : 8; } }
                  bool will = native_gx && (got || ip_pending);
                  if (seq_left > 0 && will && frame >= seq_from) { char fn[700]; snprintf(fn, sizeof fn, "%s/seq%d_f%d_%s.png", seq_dir.c_str(), seq_n++, frame, got && !between.empty() ? "between" : "real"); shell::request_screenshot(fn); seq_left--; }
                  seq_second = [&](int fr) { if (seq_left > 0 && fr >= seq_from) { char fn[700]; snprintf(fn, sizeof fn, "%s/seq%d_f%d_real.png", seq_dir.c_str(), seq_n++, fr); shell::request_screenshot(fn); seq_left--; } }; }
                const bool paced = (visible || getenv("TAK2_PLAY_AUDIO")) && !fast;   // hidden test runs go as fast as the renderer allows
                // shown at the end of its retrace, not when it is ready: the emulation takes 3 ms for one retrace and 15 for the next, and the pictures would come as unevenly
                if (paced) shell::set_present_time(deadline + period);
                if (native_gx) {
                    static const bool ip_sync = getenv("TAK2_INTERP_SYNC") != nullptr;   // test option (no effect on A-B-A, costs emulation time): see below
                    if (got && !between.empty() && ip_sync) {
                        // both pictures of a tick are drawn while the emulation waits (it continues only when `presented` reaches this retrace): the renderer reads
                        // vertex arrays, indexed matrices and textures from LIVE guest memory, and with the real frame drawn one retrace later the next tick had
                        // already rewritten some of them (2026-10-12: the same command list presented twice gave different pictures, 0.7 % A-B-A pixels)
                        shell::picture_kind(1); alive = shell::present(frame, &between, mine_keep, between_look, mine_proj); shell::picture_kind(0);
                        std::this_thread::sleep_until(deadline + period); deadline += period;
                        for (auto& f : ip_shots) shell::request_screenshot(f); ip_shots.clear(); if (seq_second) seq_second(frame);
                        if (alive) alive = shell::present(frame + 100000000, &mine, mine_keep, mine_look, mine_proj);   // (a distinct frame id: not a double present)
                        ip_pending = false; last_cmds = mine; last_keep = mine_keep; last_look = mine_look; memcpy(last_proj, mine_proj, sizeof last_proj);
                    } else if (got && !between.empty()) {   // TAK2_INTERP_ASYNC: the in-between picture now, the real frame at the next retrace (the emulation runs meanwhile)
                        shell::picture_kind(1); alive = shell::present(frame, &between, mine_keep, between_look, mine_proj); shell::picture_kind(0);
                        ip_pending = true; ip_cmds = mine; ip_keep = mine_keep; ip_look = mine_look; memcpy(ip_proj, mine_proj, sizeof ip_proj);
                        last_cmds = mine; last_keep = mine_keep; last_look = mine_look; memcpy(last_proj, mine_proj, sizeof last_proj);
                    } else if (got) { ip_pending = false; alive = shell::present(frame, &mine, mine_keep, mine_look, mine_proj); last_cmds = mine; last_keep = mine_keep; last_look = mine_look; memcpy(last_proj, mine_proj, sizeof last_proj); }
                    else if (ip_pending) { for (auto& f : ip_shots) shell::request_screenshot(f); ip_shots.clear(); alive = shell::present(frame, &ip_cmds, ip_keep, ip_look, ip_proj); ip_pending = false; }
                    if (shell::fps60()) { static auto ti = std::chrono::steady_clock::now(); if (std::chrono::steady_clock::now() - ti >= std::chrono::seconds(1)) { ti = std::chrono::steady_clock::now();
                        std::string w; for (auto& kv : ip_why) w += " " + kv.first + " " + std::to_string(kv.second) + ";";
                        fprintf(stderr, "[interp] f%d prep %.1f ms/tick; late (no in-between, game speed kept) %d; in-between pictures %d, skipped %d%s; matrices with their own motion %ld, camera only %ld; blended vertex arrays %ld (%ld vertices), inline-vertex draws %ld (%ld vertices); texture matrices blended %ld, unchanged %ld, held as the next real frame %ld; view from RAM %d ticks, in the frame's matrices %d; camera vs the view: %d ticks, off by %.3f deg (max %.3f) %.4f units (max %.4f); emulation ms/tick %.1f (max %.1f)\n", frame, ip_n ? ip_ms / ip_n : 0.0, ip_late, ip_done, ip_skipped, w.c_str(), ip_obj, ip_cam, ip_arrays, ip_verts, ip_ddraws, ip_dverts, ip_tb, ip_ts, ip_th, ip_vn, ip_vseen, ip_jn, ip_jn ? ip_jd / ip_jn : 0.0, ip_jdmax, ip_jn ? ip_ju / ip_jn : 0.0, ip_jumax, ip_emu_n ? ip_emu / ip_emu_n : 0.0, ip_emu_max);
                        g_ip_done_s = ip_done; g_ip_late_s = ip_late; g_ip_skip_s = ip_skipped;
                        { auto ar = shell::artifacts(); fprintf(stderr, "[artifacts] f%d in-between judged %d: A-B-A mean %.4f%% max %.4f%%, out-of-range mean %.4f%% max %.4f%%, area flicker mean %.4f%% max %.4f%%; real judged %d: A-B-A mean %.4f%% max %.4f%%; gaps %d; picture seq %llu\n", frame,
                            ar.between_judged, ar.between_judged ? ar.aba_between_sum / ar.between_judged : 0.0, ar.aba_between_max, ar.between_judged ? ar.out_between_sum / ar.between_judged : 0.0, ar.out_between_max, ar.between_judged ? ar.area_between_sum / ar.between_judged : 0.0, ar.area_between_max,
                            ar.real_judged, ar.real_judged ? ar.aba_real_sum / ar.real_judged : 0.0, ar.aba_real_max, ar.gaps, ar.last_seq); }
                        ip_ddraws = ip_dverts = 0; ip_done = ip_skipped = 0; ip_obj = ip_cam = ip_arrays = ip_verts = 0; ip_ms = 0; ip_n = 0; ip_late = 0; ip_why.clear(); ip_emu = ip_emu_max = 0; ip_emu_n = 0; ip_tb = ip_ts = ip_th = 0; ip_jd = ip_ju = ip_jdmax = ip_jumax = 0; ip_jn = 0; ip_vn = ip_vseen = 0; } }
                }
                else alive = shell::present(frame, nullptr);   // no GX translation (Milestone A placeholder). This `else` belongs to `if (native_gx)`: on
                // 2026-10-06 13:40 the hidden-frames block below was inserted between them, the else attached to `if (hidden)`, and EVERY visible frame
                // was followed by a second present of the placeholder (a clear in a colour cycling navy -> purple): one-frame tints whenever that second
                // present got a swapchain image - heavy flicker windowed, worse with overrides ON (more spare time per frame)
                {   // real game frame rate: NEW game frames handed to the window per second (the retrace rate is 60 whatever the game draws; the title used
                    // to show that, which read 60 while a player saw ~4 pictures a second, 2026-10-12). Logged once a second as [present].
                    static int nnew = 0, nret = 0; static auto t0p = std::chrono::steady_clock::now(); nret++; if (got && !hidden) nnew++;
                    double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0p).count();
                    if (el >= 1.0) { static int dl = 0, sl = 0, ql = 0, pl = 0, xl = 0; static u64 tkl = 0; int dn = shell::frames_dropped(), sn = shell::frames_on_screen(), qn = shell::frames_never_shown(), pn = 0, xn = 0; shell::pictures_counted(&pn, &xn); u64 tk = g.os.ticks();
                        // DISTINCT pictures/s (the presented image read back, unchanged repeats not counted) is the number to trust (2026-10-12: a present can re-show
                        // a picture; the player measures changed pictures); game clock = guest seconds per real second (1.00x = normal game speed)
                        fprintf(stderr, "[present] f%d DISTINCT pictures %.1f/s (of %.1f read back), game clock %.2fx, new frames %.1f/s, retraces %.1f/s, dropped by the renderer %.1f/s, on screen %.1f/s, never shown %.1f/s\n", frame, (xn - xl) / el, (pn - pl) / el, tkl ? (tk - tkl) / 40.5e6 / el : 0.0, nnew / el, nret / el, (dn - dl) / el, (sn - sl) / el, (qn - ql) / el);
                        g_game_fps = (xn - xl) / el; if (tkl) g_game_speed = (tk - tkl) / 40.5e6 / el; dl = dn; sl = sn; ql = qn; pl = pn; xl = xn; tkl = tk; nnew = nret = 0; t0p = std::chrono::steady_clock::now(); }
                }
                { static const bool tdp = getenv("TAK2_TEST_DOUBLE_PRESENT") != nullptr; if (tdp && native_gx && got) shell::present(frame, nullptr); }   // self-test of the gate's flicker check: re-creates the 13:40 bug
                if (start_hold > 0 && got && --start_hold == 0) shell::audio_hold(false);   // see start_hold
                if (hidden) { shell::set_present_skip(false); if (--hide_frames == 0) { shell::audio_hold(false); shell::set_hud_timed("State loaded: slot " + std::to_string(reload_slot), 2.0); } }
                const double pl1 = g_pacelog ? now_ms() : 0, plc1 = g_pacelog ? cpu_ms() : 0;
                deadline += period;
                auto now = std::chrono::steady_clock::now();
                pres_over = std::chrono::duration<double, std::milli>(now - deadline).count();
                if (deadline < now - 4 * period) deadline = now;   // fell far behind (window drag, debugger): do not burst to catch up
                if (paced) {
                    using ms = std::chrono::duration<double, std::milli>; constexpr ms kMaxLead{16}, kSpare{1};
                    render = std::max(render * 0.997, ms(shell::render_time()));   // the render thread's share, after `now`
                    lead = std::clamp(std::max(lead * 0.997, ms(now - released) + render + kSpare - ms(period)), ms{0}, kMaxLead);
                    std::this_thread::sleep_until(deadline - std::chrono::duration_cast<std::chrono::nanoseconds>(lead)); released = std::chrono::steady_clock::now();
                    if (g_pacelog) { const PaceRow& e = g_pace[frame & 63]; fprintf(g_pacelog, "%d %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %d\n", frame, e.emu0, e.emu1, e.emu_cpu, pl0, pl1, plc1 - plc0, pl_prep, render.count(), lead.count(), std::chrono::duration<double, std::milli>(deadline.time_since_epoch()).count(), between.empty() ? (got ? 1 : 0) : 2); }
                    shell::set_present_time({});   // movies, the menu and repaints keep their own time
                }
                if (!hidden && present_after_load.exchange(false)) fprintf(stderr, "[statekey] first presented frame after the load f%d t=%.0f ms\n", frame, shell::ms_since_start());
                for (auto& ka : key_at) if (ka.first >= 0 && frame >= ka.first) { shell::inject_key(ka.second); ka.first = -1; }
                std::lock_guard<std::mutex> lk(m); presented = frame; if (!alive) quit = true; cv.notify_all();
                if (frame - last_title >= 30) {
                    double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - tl).count();
                    // player-facing title: the game's real frame rate (new pictures per second); the screen tracker's label (it stayed 'booting' after a
                    // state load, which skips the mode switches it watches) and the retrace counter stay in the log / --fps HUD
                    char b[160]; snprintf(b, sizeof b, "Tak 2  -  %.0f fps", g_game_fps); (void)dt;
                    if (g_game_speed > 0.05 && (g_game_speed < 0.95 || g_game_speed > 1.05)) snprintf(b + strlen(b), sizeof b - strlen(b), "  -  game speed %.0f%%", g_game_speed * 100);
                    if (shell::fps60() && g_ip_done_s >= 0 && g_ip_late_s + g_ip_skip_s > 1)   // 60 fps on, but ticks without an in-between picture in the last second
                        snprintf(b + strlen(b), sizeof b - strlen(b), "  -  60 fps: %d of %d in-between frames skipped (%s)", g_ip_late_s + g_ip_skip_s, g_ip_done_s + g_ip_late_s + g_ip_skip_s, g_ip_late_s >= g_ip_skip_s ? "too slow" : "camera cuts");   // slow motion shows here (pictures can change every frame while the world crawls)
                    shell::set_title(b); last_title = frame; tl = std::chrono::steady_clock::now();
                }
            }
            if (shot_exit && shot_done_at >= 0 && frame >= shot_done_at + 4) { std::this_thread::sleep_for(std::chrono::milliseconds(500)); break; }   // --shot-exit: a screenshot run ends after its last shot
            if (done || !alive) break;
        }
        // Closing takes 0.3 s. It would take for ever if the emulation hung where it does not look at quit_request, or if the display server died while the graphics driver waits for it
        // (a card write is one SDK call and long over by then)
        static std::atomic<bool> closed{false};
        std::thread([] { std::this_thread::sleep_for(std::chrono::seconds(3)); if (closed) return;
            fprintf(stderr, "tak2: The game did not close within 3 seconds and was stopped. What was saved to the memory card or a save state is kept.\n"); fflush(nullptr); _Exit(1); }).detach();
        { std::lock_guard<std::mutex> lk(m); quit = true; cv.notify_all(); }
        g.os.quit_request = true; g_in_loop = false;
        { std::lock_guard<std::mutex> lk(g_movie_m); movies_over = true; g_movie_cv.notify_all(); }   // the emulation thread may be waiting for the next movie
        emu.join();
        shell::shutdown();
        closed = true;
    }
    wd_stop = true; if (wd.joinable()) wd.join();
    for (auto& kv : axcalls) fprintf(stderr, "[axcall] %08X %llu\n", kv.first, (unsigned long long)kv.second);
#ifdef TAK2_HOST_OVERRIDES
    if (ver) ver->report("build/port/hybrid_verify.tsv");
#endif
    if (wavf) {   // RIFF header for 32 kHz stereo s16 (little-endian host)
        unsigned char h[44] = {'R','I','F','F',0,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,2,0,0x00,0x7D,0,0,0,0xF4,1,0,4,0,16,0,'d','a','t','a'};
        unsigned riff = wav_bytes + 36; memcpy(h + 4, &riff, 4); memcpy(h + 40, &wav_bytes, 4); fseek(wavf, 0, SEEK_SET); fwrite(h, 1, 44, wavf); fclose(wavf);
    }
    if (prof_thr.joinable()) { prof_stop = true; prof_thr.join(); std::vector<std::pair<u64, u32>> v; u64 tot = 0; for (auto& kv : prof_hist) { v.push_back({kv.second, kv.first}); tot += kv.second; } std::sort(v.rbegin(), v.rend());
        if (const char* po = getenv("TAK2_PROF_OUT")) if (FILE* pf = fopen(po, "w")) { for (auto& kv : prof_hist) fprintf(pf, "%08X\t%llu\n", kv.first, (unsigned long long)kv.second); fclose(pf); }
        fprintf(stderr, "[prof] %llu samples, %llu (%.1f%%) inside GX stream parsing/translation; execution mode: interpreter %.1f%%, HLE+native overrides %.1f%%, translated %.1f%%\n", (unsigned long long)tot, (unsigned long long)prof_gx, tot ? 100.0 * prof_gx / tot : 0.0, tot ? 100.0 * prof_mode[0] / tot : 0.0, tot ? 100.0 * prof_mode[1] / tot : 0.0, tot ? 100.0 * prof_mode[2] / tot : 0.0); u64 acc = 0; for (size_t i = 0; i < v.size() && i < 60; i++) { acc += v[i].first; auto nm = prof_names.find(v[i].second); fprintf(stderr, "[prof] %5.1f%% (cum %5.1f%%) fn_%08X %s\n", 100.0 * v[i].first / tot, 100.0 * acc / tot, v[i].second, nm != prof_names.end() ? nm->second.c_str() : ""); } }
    if (!rec_path.empty()) { tape_rec.save2(rec_path); fprintf(stderr, "[record] %zu frames -> %s\n", tape_rec.frames.size(), rec_path.c_str()); }
    fprintf(stderr, "audio: DSP command lists processed %llu (ticks %llu, %llu at poll points inside long frames, %llu dropped after stalls, wall clock %s)\n", (unsigned long long)g.os.axdsp_frames(), (unsigned long long)g.os.audio_ticks, (unsigned long long)g.os.audio_poll_ticks, (unsigned long long)g.os.audio_dropped_ticks, g.os.opt.audio_wall ? "on" : "off");
    fprintf(stderr, "audio: %llu AX frames played, %llu audible, peak %d, max voices %d\n", (unsigned long long)g.os.audio_ticks, (unsigned long long)g.os.audio_loud, g.os.audio_peak, g.os.audio_maxvoices);
    if (play_audio) { unsigned uu, oo; double mm; shell::audio_stats(&uu, &oo, &mm); double pr, cr, se; shell::audio_rates(&pr, &cr, &se); fprintf(stderr, "[audio] ring: %u underruns, %u overruns, max backlog %.0f ms; producer %.1f frames/s, consumer %.1f frames/s over %.1f s wall (32 kHz frames; the game should push 32000.3/s at 59.94 Hz pacing)\n", uu, oo, mm, pr, cr, se); shell::audio_close(); }
    if (screen) fprintf(stderr, "last screen: %s\n", screen->describe().c_str());
    if (!headless) fprintf(stderr, "[present] double presents %u\n", shell::double_presents());
    if (status.rfind("HALT", 0) == 0 && g_ov_ringn) print_ov_ring(stderr);
    fprintf(stderr, "result: %s steps %llu pc %08X frames %d\n", status.c_str(), (unsigned long long)g.cpu.steps, g.cpu.pc, g.os.frames());
    if (tail && status.rfind("HALT", 0) == 0) { fprintf(stderr, "last calls (oldest first):\n"); for (size_t i = 0; i < ring.size(); i++) { auto& r = ring[(ringn + i) % ring.size()]; if (r.t) fprintf(stderr, "  step %llu: %08X <- %08X (kind %d)\n", (unsigned long long)r.step, r.t, r.c, r.k); } }
    if (getenv("TAK2_HLECOUNTS")) { for (auto& kv : g.os.hle_counts) fprintf(stderr, "hle %08X %-28s %llu\n", kv.first, kv.second.first.c_str(), (unsigned long long)kv.second.second); }
    if (getenv("TAK2_DVDLOG")) { auto& d = g.os.dvdlog(); fprintf(stderr, "dvd log (%zu entries, last 60):\n", d.size()); for (size_t i = d.size() > 60 ? d.size() - 60 : 0; i < d.size(); i++) fprintf(stderr, "  %s %s %d %X\n", d[i].kind.c_str(), d[i].name.c_str(), d[i].a, d[i].b); }
    if (!g.os.console.empty()) fprintf(stderr, "guest console:\n%s", g.os.console.c_str());
    if (status.rfind("HALT", 0) == 0) {
        const char* log = getenv("TAK2_LOG_FILE"); std::string t = "The game stopped because of an error: " + status.substr(6) + ". What was saved to the memory card or a save state is kept." + (log ? std::string(" Details: ") + log : "");
        fprintf(stderr, "tak2: %s\n", t.c_str()); if (visible) shell::error_box(t); }
    const int code = status.rfind("HALT", 0) == 0 ? 1 : 0; if (g_pacelog) fclose(g_pacelog);
#ifdef __linux__
    // everything is closed and written. The renderer's last references would go with the static objects, after the Vulkan layers have put away theirs: that crashed
    // inside gamescope's layer at every exit
    if (!headless) { fflush(nullptr); _Exit(code); }
#endif
    return code;
}
