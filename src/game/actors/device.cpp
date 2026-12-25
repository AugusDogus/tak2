// CDevice: the shrines, totems and other fixed devices that the player uses.
#define OWNS_80086B0C
#include "game/functions.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/script.h"
#include "game/world.h"

// Values of an entry "warp" of the persistent data.
enum {
    kWarpKnown = 0,
    kWarpUsed = 4               // the player used the shrine
};
enum { kWarpMatch = MATCH_NAME | MATCH_KEY | MATCH_LEVEL };

enum { kDeviceHovers = 4 };     // DeviceType::flags

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern S32 lbl_80405F88;                // random seed

void CDevice__Use(CDevice* self, CAvatar* user);
int CDevice__IsActive(CDevice* self);
void CDevice__StartTotemEffect(CDevice* self);
int CDevice__GetOwnSaveSize(CDevice* self);
}

CDevice::CDevice() : CFloater(*kClass_Device)
{
    deviceType = 0;
    emitter = 0;
}

CDevice::~CDevice() {}

// Reads the settings of the section device_info. The kind of the device follows from its name.
int CDevice::Simple_v45()
{
    int i = 0;
    kind = DEVICE_NONE;
    deviceType = 0;
    used = 0;
    if (!CFloater::Simple_v45()) return 0;
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "device_info");
    const char* deviceName = name;
    if (deviceName) {
        int n = 0;
        while (strlen(lbl_803A0198[n].name) && strcasecmp(deviceName, lbl_803A0198[n].name)) n++;
        if (strlen(lbl_803A0198[n].name)) kind = lbl_803A0198[n].kind;
    }
    for (; lbl_803A01D8[i].kind; i++)
        if (lbl_803A01D8[i].kind == kind) {
            deviceType = &lbl_803A01D8[i];
            break;
        }
    if (!deviceType) deviceType = &lbl_803A01D8[i];
    id = 0;
    unsigned number = Attr__ReadInt(gAttrReader, "device_ID", "ID");
    if (number <= 31) id = 1 << number;
    extraInfo = 0;
    strcpy(linkedInstance, "");
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM: {
        S32 totemIds[4] = { 9, 10, 11, 12 };
        id = totemIds[number];
        extraInfo = Attr__ReadInt(gAttrReader, "device_extraInfo", "extraInfo");
        enemiesLeft = 0;
        int level = gWorld->setup->level;
        int waits = 0;
        if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB) waits = 1;
        needsSaveValue = waits;
        if (waits) {
            strcpy(saveValueName, CWorld__GetLevelDir(gWorld));
            strcat(saveValueName, "TotemsActivated");
        }
        category |= kLayer00000004;
        CSimple__SetBoxSize((char*)this, 0.0f, 0.0f, 0.0f);
        break;
    }
    case DEVICE_TELESCOPE: {
        char* linked = Attr__ReadString(gAttrReader, "device_linked_instance", "linked_instance");
        if (linked) {
            strncpy(linkedInstance, linked, sizeof(linkedInstance));
            linkedInstance[sizeof(linkedInstance) - 1] = 0;
        }
        break;
    }
    }
    if (deviceType->flags & kDeviceHovers) {
        hoverTime = 0.0f;
        home = CActor::pos;
        spinTimeLeft = 0.0f;
        spinSpeed = 0.0f;
    }
    return 1;
}

// A warp shrine that is not hidden gets an entry in the persistent data.
void CDevice::Simple_v46()
{
    switch (kind) {
    case DEVICE_WARP_SHRINE: {
        bool hidden = ts_GetVarInt(ts, TS_THREAD_AI, "bHidden");
        if (!hidden) {
            if (!PersistentData__FindFirst(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, 0, kWarpMatch))
                PersistentData__SetValue(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, kWarpKnown);
        }
        break;
    }
    case DEVICE_SHRINE:
        category |= kLayer00000004.Plus(kLayer02000000);
        break;
    }
}

