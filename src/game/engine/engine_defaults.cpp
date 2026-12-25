// The static engine object, and the small virtual functions of the engine classes: what a device, an input manager or a memory card does by default.
#define OWNS_801AE9FC
#include "game/functions.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/save.h"

extern "C" {
extern char lbl_80379218[];         // vtable of InputDevice
extern char lbl_803792E0[];         // vtable of the base of ConsoleLink

int MemoryCard__GetBlocksForPayload(MemoryCard* self, int size);
}

// Priority of the static objects without an init_priority attribute.
enum { kDefaultInitPriority = 0xFFFF };

// Constructs (init is not 0) or destroys gEngineStatic.
extern "C" void gEngineStatic__InitOrDestroy(int init, int priority)
{
    if (priority == kDefaultInitPriority) {
        if (init) CEngine__ctor((char*)&gEngineStatic);
        else CEngine__dtor((char*)&gEngineStatic, 2);
    }
}

GameApp::~GameApp() {}

// InputDevice: a device without a motor.

InputDevice::~InputDevice() {}

int InputDevice::StartRumble(int strength, int unused) { return 0; }

int InputDevice::StartRumbleFor(int ms, int strength, int unused) { return 0; }

int InputDevice::StopRumble(int cancelTimer) { return 0; }

void InputDevice::EndFrame() {}

void InputDevice::InputDevice_v10() {}

int InputDevice::InputDevice_v11() { return 0; }

// EngineBase

EngineBase::~EngineBase() {}

int EngineBase::Init(const char* commandLine) { return 1; }

void EngineBase::Shutdown() {}

void EngineBase::RunFrame() {}

// InputMgrBase: every player has a device, and the devices are those of the players.

InputMgrBase::~InputMgrBase() {}

void InputMgrBase::BeginFrame() {}

void InputMgrBase::EndFrame() {}

void InputMgrBase::ResetPlayers() {}

void InputMgrBase::AssignDevice(int player, unsigned int index) {}

void InputMgrBase::InputMgr_v05() {}

int InputMgrBase::HasDevice(unsigned int player) { return 1; }

int InputMgrBase::IsDeviceAssigned(unsigned int index) { return 1; }

int InputMgrBase::InputMgr_v08(int index, int) { return index; }

InputDevice* InputMgrBase::GetDevice(unsigned int index) { return GetPlayerDevice(index); }

InputDevice* InputMgrBase::GetFirstDevice() { return GetPlayerDevice(0); }

int InputMgrBase::InputMgr_v13() { return 0; }

unsigned int InputMgrBase::InputMgr_v14() { return GetNumDevices(); }

// CInputMgr

unsigned int CInputMgr::GetNumDevices() { return numDevices; }

// The controller in the port of the player, 0 for a wrong number.
InputDevice* CInputMgr::GetPlayerDevice(unsigned int player)
{
    if (player >= kNumDevices) return 0;
    return devices[player];
}

// Destructor of ConsoleLink. Only the vtable store of its base is left.
extern "C" void ConsoleLink__dtor(ConsoleLink* self, int flags)
{
    OFF(void*, self, 0x4) = lbl_803792E0;
    if (flags & 1) Heap_Delete(self);
}

// StorageDevice: a device that has no comments and does not know its size.

// StorageDevice::SetComment. As a member it would emit the vtable here.
extern "C" int StorageDevice__SetComment(StorageDevice* self, const char* comment) { return 0; }

int StorageDevice::SetCommentInSlot(int slot, const char* comment) { return 0; }

int StorageDevice::GetFreeSpace(S32* files, S32* blocks)
{
    *files = 0;
    *blocks = 0;
    return 0;
}

int StorageDevice::GetFreeSpaceInSlot(int slot, S32* files, S32* blocks)
{
    *files = 0;
    *blocks = 0;
    return 0;
}

int StorageDevice::GetCapacity(S32* blocks)
{
    *blocks = 0;
    return 0;
}

int StorageDevice::GetCapacityInSlot(int slot, S32* blocks)
{
    *blocks = 0;
    return 0;
}

void StorageDevice::StorageDevice_v29() {}

// MemoryCard: the functions without a slot use the selected one.

enum { kCardBlockSize = 0x2000 };

int MemoryCard::BytesToBlocks(int size) { return (U32)(size + kCardBlockSize - 1) / kCardBlockSize; }

int MemoryCard::StorageDevice_v20() { return 0; }

int MemoryCard::GetFreeSpace(S32* files, S32* blocks) { return GetFreeSpaceInSlot(slot, files, blocks); }

int MemoryCard::GetCapacity(S32* blocks) { return GetCapacityInSlot(slot, blocks); }

int MemoryCard::GetBlockSize() { return kCardBlockSize; }

// Blocks of a save file with size bytes of data: one more for the CardHeader.
int MemoryCard::GetFileBlocks(int slot, int size) { return MemoryCard__GetBlocksForPayload(this, size) + 1; }

// Blocks of the data, rounded up to 8 bytes, with a CardStamp before and after it.
extern "C" int MemoryCard__GetBlocksForPayload(MemoryCard* self, int size)
{
    return self->BytesToBlocks(((size + 7) & ~7) + 2 * sizeof(CardStamp));
}

// Destructor of the keyboard, an InputDevice. Only the vtable store of the base is left.
extern "C" void InputDeviceKeyboard__dtor(InputDevice* self, int flags)
{
    OFF(void*, self, 0xE8) = lbl_80379218;
    if (flags & 1) Heap_Delete(self);
}

// GetName of the keyboard.
extern "C" const char* InputDeviceKeyboard__GetName(InputDevice* self) { return "Keyboard"; }

// Destructor of the base of ConsoleLink.
extern "C" void ConsoleLinkBase__dtor(ConsoleLink* self, int flags)
{
    OFF(void*, self, 0x4) = lbl_803792E0;
    if (flags & 1) Heap_Delete(self);
}

// Entry in the list of static constructors.
extern "C" void gEngineStatic__GlobalCtor() { gEngineStatic__InitOrDestroy(1, kDefaultInitPriority); }

// Entry in the list of static destructors.
extern "C" void gEngineStatic__GlobalDtor() { gEngineStatic__InitOrDestroy(0, kDefaultInitPriority); }
