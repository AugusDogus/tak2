// Fades of the screen or of a single scene (Fade__*): a sprite in front of the picture that changes colour and alpha.
#define OWNS_80299188
#include "game/functions.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/gfx.h"

// ScreenFade::flags & kScreenFade_KindMask
enum ScreenFadeKind {
    kFadeWhole = 0,
    kFadeFromTop = 1,               // the top corners change first
    kFadeFromBottom = 2,
    kFadeFromLeft = 3,
    kFadeFromRight = 4,
    kFadeRandom = 5
};
// More bits of ScreenFade::flags
enum {
    kScreenFade_Distort = 0x10,     // with a wave through the picture
    kScreenFade_In = kScreenFade_InvertAlpha,
    kScreenFade_Covered = 0x80      // a fade out has ended, its sprite stays
};

enum { kMaxFades = 5 };

struct ScreenFadePreset {
    S32 flags;
    F32 duration;
    Color from, to;
    S32 additive;
    F32 distortSize, distortAmplitude;
};
SIZE_CHECK(ScreenFadePreset, 0x1C);

// Settings and state of the renderer; only the fades. The first fade is that of the whole screen.
struct RenderSettings {
    char unk_00[0x70];
    S32 fadeCount;
    ScreenFade fades[kMaxFades];    // 0x74
};
SIZE_CHECK(RenderSettings, 0x13C);

// The defaults of RenderSettings, with the table of the fades behind them.
struct RenderDefaults {
    RenderSettings settings;
    ScreenFadePreset fades[3];      // 0x13C
};

// Wave of the screen distortion.
struct DistortionWave {
    enum Kind { kNone = 0, kSine = 1, kCosine = 2, kNoise = 3, kTable = 4, kSmoothTable = 5 };

    S32 kind;
    F32 frequency;
    F32 amplitude;
    GP(F32) table;                  // for the last two kinds
    F32 tableMax;

    DistortionWave(int kind, float frequency, float amplitude) {
        table = 0;
        DistortionWave__Init((WaterSignal*)this, kind, frequency, amplitude);
    }
};
SIZE_CHECK(DistortionWave, 0x14);

