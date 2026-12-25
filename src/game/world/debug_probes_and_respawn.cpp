// Parts of CWorld: the title screen, the debug probes, the light of each view, and the start of the players in a level.
#define OWNS_8006B2F0
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/light.h"
#include "game/menu.h"
#include "game/query.h"
#include "game/world.h"

extern "C" {
extern Id16 kProbeLineId asm("kClass_64000000");
extern Id16 kProbeBoxId asm("lbl_803C5CBC");
extern S32 lbl_80404EE4;                // either of these two skips the title screen
extern S32 lbl_80404EE8;
extern S32 lbl_80404F00;                // the loading screen is up
extern F32 lbl_803A9394[];              // far clip distance

void fn_8006CB7C(CWorld* self, int player);
void fn_8006CBE0(CWorld* self, int player);
void fn_8006D520(CWorld* self, int restart);
void fn_8006E1B8(int line, const char* text);

// Like CCollisionMgr::Cast, but only with the actors of a list and the static world.
void CastAtActors(CCollisionMgr* collision, PooledListChunk* out, MarkPool* pool, CStageEntity* query, ActorList* actors,
                  ActorListNode* first) asm("fn_8021D828");
// Draws a cross and the normal at a point; the colours are for the front, the back and the cross.
void DrawPoint(const Vec3f* pos, const Vec3f* normal, int front, int back, int cross, float size) asm("fn_801BE16C");
// Position and heading at the door that the entry names.
void FindDoor(GP(void)* entry, Vec3f* pos, F32* heading) asm("fn_80054B94");

// The menus of the level, and the title screen of the main menu world.
void fn_8006B2F0(CWorld* self) {
    self->hud->PollInput();
    if (self->setup->state == SETUP_RETURN_TO_MENU && self->setup->level == LEVEL_INTRO) {
        self->setup->state = SETUP_MAIN_MENU;
        fn_80066AC8(self, 0);
        TitleScreen* title = (TitleScreen*)fn_8005F8AC();
        if (title) title->TitleScreen_v126();
    }
    if (self->setup->state == SETUP_TITLE || self->setup->state == SETUP_TITLE_CLOSING) {
        if (!lbl_80404EE4 && !lbl_80404EE8) {
            if (fn_8003D2E8(0)) {
                TitleScreen* title = (TitleScreen*)fn_8005F8AC();
                if (title) {
                    self->setup->state = SETUP_TITLE_CLOSING;
                    fn_80066AC8(self, 0);
                    title->TitleScreen_v126();
                }
            }
            if (self->setup->state == SETUP_TITLE) fn_80066AC8(self, 0);
        } else if (self->setup->state == SETUP_TITLE) {
            fn_80066AC8(self, 0);
            if (lbl_80404EE4 || lbl_80404EE8) self->setup->state = SETUP_TITLE_CLOSING;
            TitleScreen* title = (TitleScreen*)fn_8005F8AC();
            if (title) title->TitleScreen_v126();
        }
    }
}

// Not zero would keep fn_8006B2F0 from running.
int fn_8006B484(CWorld* self) { return 0; }
}

// The queries of the debug probes: CQueryLine and CQueryAabb, but the class id is copied word by word and the ray clears
// active before it sets the flags. The code needs both.
struct ProbeEntity {
    Id16 type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;

    ProbeEntity(const Id16& id) {
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);
};

struct ProbeQuery : ProbeEntity {
    S32 ownShape;
    SingleShapeInterface single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    ProbeQuery(const Id16& id) : ProbeEntity(id) {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);
    void ApplyIgnored() {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
    void SetShape(void* s) {
        ownShape = 1;
        shape = s;
        single.SetShape(s);
        ApplyIgnored();
    }
};

struct ProbeRay : CollisionShape {
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(CollisionPair) hit;
    S32 active;

    ProbeRay() {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        active = 0;
        flags = RayShape::Mix(RayShape::Mix(RayShape::Mix(0, kRayHitBoth, kRaySideMask), kRaySegment, kRayRangeMask),
                              kRayAll, kRayModeMask);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
};
SIZE_CHECK(ProbeRay, sizeof(RayShape));

struct ProbeLineQuery : ProbeQuery {
    ProbeRay ray;

    ProbeLineQuery(const Id16& id = kProbeLineId) : ProbeQuery(id) {
        selectShape = 0;
        SetShape(&ray);
    }
    ~ProbeLineQuery();
    virtual int StageEntity_v00(StageVolume* out);
    RayShape& GetRay() { return *(RayShape*)(CollisionShape*)&ray; }
};
SIZE_CHECK(ProbeLineQuery, sizeof(CQueryLine));

struct ProbeBoxQuery : ProbeQuery {
    AabbShape box;

