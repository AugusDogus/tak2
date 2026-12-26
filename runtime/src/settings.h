// settings.h - the settings file of the Linux app (tak2 --config FILE): `key = value` lines, `#` starts a comment. The macOS launcher keeps its own
// settings and passes game options instead. Every key stands for a game option, so the file is read by turning it into options that come before those of
// the command line. The in-game menu (Esc, Settings) changes single values; everything else in the file, comments included, stays as the player wrote it.
#pragma once
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

class Settings {
public:
    bool active() const { return !path_.empty(); }
    const std::string& path() const { return path_; }
    // reads FILE; writes the default file when there is none yet
    void open(const std::string& path) {
        path_ = path; std::ifstream f(path);
        if (f) { std::string l; while (std::getline(f, l)) lines_.push_back(l); return; }
        for (const char* l : kDefault) lines_.push_back(l);
        save();
    }
    std::string get(const std::string& key) const {
        for (const auto& l : lines_) { std::string k, v; if (split(l, k, v) && k == key) return v; }
        return "";
    }
    void set(const std::string& key, const std::string& value) {
        for (auto& l : lines_) { std::string k, v; if (!split(l, k, v) || k != key) continue;
            if (v == value) return;
            const size_t c = l.find('#'); std::string n = key + " = " + value;   // a comment behind the value stays in its column
            if (c != std::string::npos) { n.resize(std::max(n.size() + 1, c), ' '); n += l.substr(c); }
            l = n; changed_ = true; return; }
        lines_.push_back(key + " = " + value); changed_ = true;
    }
    // writes a changed file: first beside it, then in its place, so a full disk or a crash never leaves half a file
    bool save() {
        std::error_code ec; std::filesystem::create_directories(std::filesystem::path(path_).parent_path(), ec);
        const std::string tmp = path_ + ".new"; { std::ofstream f(tmp); for (const auto& l : lines_) f << l << '\n'; f.close(); if (!f) ec = std::make_error_code(std::errc::io_error); }
        if (!ec) std::filesystem::rename(tmp, path_, ec);
        if (ec) { fprintf(stderr, "[settings] cannot write %s (%s); the changed settings hold until the game ends\n", path_.c_str(), ec.message().c_str()); return false; }
        changed_ = false; return true;
    }
    bool save_if_changed() { return !changed_ || save(); }
    // the game options of the file; an unknown key or value is reported and left out
    std::vector<std::string> options() const {
        std::vector<std::string> o; std::string look;
        auto add = [&](std::initializer_list<const char*> l) { for (const char* s : l) o.push_back(s); };
        for (const auto& l : lines_) { std::string k, v; if (!split(l, k, v)) continue;
            const bool on = v == "on", off = v == "off"; bool ok = true;
            if (k == "disc") { if (!v.empty()) add({"--iso", v.c_str()}); }
            else if (k == "window") { int w = 0, h = 0; if ((ok = sscanf(v.c_str(), "%dx%d", &w, &h) == 2 && w >= 640 && h >= 480)) add({"--window-size", v.c_str()}); }
            else if (k == "fullscreen") { if (on) add({"--fullscreen"}); ok = on || off; }
            else if (k == "aspect") { int a = 0, b = 0; if ((ok = sscanf(v.c_str(), "%d:%d", &a, &b) == 2 && a > 0 && b > 0)) add({"--aspect", v.c_str()}); }
            else if (k == "resolution") { if (v == "window") continue; if ((ok = atof(v.c_str()) >= 1 && atof(v.c_str()) <= 8)) add({"--scale", v.c_str()}); }
            else if (k == "msaa") { if ((ok = v == "1" || v == "4")) add({"--msaa", v.c_str()}); }
            else if (k == "anisotropy") { if ((ok = v == "0" || v == "2" || v == "4" || v == "8" || v == "16")) add({"--aniso", v.c_str()}); }
            else if (k == "framerate") { if (v == "60") add({"--fps60"}); ok = v == "60" || v == "30"; }
            else if (k == "lighting") { if (v == "pixel") add({"--lighting", "pixel"}); ok = v == "pixel" || v == "original"; }
            else if (k == "specular") { if (on) add({"--specular"}); ok = on || off; }
            else if (k == "movies") { add({off ? "--no-fmv" : "--fmv"}); ok = on || off; }
            else if (k == "sound") { if ((ok = v == "stereo" || v == "mono")) add({"--sound", v.c_str()}); }
            else if (k == "keyboard") { if ((ok = v.size() == 1 && v[0] >= '1' && v[0] <= '4')) add({"--keyboard-player", v.c_str()}); }
            else if (k == "show_fps") { if (on) add({"--fps"}); ok = on || off; }
            else if (k == "occlusion" || k == "bloom" || k == "sharpening") { if (off) continue; if ((ok = strength(v))) look += (k == "occlusion" ? "ssao=" : k == "bloom" ? "bloom=" : "sharpen=") + v + ","; }
            else if (k == "colour") { if (off) continue; size_t c = v.find(':'); std::string m = v.substr(0, c); if ((ok = (m == "natural" || m == "vivid" || m == "warm") && c != std::string::npos && strength(v.substr(c + 1)))) look += "grade=" + v + ","; }
            else ok = false;
            if (!ok) fprintf(stderr, "[settings] %s: \"%s = %s\" is not understood and has no effect\n", path_.c_str(), k.c_str(), v.c_str());
        }
        if (!look.empty()) { look.pop_back(); o.push_back("--look"); o.push_back(look); }
        return o;
    }
private:
    static constexpr const char* kDefault[] = {
        "# Tak 2: settings. The menu in the game (Esc, Settings) writes this file too. Delete it to get the defaults back.",
        "",
        "fullscreen = off        # on, off (F11 in the game)",
        "window = 1280x960",
        "aspect = 4:3            # 4:3 (original), 16:9, 16:10, 21:9: a wider view; the game's menus and texts stay in the middle",
        "resolution = window     # window: as many pixels as the window has; 1 to 8: that many times 640x480",
        "msaa = 4                # 1, 4: smooth edges",
        "anisotropy = 16         # 0 (original), 2, 4, 8, 16: sharp textures at flat angles",
        "framerate = 60          # 30 (original), 60: a picture in between is computed for every picture of the game",
        "lighting = pixel        # original, pixel",
        "specular = off          # on, off: highlights (only with lighting = pixel)",
        "occlusion = 0.6         # off, 0.1 to 1.0: darker corners",
        "bloom = 0.4             # off, 0.1 to 1.0: glow around bright places",
        "colour = natural:0.6    # off, or natural, vivid, warm with a strength from 0.1 to 1.0",
        "sharpening = 0.3        # off, 0.1 to 1.0",
        "movies = on             # on, off (they need an ffmpeg that can decode Bink video)",
        "sound = stereo          # stereo, mono (the game's options change it too)",
        "keyboard = 1            # the player on the keyboard, together with that player's gamepad; 2: two players with one gamepad and the keyboard",
        "show_fps = off          # on, off",
    };
    std::string path_; std::vector<std::string> lines_; bool changed_ = false;
    static bool strength(const std::string& v) { double x = atof(v.c_str()); return x > 0 && x <= 1; }
    static std::string trim(const std::string& s) { size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r"); return a == std::string::npos ? "" : s.substr(a, b - a + 1); }
    static bool split(const std::string& line, std::string& k, std::string& v) {
        std::string l = trim(line); if (l.empty() || l[0] == '#') return false;
        size_t e = l.find('='); if (e == std::string::npos) return false;
        k = trim(l.substr(0, e)); v = l.substr(e + 1);
        size_t c = v.find(" #"); if (c != std::string::npos) v.resize(c);   // a path may contain '#', but not after a space
        v = trim(v); return !k.empty();
    }
};
