#ifndef GAME_TUNING_TABLE_H
#define GAME_TUNING_TABLE_H
#include "port/types.h"
#include "game/check.h"
#include "game/events.h"

// Set of tuning values that a section of a .var file loads (name from the recovered methods).
class TuningTable : public EventHandler {
public:
    GP(char) name;            // 0x1C
    GP(TuningTable) next;     // 0x20

    TuningTable();                                      // 0x801CDA94
    virtual ~TuningTable();                             // slot 0, 0x801CDADC
    virtual void Register() {}                          // slot 2, 0x801D5918: binds each value to its name and default
    virtual int GetDataSize() = 0;                      // slot 3, bytes of values after this base; also tells the kinds apart
};
SIZE_CHECK(TuningTable, 0x24);

// All loaded tuning tables.
struct TuningTableList {
    GP(TuningTable) first;

    TuningTableList();                                  // 0x801CD958
    ~TuningTableList();                                 // 0x801CD964
};

#endif
