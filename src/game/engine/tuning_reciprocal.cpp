// The last of the functions that bind a value of a tuning table to its name (the others are before it in the game).
#include "game/functions.h"
#include "game/variables.h"

extern "C" {
// Binds a float that the .var file gives as its reciprocal (unit "1/real"), such as a mass kept as 1 / mass.
// The default is stored as it is, without the conversion. The limits are not used.
void DynamicBoneChainParams__RegisterRealVariable(TuningTable* table, F32* target, const char* name, float value,
                                                  float min, float max, int changeEvent) {
    *target = value;
    if (table->name) {
        VarRealUnit__CreateWithUnit(gConsole, table->name, name, target, UNIT_INVERSE_REAL, 0, changeEvent, table);
    }
}
}
