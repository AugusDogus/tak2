// Script natives of the lists: arrays of integers or object addresses that a script makes, fills and destroys.
#include "game/functions.h"
#include "game/array.h"
#include "game/files.h"
#include "game/script.h"
#include "game/variables.h"

static inline ArrayS32* PopList(ts_Actor* ts, int thread) { return (ArrayS32*)ts_PopInt(ts, thread); }

// Removes n elements from element i on, which must exist.
static inline void RemoveElements(ArrayS32& list, int i, int n = 1) {
    S32* p = &list.data[i];
    int tail = list.count - (i + n);
    if (tail > 0) memmove(p, p + n, tail * sizeof(S32));
    list.count -= n;
    if (list.clearOnFree) memset(&list.data[list.count], 0, n * sizeof(S32));
}

extern "C" {
void List__New(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)new ArrayS32(64, 8)); }

// Arguments: value, list.
void List__Add(ts_Actor* ts, int thread) {
    S32 value = ts_PopInt(ts, thread);
    PopList(ts, thread)->Add(value);
}

void List__PrintConsole(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    CmdCon__PrintNotify(gConsole, "List Count: %i", list->count);
    for (int i = 0; i < list->Count(); i++) CmdCon__PrintNotify(gConsole, " Item[%i] = %i", i, (*list)[i]);
}

void List__Count(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, PopList(ts, thread)->count); }

// Arguments: value, list.
void List__Contains(ts_Actor* ts, int thread) {
    int value = ts_PopInt(ts, thread);
    ArrayS32* list = PopList(ts, thread);
    int found = 0;
    for (int i = 0; i < list->Count(); i++) {
        if (value == (*list)[i]) {
            found = 1;
            break;
        }
    }
    ts_PushInt(ts, thread, found);
}

// Removes the first element with a value. Arguments: value, list. Pushes the index it had, or -1.
void List__Delete(ts_Actor* ts, int thread) {
    S32 value = ts_PopInt(ts, thread);
    int index = -1;
    ArrayS32* list = PopList(ts, thread);
    if (list) {
        for (int i = 0; i < list->Count(); i++) {
            if (value == (*list)[i]) {
                if (list->RemoveAt(i)) index = i;
                break;
            }
        }
    }
    ts_PushInt(ts, thread, index);
}

// Arguments: index, list. Pushes 1 if there was such an element.
void List__DeleteItemNumber(ts_Actor* ts, int thread) {
    int index = ts_PopInt(ts, thread);
    int removed = 0;
    ArrayS32* list = PopList(ts, thread);
    if (list && index >= 0 && index < list->count) {
        RemoveElements(*list, index);
        removed = 1;
    }
    ts_PushInt(ts, thread, removed);
}

void List__Destroy(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    if (!list) return;
    list->Clear();
    delete list;
}

// Arguments: list, index.
void List__Get(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    int index = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, (*list)[index]);
}

// Arguments: list, index, value.
void List__Set(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    int index = ts_PopInt(ts, thread);
    int value = ts_PopInt(ts, thread);
    (*list)[index] = value;
}

void List__Clear(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    if (list) list->Clear();
}

// Adds the model instances of the level whose names start with a text. Arguments: list, text. Pushes how many there are.
void List__FillWithIntancesFromBaseName(ts_Actor* ts, int thread) {
    int list = ts_PopInt(ts, thread);
    int count = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (name && strcasecmp(name, "")) count = LoadContext__FindInstancesByPrefix(&gDataPath, (Array<GP(Instance)>*)list, name, 0, 0);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, count);
}

// The same for the CSimple actors.
void List__FillWithEnvActorsFromBaseName(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    int count = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (name && strcasecmp(name, "")) count = CActorMgr__FindSimplesByPrefix((Array<CActor*>*)list, name);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, count);
}

// The same for the named points.
void List__FillWithNamedPointsFromBaseName(ts_Actor* ts, int thread) {
    ArrayS32* list = PopList(ts, thread);
    int count = 0;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    if (name && strcasecmp(name, "")) count = NamedPoint__FindAllByPrefix(&gDataPath, (Array<NamedPoint*>*)list, name, 0);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, count);
}

// Copies the position of a named point, if there is one. Arguments: address of the vector to set, named point.
void NamedPoint__Resolve(ts_Actor* ts, int thread) {
    Vec3f* to = (Vec3f*)ts_PopInt(ts, thread);
    const Vec3f* point = (const Vec3f*)ts_PopInt(ts, thread);
    if (point) {
        to->x = point->x;
        to->y = point->y;
        to->z = point->z;
    }
}
}