extern "C" {
// The player uses the device.
void CDevice__Use(CDevice* self, CAvatar*)
{
    switch (self->kind) {
    case DEVICE_ANIMAL_TOTEM:
        CDevice__StartTotemEffect(self);
        self->used = 1;
        break;
    case DEVICE_SHRINE:
        self->used = 1;
        break;
    case DEVICE_WARP_SHRINE:
        PersistentData__SetValue(&gGame->persistentData, "warp", self->ts->info->name, gWorld->setup->level, kWarpUsed);
        PauseMenu__OpenWarpDialog(gWorld->hud, (char*)self);
        break;
    case DEVICE_CHOOSE_ANIMAL:
        CPersistentData__SetInt(&gGame->persistentData, "takanimal", self->id);
        CProtagonist__DisableCollision(self);
        break;
    case DEVICE_HEALTH_SHRINE:
    case DEVICE_TELESCOPE:
        break;
    }
}

// Whether the device is active: a shrine after its use, a totem when its enemies are gone and its saved value is set (it
// is used at once then), any other device always.
int CDevice__IsActive(CDevice* self)
{
    int active = 1;
    int kind = self->kind;
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM:
        active = 0;
        if (self->enemiesLeft == 0 &&
            (self->needsSaveValue == 0 || CPersistentData__GetInt((char*)&gGame->persistentData, self->saveValueName)))
            active = 1;
        if (active && !self->used) CDevice__Use(self, 0);
        break;
    case DEVICE_SHRINE:
        active = self->used;
        break;
    }
    return active;
}
}

// A hovering device moves up and down and turns to the left or right for 1 to 3 seconds at a time. A totem counts its
// enemies and gets less transparent the fewer are left.
void CDevice::Actor_v14()
{
    CSimple::Actor_v14();
    if (deviceType->flags & kDeviceHovers) {
        float dt = gTime.dt;
        float time = hoverTime + dt;
        hoverTime = time;
        spinTimeLeft = spinTimeLeft - dt;
        if (ts->info->drawnFrame == lbl_803D6A94[0]) {
            float slow = sinf(time + time);
            float three = 3.0f;         // for the time, the longest turn and the speed: one register in the original
            float fast = sinf(hoverTime * three);
            CFloater__SetHeight((char*)this, (slow + fast) * 0.15f + home.y);
            if (!(spinTimeLeft > 0.0f)) {
                spinTimeLeft = RandRange(&lbl_80405F88, 1.0f, three);
                if (Rand__RangeInt(&lbl_80405F88, 0, 10) <= 4) spinSpeed = three;
                else spinSpeed = -3.0f;
            }
            CSimple__SetRotVelY(this, spinSpeed);
        }
    }
    if (kind == DEVICE_ANIMAL_TOTEM && extraInfo) {
        int left = EnemyGroup__CountLeft(extraInfo);
        enemiesLeft = left;
        ts->alpha = 1.0f / ((float)left + 1.0f);
    }
}

extern "C" {
// Starts the particles that show the animal of a totem.
void CDevice__StartTotemEffect(CDevice* self)
{
    if (self->emitter == 0) {
        int animal;
        switch (self->id) {
        case 9: animal = 0; break;
        case 10: animal = 1; break;
        case 11: animal = 2; break;
        case 12: animal = 3; break;
        }
        const char* effects[4] = { "TotemIndicatorBear", "TotemIndicatorSquirrel", "TotemIndicatorFrog", "TotemIndicatorBoar" };
        self->emitter = (U32)ParticleEmitter__Create(effects[animal], &self->CActor::pos, 0, 0, 0, 0, 1, 0, -1);
    }
}
}

const char* CDevice::GetTypeName() { return "Device"; }

extern "C" {
// Size of the part of the save record that belongs to CDevice.
int CDevice__GetOwnSaveSize(CDevice*) { return 16; }
}

int CDevice::Actor_v22() { return CDevice__GetOwnSaveSize(this) + CFloater::Actor_v22(); }

int CDevice::Actor_v23(void* record, int save)
{
    if (save) *(S32*)record = used;
    else used = *(S32*)record;
    CFloater::Actor_v23((char*)record + CDevice__GetOwnSaveSize(this), save);
    return CDevice::Actor_v22();
}
