#ifndef GAME_INLINE_TEXTURE_ANIM_H
#define GAME_INLINE_TEXTURE_ANIM_H
// Movement of the texture coordinates. Each change updates kTextureAnim_HasUv.
#include "game/functions.h"
#include "game/texture.h"

static inline void SetU(TextureAnim* t, float v) { t->u = v; TextureAnim__RefreshUvFlag(t); }
static inline void SetV(TextureAnim* t, float v) { t->v = v; TextureAnim__RefreshUvFlag(t); }
static inline void SetAngle(TextureAnim* t, float v) { t->angle = v; TextureAnim__RefreshUvFlag(t); }
static inline void SetUSpeed(TextureAnim* t, float v) { t->uSpeed = v; TextureAnim__RefreshUvFlag(t); }
static inline void SetVSpeed(TextureAnim* t, float v) { t->vSpeed = v; TextureAnim__RefreshUvFlag(t); }
static inline void SetSpin(TextureAnim* t, float v) { t->spin = v; TextureAnim__RefreshUvFlag(t); }
#endif
