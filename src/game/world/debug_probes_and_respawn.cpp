// Parts of CWorld: the title screen, the debug probes, the light of each view, and the start of the players in a level.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/level.h"
#include "game/light.h"
#include "game/menu.h"
#include "game/query.h"
#include "game/query_aabb.h"
#include "game/scene.h"
#include "game/surface_types.h"
#include "game/world.h"

static S32 gUnusedDebugFlag = 0;           // nothing uses it, the name is a guess

extern "C" {
S32 gShowPlants = 1;                        // 0 hides all plants

// The menus of the level, and the title screen of the main menu world.
void CWorld__UpdateMenus(CWorld* self) {
    self->hud->PollInput();
    if (self->setup->state == SETUP_RETURN_TO_MENU && self->setup->level == LEVEL_INTRO) {
        self->setup->state = SETUP_MAIN_MENU;
        CWorld__SetPlayerControl(self, 0);
        TitleScreen* title = (TitleScreen*)MenuPage__GetFirst();
        if (title) title->OnStateChanged();
    }
    if (self->setup->state == SETUP_TITLE || self->setup->state == SETUP_TITLE_CLOSING) {
        if (!gSkipTitleOnce && !gSkipTitle) {
            if (MenuInput__JoinPressed(0)) {
                TitleScreen* title = (TitleScreen*)MenuPage__GetFirst();
                if (title) {
                    self->setup->state = SETUP_TITLE_CLOSING;
                    CWorld__SetPlayerControl(self, 0);
                    title->OnStateChanged();
                }
            }
            if (self->setup->state == SETUP_TITLE) CWorld__SetPlayerControl(self, 0);
        } else if (self->setup->state == SETUP_TITLE) {
            CWorld__SetPlayerControl(self, 0);
            if (gSkipTitleOnce || gSkipTitle) self->setup->state = SETUP_TITLE_CLOSING;
            TitleScreen* title = (TitleScreen*)MenuPage__GetFirst();
            if (title) title->OnStateChanged();
        }
    }
}

// Not zero would keep CWorld__UpdateMenus from running.
int CWorld__SkipsMenuUpdate(CWorld* self) { return 0; }
}

static inline int CastRay(CQueryLine& query, RayHit& hit) {
    gCollision->pool.Rewind();
    return hit.Fill(query.GetRay(), gCollision->Find(&query));
}