    ProbeBoxQuery(const Id16& id = kProbeBoxId) : ProbeQuery(id) { SetShape(&box); }
    ~ProbeBoxQuery();
    virtual int StageEntity_v00(StageVolume* out);
};
SIZE_CHECK(ProbeBoxQuery, sizeof(CQueryAabb));

static inline PooledListChunk* FindActors(CCollisionMgr* collision, CStageEntity* query, ActorList* actors) {
    MarkPool* pool = &collision->pool;
    PooledListChunk* result = CCollisionMgr::NewResult(pool);
    if (!result) return 0;
    CastAtActors(collision, result, pool, query, actors, actors->head);
    if (!result->items) {
        PoolDelete(result);
        result = 0;
    }
    return result;
}

static inline int CastRay(ProbeLineQuery& query, RayHit& hit) {
    gCollision->pool.Rewind();
    return hit.Fill(query.GetRay(), gCollision->Find((CStageEntity*)&query));
}

// The debug probes. debugRayTest: what the camera looks at, as text in the debug overlay and as a cross at the point.
// debugBoxTest: what is in a box of 10 units, 5 units before the camera: 1 to 3 draw all contacts of different entities,
// 4 the triangles of the first contact.
extern "C" void fn_8006B48C(CWorld* self) {
    int hit = 0;
    if (self->debugRayTest) {
        Vec3f back;
        back = gCameraMgr->rot.Fwd();
        RayHit h;
        ProbeLineQuery q;
        q.ray.Set(gCameraMgr->pos, back * -lbl_803A9394[0]);
        q.GetRay().SetMode(kRayNearest);
        hit = CastRay(q, h);
        if (hit) {
            int surface;
            fn_8006E1B8(3, CMenuItem_Printf("ColXYZ: %.1f %.1f %.1f", h.pos.x, h.pos.y, h.pos.z));
            if (h.actor) {
                surface = ((ActorInterface*)(CollisionInterface*)h.actor->collision)->ActorInterface_v11(h.pos, -h.normal, -1);
                fn_8006E1B8(5, CMenuItem_Printf("Actor: %s", h.actor->ts->info->name));
                Vec3f rot;
                fn_8020EB48(&h.actor->ts->mtx, &rot);
                Vec3f pos = h.actor->ts->mtx.Pos();
                fn_8006E1B8(1, CMenuItem_Printf("ACTOR pos[XYZ]: %.3f  %.3f  %.3f", pos.x, pos.y, pos.z));
                fn_8006E1B8(2, CMenuItem_Printf("ACTOR rot[XYZ]: %.3f  %.3f  %.3f", rot.x, rot.y, rot.z));
            } else {
                surface = h.surface;
                fn_8006E1B8(5, CMenuItem_Printf("Static collision data"));
                fn_8006E1B8(1, CMenuItem_Printf(" "));
                fn_8006E1B8(2, CMenuItem_Printf(" "));
            }
            if (surface == 0xFF) fn_8006E1B8(4, CMenuItem_Printf("Material: %s", "Invalid Surface"));
            else fn_8006E1B8(4, CMenuItem_Printf("Material: %s", gSurfaces->GetEntryName(surface)));
            DrawPoint(&h.pos, &h.normal, 5, 1, 3, 1.0f);
        }
    }
    if (self->debugBoxTest) {
        Vec3f center(0.0f, 0.0f, -5.0f);
        center = gCameraMgr->view.ToLocal(center);
        Vec3f half(5.0f, 5.0f, 5.0f);
        ProbeBoxQuery q;
        q.category |= kLayer00400000;
        q.box.Set(center - half, center + half);
        gCollision->pool.Rewind();
        switch (self->debugBoxTest) {
        case 1: {
            q.excludeMask = kLayer80000000;
            PooledListChunk* result = FindActors(gCollision, (CStageEntity*)&q, &gActorMgr->all);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->StageEntity_v03(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 2: {
            PooledListChunk* result = FindActors(gCollision, (CStageEntity*)&q, &gActorMgr->all);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->StageEntity_v03(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 3: {
            q.includeMask = kLayer80000000;
            PooledListChunk* result = gCollision->Find((CStageEntity*)&q);
            if (result) {
                for (Contact* c = Contact::First(result); c; c = c->next) c->b->StageEntity_v03(c);
                if (result) PoolDelete(result);
            }
            break;
        }
        case 4: {
            q.includeMask = kLayer80000000;
            PooledListChunk* result = gCollision->Find((CStageEntity*)&q);
            if (result) {
                MeshFaces* faces = &((AabbMeshPair*)(CollisionPair*)Contact::First(result)->touches->pair)->touching;
                fn_80237434(faces, 1);
                fn_802374D4(faces, 5);
            }
            break;
        }
        }
        fn_802367E4(&gCollision->terrainShape);
    }
}

extern "C" {
// Registers the weapons.
int fn_8006CAD8(CWorld* self) { return fn_800748CC((char*)&self->weapons); }

// Scene callback, before a view is drawn: switches to the light of that view.
int fn_8006CAFC(CWorld* self) {
    int view = lbl_803D6A44[0]->handle;
    int count = self->numViews;
    int i = 0;
    while (i < count && self->views[i] != view) i++;
    if (i == self->numViews) return 1;
    fn_8006CB7C(self, i);
    return 1;
}

// Uses the light settings of view i.
void fn_8006CB7C(CWorld* self, int i) {
    if (self->viewLighting[i] != self->currentLighting) {
        fn_802F7BEC((char*)&self->lighting[self->viewLighting[i]], 1);
        self->currentLighting = self->viewLighting[i];
    }
}

// The other scene callback, does nothing.
int fn_8006CBD8() { return 1; }
}

static inline int IsSplitScreen(int level) {
    int split = 0;
    if ((gLevels[level].flags & LEVEL_SPLIT_SCREEN) || (gLevels[level].flags & LEVEL_SPLIT_SIDE_BY_SIDE)) split = 1;
    return split;
}
// The sum is formed with integers, the original adds the offset first.
static inline CCameraMgr* PlayerCamera(int i) {
    char* offset = (char*)(i * sizeof(CCameraMgr));
    offset += (int)(CCameraMgr*)gCameraMgr;
    return (CCameraMgr*)offset;
}
// An entry of the persistent data says through which door the player comes.
static inline int HasEntry(const PersistentData& data) { int r = 1; if (data.unk_0000 == 0) r = 0; return r; }

// Puts a player into the level: at the door it comes through, or at its last safe place with at least 75 % health and full
// juju. Resets its cameras, chooses the one of the level, and fades in unless the loading screen is up.
extern "C" void fn_8006CBE0(CWorld* self, int i) {
    if (HasEntry(gGame->persistentData)) {
        FindDoor((GP(void)*)&gGame->persistentData, &self->startPos[i], &self->startRot[i]);
        gGame->persistentData.unk_0000 = 0;
        fn_80111894(self->players[i], &self->startPos[i], self->startRot[i]);
        self->banjoCameras[i].BanjoCamera_v05(0);
        fn_800FC350(&self->followCameras[i]);
        fn_80104D2C(&self->boardCameras[i]);
        PlayerCamera(i)->SetMode(kFollowCam);
    } else {
        if (!fn_80111714(self->players[i])) fn_80111894(self->players[i], &self->startPos[i], self->startRot[i]);
        int dead = self->players[i]->health == 0.0f;
        fn_80115A54(self->players[i], Max(self->players[i]->health, self->players[i]->maxHealth * 0.75f));
        if (dead && !(gLevels[self->setup->level].flags & LEVEL_DINKY_GAME)) gWorld->hud->ShowHealth(0);
        self->players[i]->inventory->slots[AVATAR_ITEM_JUJU].max = self->players[i]->inventory->slots[AVATAR_ITEM_JUJU].amount = 1000.0f;
        fn_80111B00(self->players[i]);
        self->banjoCameras[i].BanjoCamera_v05(0);
        fn_800FC350(&self->followCameras[i]);
        switch (self->setup->level) {
        case LEVEL_ST1RR1:
        case LEVEL_ST1RR2:
        case LEVEL_ST2RR3:
        case LEVEL_D_KUALIFIER:
        case LEVEL_D_KRASHKOURSE:
            PlayerCamera(i)->SetMode(kFlexibleCam);
            break;
        case LEVEL_D_SNOW:
        case LEVEL_D_SANDAIR:
        case LEVEL_D_SNOWTRICK:
            PlayerCamera(i)->SetMode(kBoardCam);
            break;
        case LEVEL_D_FROGGER:
            fn_8011B9B8(self->players[i]->inventory, AVATAR_ITEM_FROG, 0, 1.0f);
            self->players[i]->inventory->unk_208 = AVATAR_ITEM_FROG;
            PlayerCamera(i)->SetMode(kFollowCam);
            break;
        case LEVEL_D_VINE:
            PlayerCamera(i)->SetMode(kStickCam);
            break;
        case LEVEL_DRMTWR:
        case LEVEL_DRMFORT:
        case LEVEL_D_MUMMY:
        case LEVEL_D_HEAD:
        case LEVEL_D_FRENZY:
            PlayerCamera(i)->SetMode(kSpectatorCam);
            break;
        // These have the same camera as the other levels.
        case LEVEL_ST2RWA:
        case LEVEL_ST2RWB:
        case LEVEL_ST2RWC:
            PlayerCamera(i)->SetMode(kFollowCam);
            break;
        case LEVEL_ST2RAA:
        case LEVEL_ST2RAB:
        case LEVEL_D_DART:
            PlayerCamera(i)->SetMode(kFollowCam);
            break;
        default:
            PlayerCamera(i)->SetMode(kFollowCam);
            break;
        }
        if (lbl_80404F00) return;
        int view = 0;
        if (IsSplitScreen(self->setup->level)) view = self->views[i];
        if (!gGame->IsTwoPlayerLevel(self->setup->level) || IsSplitScreen(self->setup->level)) {
            if (self->setup->level == LEVEL_ARENA) fn_80299610(2, 0, view);
            else fn_80299610(CPersistentData_GetInt((char*)&gGame->persistentData, "last_fade"), 0, view);
        }
    }
}

// Puts all players into the level and starts its music.
extern "C" void fn_8006D18C(CWorld* self) {
    for (unsigned i = 0; i < self->numPlayers; i++) fn_8006CBE0(self, i);
    fn_8006D520(self, 1);
}
