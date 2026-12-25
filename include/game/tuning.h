#ifndef GAME_TUNING_H
#define GAME_TUNING_H
// Tuning tables of the game. The class names are descriptive, the fields have the names used in the files.
#include "game/check.h"
#include "game/devices.h"
#include "game/effect.h"
#include "game/functions.h"
#include "game/variables.h"

// A table with the values of type T, which has a specialisation of Register. FindByName takes a table of the same name and size.
template <class T> class TuningTableOf : public TuningTable {
public:
    T values;                 // 0x24

    virtual void HandleEvent(int id, void* data, CActor* sender) {}
    virtual void Register();
    virtual int GetDataSize() { return sizeof(T); }
};

// The values of the tuning table of a name, loaded from its .var file when it is first asked for.
template <class T> static inline T& GetTuningValues(TuningTableList* tables, const char* name, const char* extension) {
    TuningTableOf<T>* table = (TuningTableOf<T>*)TuningTableList__FindByName(tables, name, sizeof(T));
    if (!table) {
        table = new TuningTableOf<T>;
        TuningTable__Load(table, name, extension);
        TuningTableList__Add(tables, table);
    }
    return table->values;
}

#endif