// The debug probes. debugRayTest: what the camera looks at, as text in the debug overlay and as a cross at the point.
// debugBoxTest: what is in a box of 10 units, 5 units before the camera: 1 to 3 draw all contacts of different entities,
// 4 the triangles of the first contact.
extern "C" void CWorld__DebugProbes(CWorld* self) {
    int hit = 0;
    if (self->debugRayTest) {
        Vec3f back;
        back = gCameraMgr->rot.Fwd();
        RayHit h;
        CQueryLine q;
        q.ray.Set(gCameraMgr->pos, back * -gDisplay.farZ);
        q.GetRay().SetMode(kRayNearest);
        hit = CastRay(q, h);
        if (hit) {
            int surface;
            DebugOverlay__SetLine(3, CMenuItem__Printf("ColXYZ: %.1f %.1f %.1f", h.pos.x, h.pos.y, h.pos.z));
            if (h.actor) {
                surface = h.actor->collision->GetSurfaceType(h.pos, -h.normal, -1);
                DebugOverlay__SetLine(5, CMenuItem__Printf("Actor: %s", h.actor->ts->info->name));
                Vec3f rot;
                Matrix__ToEulerAngles(&h.actor->ts->mtx, &rot);
                Vec3f pos = h.actor->ts->mtx.Pos();
                DebugOverlay__SetLine(1, CMenuItem__Printf("ACTOR pos[XYZ]: %.3f  %.3f  %.3f", pos.x, pos.y, pos.z));
                DebugOverlay__SetLine(2, CMenuItem__Printf("ACTOR rot[XYZ]: %.3f  %.3f  %.3f", rot.x, rot.y, rot.z));
            } else {
                surface = h.surface;
                DebugOverlay__SetLine(5, CMenuItem__Printf("Static collision data"));
                DebugOverlay__SetLine(1, CMenuItem__Printf(" "));
                DebugOverlay__SetLine(2, CMenuItem__Printf(" "));
            }
            if (surface == 0xFF) DebugOverlay__SetLine(4, CMenuItem__Printf("Material: %s", "Invalid Surface"));
            else DebugOverlay__SetLine(4, CMenuItem__Printf("Material: %s", gSurfaces->GetEntryName(surface)));
            DebugDraw__SurfacePoint(h.pos, h.normal, 5, 1, 3, 1.0f);
        }
    }
    if (self->debugBoxTest) {
        Vec3f center(0.0f, 0.0f, -5.0f);
        center = gCameraMgr->view.ToLocal(center);
        Vec3f half(5.0f, 5.0f, 5.0f);
        CQueryAabb q;
        q.category |= kLayer00400000;
        q.box.Set(center - half, center + half);
        gCollision->pool.Rewind();
        switch (self->debugBoxTest) {
        case 1: {
            q.excludeMask = kLayerTerrain;
            PooledListChunk* result = gCollision->Find(&q, &gActorMgr->all);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->DebugDraw(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 2: {
            PooledListChunk* result = gCollision->Find(&q, &gActorMgr->all);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->DebugDraw(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 3: {
            q.includeMask = kLayerTerrain;
            PooledListChunk* result = gCollision->Find(&q);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->DebugDraw(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 4: {
            q.includeMask = kLayerTerrain;
            PooledListChunk* result = gCollision->Find(&q);
            if (result) {
                MeshFaces* faces = &((AabbMeshPair*)(CollisionPair*)Contact::First(result)->touches->pair)->touching;
                MeshFaces__DebugDrawEdges(faces, 1);
                MeshFaces__DebugDrawNormals(faces, 5);
            }
            break;
        }
        }
        MeshShape__DebugDrawTriangles(&gCollision->terrain.mesh);
    }
}

extern "C" {
// Registers the weapons that belong to the level.
int CWorld__LoadWeapons(CWorld* self) { return WeaponRegistry__AddLevelWeapons(&self->weapons); }

// Frame hook before each scene is drawn: switches to the light of its view.
int CWorld__SelectViewLighting(CWorld* self) {
    int view = gSceneMgr.current->handle;
    int count = self->numViews;
    int i = 0;
    while (i < count && self->views[i] != view) i++;
    if (i == self->numViews) return 1;
    CWorld__ApplyLighting(self, i);
    return 1;
}

// Uses the light settings of a view.
void CWorld__ApplyLighting(CWorld* self, int view) {
    if (self->viewLighting[view] != self->currentLighting) {
        WorldLighting__Apply(&self->lighting[self->viewLighting[view]], 1);
        self->currentLighting = self->viewLighting[view];
    }
}

// Frame hook after the sprites, does nothing.
int CWorld__AfterSpritesHook() { return 1; }
}

static inline int IsSplitScreen(int level) {
    int split = 0;
    if ((gLevels[level].flags & LEVEL_SPLIT_SCREEN) || (gLevels[level].flags & LEVEL_SPLIT_SIDE_BY_SIDE)) split = 1;
    return split;
}
// &gCameraMgr[i], summed as integers with the offset first: the code needs this order.
static inline CCameraMgr* PlayerCamera_DebugProbesAndRespawn(int i) {
    char* offset = (char*)(i * sizeof(CCameraMgr));
    offset += (int)(CCameraMgr*)gCameraMgr;
    return (CCameraMgr*)offset;
}
// Whether the player comes from a warp.
static inline int HasWarp(const PersistentData& data) { int r = 1; if (data.warp == 0) r = 0; return r; }

// Puts a player into the level: at the destination of its warp, or at its last safe place with at least 75 % health and full
// juju. Resets its cameras, chooses the one of the level, and fades in unless the loading screen is up.
extern "C" void CWorld__RespawnPlayer(CWorld* self, int player) {
    if (HasWarp(gGame->persistentData)) {
        PersistentData__GetWarpPosition(&gGame->persistentData, &self->startPos[player], &self->startRot[player]);
        gGame->persistentData.warp = 0;
        CAvatar__PlaceAt(self->players[player], &self->startPos[player], self->startRot[player]);
        self->banjoCameras[player].Start(0);
        FollowCamera__Reset(&self->followCameras[player]);
        BoardCamera__Reset(&self->boardCameras[player]);
        PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFollowCam);
    } else {
        if (!CAvatar__ReturnToSafePlace(self->players[player])) CAvatar__PlaceAt(self->players[player], &self->startPos[player], self->startRot[player]);
        int dead = self->players[player]->health == 0.0f;
        CAvatar__SetHealth(self->players[player], Max(self->players[player]->health, self->players[player]->maxHealth * 0.75f));
        if (dead && !(gLevels[self->setup->level].flags & LEVEL_DINKY_GAME)) gWorld->hud->ShowHealth(0);
        self->players[player]->inventory->slots[AVATAR_ITEM_JUJU].max = self->players[player]->inventory->slots[AVATAR_ITEM_JUJU].amount = 1000.0f;
        Appear(self->players[player]);
        self->banjoCameras[player].Start(0);
        FollowCamera__Reset(&self->followCameras[player]);
        switch (self->setup->level) {
        case LEVEL_ST1RR1:
        case LEVEL_ST1RR2:
        case LEVEL_ST2RR3:
        case LEVEL_D_KUALIFIER:
        case LEVEL_D_KRASHKOURSE:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFlexibleCam);
            break;
        case LEVEL_D_SNOW:
        case LEVEL_D_SANDAIR:
        case LEVEL_D_SNOWTRICK:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kBoardCam);
            break;
        case LEVEL_D_FROGGER:
            AvatarInventory__AddItem(self->players[player]->inventory, AVATAR_ITEM_FROG, 0, 1.0f);
            self->players[player]->inventory->levelGuise = AVATAR_ITEM_FROG;
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFollowCam);
            break;
        case LEVEL_D_VINE:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kStickCam);
            break;
        case LEVEL_DRMTWR:
        case LEVEL_DRMFORT:
        case LEVEL_D_MUMMY:
        case LEVEL_D_HEAD:
        case LEVEL_D_FRENZY:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kSpectatorCam);
            break;
        // These have the same camera as the other levels.
        case LEVEL_ST2RWA:
        case LEVEL_ST2RWB:
        case LEVEL_ST2RWC:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFollowCam);
            break;
        case LEVEL_ST2RAA:
        case LEVEL_ST2RAB:
        case LEVEL_D_DART:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFollowCam);
            break;
        default:
            PlayerCamera_DebugProbesAndRespawn(player)->SetMode(kFollowCam);
            break;
        }
        if (gLoadingScreenOn) return;
        int view = 0;
        if (IsSplitScreen(self->setup->level)) view = self->views[player];
        if (!gGame->IsTwoPlayerLevel(self->setup->level) || IsSplitScreen(self->setup->level)) {
            if (self->setup->level == LEVEL_ARENA) Fade__StartInPreset(2, 0, view);
            else Fade__StartInPreset(CPersistentData__GetInt(&gGame->persistentData, "last_fade"), 0, view);
        }
    }
}

// Puts all players into the level and starts its music.
extern "C" void CWorld__RespawnPlayers(CWorld* self) {
    for (unsigned i = 0; i < self->numPlayers; i++) CWorld__RespawnPlayer(self, i);
    CWorld__StartMusic(self, 1);
}
