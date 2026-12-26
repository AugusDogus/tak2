// shell.h - the window. Deliberately free of Aurora/SDL types: the Aurora SDK headers define their own u32/BOOL/etc. that clash with the
// guest-memory typedefs, so everything that touches Aurora lives in shell_aurora.cpp behind this interface.
#pragma once
#include <chrono>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>
union SDL_Event;   // pause-menu input (shell_aurora.cpp)

namespace shell {
void preset_window(int w, int h);
void preset_lighting(bool per_pixel, bool specular);   // enhanced lighting: per-pixel GX lighting, optional specular (both off = the original per-vertex shaders)
bool lighting_per_pixel();
void toggle_lighting();
bool lighting_specular(); void toggle_specular();
void set_fps60(bool on); bool fps60();   // 60 fps by interpolation (enhanced picture only; interp.h)
// enhanced 'Look' post-process (look.cpp): SSAO, bloom, colour grading, sharpening on the 3D scene before the game's 2D (HUD, menus, text, movies)
struct LookSettings { float ssao = 0, bloom = 0, grade = 0, sharpen = 0; int grade_mode = 0; };   // strengths 0..1 (0 = off); grade_mode 0 natural, 1 vivid, 2 warm
void preset_look(const LookSettings& s); const LookSettings& look_settings(); void set_look_settings(const LookSettings& s); bool look_active();
// in-game pause menu (Esc / a tap of the controller's Back button): emulation paused while open, the presenter re-shows the last frame under it
bool menu_open(); bool menu_event(const SDL_Event& ev); void menu_toggle_from_pad(); void draw_menu(); void set_menu_state_dir(const std::string& dir);
bool menu_pad_hold(); void menu_pad_release();   // Game menu: per-pixel <-> original lighting (enhanced picture)
void preset_quality(int msaa, int aniso);   // before init: multisampling (1,2,4,8) and forced anisotropic filtering (0/1 = game's setting, 2..16)   // initial window size, before init (default 960x720)
void preset_fullscreen(bool on);   // before init: start in full screen
void error_box(const std::string& text);   // a message window for a player who has no terminal (works without init)
// called on the main thread when the player changes a setting in the pause menu or with a key: the key and value of settings.h
void on_setting(std::function<void(const std::string& key, const std::string& value)> fn);
bool init(int argc, char** argv, const char* title);   // opens the window (must be called on the main thread)
bool pump();                                          // process window events; false once the user asked to quit
unsigned double_presents();   // frames presented twice (should be 0)
bool present(int frame, const std::vector<unsigned char>* gx, bool keep_efb = false, long look_off = -1, const float* look_proj = nullptr);   // look_off: the enhanced Look post-process runs after that many command bytes (the 3D scene), before the 2D   // render one frame; `gx` = translated GX command stream of a finished game frame (null: clear colour only); false if the window is gone
void request_screenshot(const std::string& path);   // the next presented frame is saved to a PNG (GX framebuffer, before window scaling)
// the current state of the four controller ports in the game's 12-byte PADStatus layout (big-endian button word, byte 10 = 0xff: no controller); keyboard and gamepads via Aurora
void read_pads(unsigned char out[4 * 12]);
void preset_keyboard_player(int player);   // before init: the player (1 to 4) that the keyboard plays; default 1, together with the first gamepad
// Plays a Bink (or any ffmpeg-readable) movie full screen on the calling (main) thread: video through Aurora GX, audio through SDL.
// `ffmpeg` is the executable. Returns when the movie ends or START (any_button: any button of the first controller) is pressed. realtime=false (hidden test runs) decodes unpaced and silent.
bool play_movie(const std::string& file, const std::string& ffmpeg, bool realtime, int frame_id = -1, bool any_button = false);   // frame_id: retrace frame the movie plays at (its frames are logged under it in TAK2_FRAMEMEAN)
// Game audio: 32 kHz signed 16-bit stereo, pushed from the emulation thread (SDL resamples/mixes). audio_open is a no-op when no device exists.
bool audio_open();
void audio_push(const short* lr, size_t frames);
void audio_close();
void audio_hold(bool on);   // a movie owns the speakers: the game ring is discarded, not counted (set by the movie hook before the emulation thread blocks)
void audio_rates(double* producer, double* consumer, double* secs);   // wall-clock rates of the ring (32 kHz frames/s)   // stops the clocked sink thread (TAK2_AUDIO_CLOCK) before static destructors run
void audio_stats(unsigned* underruns, unsigned* overruns, double* max_ms);   // ring-buffer underrun / overrun counts and the largest backlog seen
// Virtual gamepad drawn over the picture and driven by touch events (always on for iOS/Android builds; `--touch` enables it elsewhere, mouse clicks then act as touches).
void touch_enable(bool on);
// App lifecycle (Aurora reports AURORA_PAUSED/UNPAUSED when the window is hidden / the app goes to the background): while paused the main loop stops releasing frames, so the
// emulation thread blocks, and the game audio stream is paused too.
bool paused();
void set_motors(unsigned ports);   // rumble motors on (bit 0: port 1); any thread. They rest while the game does: menu, movie, state load, hidden window
void toggle_picture();   // F9 / Cmd+G: original (640x480 internal, game texture filtering) <-> enhanced (launch settings)
bool picture_original();
void toggle_fullscreen();
int frames_dropped();
int frames_on_screen();     // drawables Metal reports as shown on the display (presented handler, presentedTime > 0)
int frames_never_shown();  // drawables presented but never shown   // frames the renderer refused (aurora_begin_frame false) since start
void pictures_counted(int* total, int* distinct);   // presented pictures read back, and of those the ones that changed (Aurora readback): the fps to trust
void picture_kind(int kind);   // 0 real game frame, 1 60 fps in-between: the pictures presented from now on (artifact measures)
struct Artifacts { unsigned long long last_seq = 0; int between_judged = 0, real_judged = 0, gaps = 0; double aba_between_sum = 0, aba_between_max = 0, out_between_sum = 0, out_between_max = 0, aba_real_sum = 0, aba_real_max = 0, area_between_sum = 0, area_between_max = 0; };
Artifacts artifacts();   // since the last call (Aurora: consecutive read-back pictures)
void request_state(int what);   // 1 save / 2 load the current save-state slot (menu items; the keys do the same)
void set_display(int efb_width, float scale);   // logical frame buffer width (640 = 4:3, 854 = 16:9, 480 high) and internal resolution scale (0 = window size)
void set_hud(const std::string& text);
void set_hud_timed(const std::string& text, double seconds);   // overlay message that disappears by itself
double ms_since_start();            // steady clock since the shell started (load timing)
void inject_key(const std::string& name);
void set_present_time(std::chrono::steady_clock::time_point t);   // when the pictures presented from now on reach the screen ({}: at once)
std::chrono::nanoseconds render_time();   // the longest time that the render thread needed for one picture since the last call
void set_present_skip(bool skip);   // render frames without showing them (state loads)
void movie_key(const std::string& movie, int ms, const std::string& key);   // press KEY MS milliseconds into the movie whose file name contains MOVIE (gate)   // push a real SDL key event (F5, F8, CMD_S, CMD_L, ...) into the queue pump() reads: the gate's key path
int take_state_request(int* slot);   // 0 none, 1 save, 2 load (F5 / F8); *slot = the current slot 1..8 (F6/F7)   // one line of overlay text in the corner (--fps); empty = off
void audio_pause(bool on);
void set_blackout(bool on);   // present black (VISetBlack)
void set_title(const std::string& t);
void shutdown();
}