extern "C" {
extern RenderSettings lbl_803D6BE0;
extern RenderDefaults lbl_803A8D54;
extern U32 lbl_803A8EE4[];          // colours the sprite starts with
extern Vec3f lbl_803D5B94[4];       // corners of the screen
extern S32 lbl_80406030;            // lbl_803D5B94 is set
extern Vec3f lbl_803D5BC4[4];       // corners of the last scene that was faded
extern S32 lbl_80406034;            // lbl_803D5BC4 was constructed

void Fade__StartOutColors(int flags, Color from, Color to, float seconds, int additive, int gameTime, int scene, float distortSize, float distortAmplitude);
void Fade__StartInColors(int flags, Color to, float seconds, int additive, int gameTime, int scene, float distortSize, float distortAmplitude);
Color Fade__GetColor(int scene);
void Fade__Kill(ScreenFade* fade);
ScreenFade* Fade__Find(int scene);
void Fade__Start(U32 flags, float seconds, Color from, Color to, int additive, float distortSize, float distortAmplitude, int gameTime, int scene);
Scene* SceneMgr__GetScene(U32 handle);

// Starts fade out number `preset` of the table. For all functions here scene 0 is the whole screen.
void Fade__StartOutPreset(int preset, int gameTime, int scene) {
    Fade__StartOutColors(lbl_803A8D54.fades[preset].flags, lbl_803A8D54.fades[preset].from, lbl_803A8D54.fades[preset].to,
                lbl_803A8D54.fades[preset].duration,
                lbl_803A8D54.fades[preset].additive, gameTime, scene,
                lbl_803A8D54.fades[preset].distortSize, lbl_803A8D54.fades[preset].distortAmplitude);
}

// Starts the fade in that belongs to fade out `preset`.
void Fade__StartInPreset(int preset, int gameTime, int scene) {
    Fade__StartInColors(lbl_803A8D54.fades[preset].flags, lbl_803A8D54.fades[preset].from, lbl_803A8D54.fades[preset].duration,
                lbl_803A8D54.fades[preset].additive, gameTime, scene,
                lbl_803A8D54.fades[preset].distortSize, lbl_803A8D54.fades[preset].distortAmplitude);
}

// Fades out to a colour.
void Fade__StartOut(int flags, float seconds, Color color, int additive, float distortSize, float distortAmplitude, int gameTime, int scene) {
    Fade__Start(flags, seconds, color, color, additive, distortSize, distortAmplitude, gameTime, scene);
}

// Fades in from the colour that the last fade ended with.
void Fade__StartIn(int flags, float seconds, int additive, float distortSize, float distortAmplitude, int gameTime, int scene) {
    Color color = Fade__GetColor(scene);
    Fade__Start(flags | kScreenFade_In, seconds, color, color, additive, distortSize, distortAmplitude, gameTime, scene);
}

// Fades out while the colour goes from one to another.
void Fade__StartOutColors(int flags, Color from, Color to, float seconds, int additive, int gameTime, int scene, float distortSize, float distortAmplitude) {
    Fade__Start(flags, seconds, from, to, additive, distortSize, distortAmplitude, gameTime, scene);
}

// Fades in while the colour goes from that of the last fade to another.
void Fade__StartInColors(int flags, Color to, float seconds, int additive, int gameTime, int scene, float distortSize, float distortAmplitude) {
    Color from = Fade__GetColor(scene);
    Fade__Start(flags | kScreenFade_In, seconds, from, to, additive, distortSize, distortAmplitude, gameTime, scene);
}

// Is the scene covered by a fade out that has ended?
int Fade__IsFadedOut(int scene) { return (Fade__Find(scene)->flags >> 7) & 1; }

// Is a fade running?
int Fade__IsActive(int scene) { return Fade__Find(scene)->duration != 0.0f; }

int Fade__IsFadingOut(int scene) {
    int result = 0;
    if (!(Fade__Find(scene)->flags & kScreenFade_In))
        if (Fade__IsActive(scene)) result = 1;
    return result;
}

// Colour at the end of the last fade.
Color Fade__GetColor(int scene) { return Fade__Find(scene)->to; }

// Lets the fade run in game time or in real time.
void Fade__SetUseGameTime(int gameTime, int scene) { Fade__Find(scene)->useGameTime = gameTime; }

void Fade__KillAll() {
    for (int i = 0; i < lbl_803D6BE0.fadeCount; i++) Fade__Kill(&lbl_803D6BE0.fades[i]);
}

// Ends a fade. After a fade in the sprite goes, after a fade out it stays.
void Fade__Kill(ScreenFade* fade) {
    if (fade->duration == 0.0f) return;
    U32 flags = fade->flags;
    fade->duration = 0.0f;
    if (flags & kScreenFade_Distort) ScreenRipples__Stop();
    flags = fade->flags;
    if (flags & kScreenFade_In) {
        if (fade->sprite) {
            EffectHandle__Release(fade->sprite);
            fade->sprite = 0;
            fade->colors = 0;
        }
    } else {
        fade->flags = flags | kScreenFade_Covered;
    }
}

// The fade of a scene, or that of the whole screen if the scene never had one.
ScreenFade* Fade__Find(int scene) {
    if (scene) {
        for (int i = 1; i < lbl_803D6BE0.fadeCount; i++)
            if (scene == lbl_803D6BE0.fades[i].id) return &lbl_803D6BE0.fades[i];
    }
    return &lbl_803D6BE0.fades[0];
}

// Starts a fade. Distortion needs kScreenFade_Distort: distortSize belongs to its grid, distortAmplitude to its two waves.
void Fade__Start(U32 flags, float seconds, Color from, Color to, int additive, float distortSize, float distortAmplitude, int gameTime, int scene) {
    int i = 0;
    if (scene) {
        for (i = 1; i < lbl_803D6BE0.fadeCount; i++)
            if (scene == lbl_803D6BE0.fades[i].id) break;
        if (i == lbl_803D6BE0.fadeCount) {
            if (i == kMaxFades) return;
            lbl_803D6BE0.fades[i].id = scene;
            lbl_803D6BE0.fadeCount++;
        }
    }
    ScreenFade* fade = &lbl_803D6BE0.fades[i];
    fade->flags = flags;
    if ((flags & kScreenFade_KindMask) == kFadeRandom) {
        fade->flags = flags & ~kScreenFade_KindMask;
        fade->flags |= Random__IntRange(0, 4);
    }
    if (!fade->sprite) {
        if (!lbl_80406030) {
            Vec3f* corner = lbl_803D5B94;
            corner->Set(0.0f, 0.0f, 0.0f);
            corner++;
            corner->Set(1.0f, 0.0f, 0.0f);
            corner++;
            corner->Set(1.0f, 1.0f, 0.0f);
            corner++;
            corner->Set(0.0f, 1.0f, 0.0f);
            lbl_80406030 = 1;
        }
        Vec3f* corners;
        if (!scene) {
            corners = lbl_803D5B94;
        } else {
            if (!lbl_80406034) {
                for (int n = 4; n > 0; n--) {}      // the empty constructors of the static array
                lbl_80406034 = 1;
            }
            Vec4f& rect = SceneMgr__GetScene(scene)->view.viewport;
            lbl_803D5BC4[0].Set(rect.x, rect.y, 0.0f);
            lbl_803D5BC4[1].Set(rect.x + rect.z, rect.y, 0.0f);
            lbl_803D5BC4[2].Set(rect.x + rect.z, rect.y + rect.w, 0.0f);
            lbl_803D5BC4[3].Set(rect.x, rect.y + rect.w, 0.0f);
            corners = lbl_803D5BC4;
        }
        int priority = 0xFDFF - i;
        fade->sprite = EffectHandle__Create(kQuadNoTexture, 0, (U16)priority, additive ? kQuadAdditive : 0, corners, 0, lbl_803A8EE4, -1);
        EffectHandle__GetInfo(fade->sprite, 0, 0, 0, &fade->colors);
        if (!fade->sprite) return;
    }
    if (flags & kScreenFade_Distort) {
        float attack = 0.0f, decay = 0.0f;
        if (flags & kScreenFade_In) decay = seconds;
        else attack = seconds;
        ScreenRipples__Start(20, 15, 0, distortSize);
        ScreenRipples__Add(0, 0.5f, 0.5f, 0.0f, 0.5f, attack, 0, 0.0f, decay, 1, 0,
                     (WaterSignal*)new DistortionWave(DistortionWave::kSine, 0.8f, distortAmplitude));
        ScreenRipples__Add(1, 0.5f, 0.5f, 0.0f, 0.5f, attack, 0, 0.0f, decay, 1, 0,
                     (WaterSignal*)new DistortionWave(DistortionWave::kSine, 0.8f, distortAmplitude));
    }
    if (seconds == 0.0f) seconds = 0.001f;
    fade->duration = seconds;
    fade->time = 0.0f;
    if (fade->flags & kScreenFade_In) fade->time = -0.1f;
    fade->from = from;
    fade->to = to;
    fade->lastTick = Timer__GetMilliseconds();
    fade->useGameTime = gameTime;
    fade->flags |= kScreenFade_SkipStep;
}

// Moves all fades on and sets the colours of their sprites. A wipe has two passes of half the time, each for two of
// the corners. When the game clock stands still, a fade in game time also stops those behind it.
void Fade__UpdateAll() {
    RenderSettings* settings = &lbl_803D6BE0;
    for (int i = 0; i < lbl_803D6BE0.fadeCount; i++) {
        ScreenFade* fade = &settings->fades[i];
        if (fade->duration == 0.0f) continue;
        int now = Timer__GetMilliseconds();
        U32 ticks = now - fade->lastTick;
        fade->lastTick = now;
        float dt = (float)ticks * 0.001f;
        if (fade->useGameTime) {
            dt = gTime.dt;
            if (dt == 0.0f) return;
        }
        if (fade->flags & kScreenFade_SkipStep) {
            fade->flags &= ~kScreenFade_SkipStep;
            dt = 0.0f;
        }
        fade->time += dt;
        int passes = 1;
        float length = fade->duration;
        if (fade->flags & kScreenFade_KindMask) {
            length *= 0.5f;
            passes = 2;
        }
        for (int pass = 0; pass < passes; pass++) {
            float t = fade->time / length;
            if (pass == 1) t -= 1.0f;
            t = MaxN(t, 0.0f);
            t = MinN(t, 1.0f);
            Color color;
            color.r = fade->from.r + (int)(t * (float)(fade->to.r - fade->from.r));
            color.g = fade->from.g + (int)(t * (float)(fade->to.g - fade->from.g));
            color.b = fade->from.b + (int)(t * (float)(fade->to.b - fade->from.b));
            U8 alpha = (U8)(int)(t * 255.0f);
            if (fade->flags & kScreenFade_In) alpha = 0xFF - alpha;
            if (fade->flags & kScreenFade_Opaque) alpha = 0xFF;
            int use[4] = { 1, 1, 1, 1 };    // top left, top right, bottom right, bottom left
            switch ((S32)fade->flags & kScreenFade_KindMask) {
            case kFadeFromTop:
                if (pass == 0) use[2] = use[3] = 0;
                else use[0] = use[1] = 0;
                break;
            case kFadeFromBottom:
                if (pass == 0) use[0] = use[1] = 0;
                else use[2] = use[3] = 0;
                break;
            case kFadeFromRight:
                if (pass == 0) use[0] = use[3] = 0;
                else use[1] = use[2] = 0;
                break;
            case kFadeFromLeft:
                if (pass == 0) use[1] = use[2] = 0;
                else use[0] = use[3] = 0;
                break;
            }
            color.a = alpha;
            for (int k = 0; k < 4; k++)
                if (use[k]) fade->colors[k] = color;
        }
        if (!(fade->time < fade->duration)) Fade__Kill(fade);
    }
}

}
