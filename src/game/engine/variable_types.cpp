// Small functions of the console variable classes: destructors, type names and value addresses, and the unit conversions of
// VarRealUnit.
#define OWNS_801C66FC
#include "game/functions.h"
#include "game/variables.h"
#include "game/offset.h"

extern "C" {
extern char lbl_8037AEA8[];                 // vtable of VariableBase
}

// End of every destructor here. They are written out because real ones would put the vtables into this file.
static inline void DestroyVariable(VariableBase* self, int flags)
{
    OFF(void*, self, 4) = lbl_8037AEA8;
    if (flags & 1) Heap_Delete(self);
}

// Conversion of the unit "1/real", in both directions.
extern "C" float VarConvert__Reciprocal(float value) { return 1.0f / value; }

// ~VariableBase
extern "C" void VariableBase__dtor(VariableBase* self, int flags) { DestroyVariable(self, flags); }

void VariableBase::PostChangeEvent() {}

// ~Variable
extern "C" void Variable__dtor(Variable* self, int flags) { DestroyVariable(self, flags); }

const char* Variable::GetName() { return name; }

const char* VarRealUnit::GetTypeName() { return unitName; }

void* VarRealUnit::GetTarget() { return target; }

// ~VarInteger
extern "C" void VarInteger__dtor(VarInteger* self, int flags) { DestroyVariable(self, flags); }

// ~VarInt
extern "C" void VarInt__dtor(VarInt* self, int flags) { DestroyVariable(self, flags); }

const char* VarInt::GetTypeName() { return isUnsigned ? "uint" : "int"; }

void* VarInt::GetTarget() { return target; }

// ~VarInt32
extern "C" void VarInt32__dtor(VarInt32* self, int flags) { DestroyVariable(self, flags); }

const char* VarInt32::GetTypeName() { return isUnsigned ? "uint32" : "int32"; }

void* VarInt32::GetTarget() { return target; }

// ~VarInt16
extern "C" void VarInt16__dtor(VarInt16* self, int flags) { DestroyVariable(self, flags); }

const char* VarInt16::GetTypeName() { return isUnsigned ? "uint16" : "int16"; }

void* VarInt16::GetTarget() { return target; }

// ~VarInt8
extern "C" void VarInt8__dtor(VarInt8* self, int flags) { DestroyVariable(self, flags); }

const char* VarInt8::GetTypeName() { return isUnsigned ? "uint8" : "int8"; }

void* VarInt8::GetTarget() { return target; }

// ~VarString
extern "C" void VarString__dtor(VarString* self, int flags) { DestroyVariable(self, flags); }

const char* VarString::GetTypeName() { return "string"; }

void* VarString::GetTarget() { return target; }

// ~VarBool
extern "C" void VarBool__dtor(VarBool* self, int flags) { DestroyVariable(self, flags); }

const char* VarBool::GetTypeName() { return "bool"; }

void* VarBool::GetTarget() { return target; }

// ~VarToggle
extern "C" void VarToggle__dtor(VarToggle* self, int flags) { DestroyVariable(self, flags); }

const char* VarToggle::GetTypeName() { return "toggle"; }

// ~VarReal
extern "C" void VarReal__dtor(VarReal* self, int flags) { DestroyVariable(self, flags); }

void* VarReal::GetTarget() { return target; }

// ~VarVector
extern "C" void VarVector__dtor(VarVector* self, int flags) { DestroyVariable(self, flags); }

const char* VarVector::GetTypeName() { return normalize ? "unit vector" : "vector"; }

void* VarVector::GetTarget() { return target; }

// ~VarMatrix4
extern "C" void VarMatrix4__dtor(VarMatrix4* self, int flags) { DestroyVariable(self, flags); }

const char* VarMatrix4::GetTypeName() { return "4x4 matrix"; }

void* VarMatrix4::GetTarget() { return target; }

// ~VarMatrix3
extern "C" void VarMatrix3__dtor(VarMatrix3* self, int flags) { DestroyVariable(self, flags); }

const char* VarMatrix3::GetTypeName() { return "3x3 matrix"; }

void* VarMatrix3::GetTarget() { return target; }

// Conversion of the unit "real", in both directions.
extern "C" float VarConvert__Identity(float value) { return value; }

// Conversions with a scale (VarRealUnit::scale, the bits of a float).

// From the text to the value.
extern "C" float VarConvert__Multiply(int scale, float value) { return value * *(float*)&scale; }

// From the value to the text.
extern "C" float VarConvert__Divide(int scale, float value) { return value / *(float*)&scale; }

// For a value that is kept as the reciprocal, in both directions.
extern "C" float VarConvert__ScaledReciprocal(int scale, float value) { return 1.0f / (value * *(float*)&scale); }
