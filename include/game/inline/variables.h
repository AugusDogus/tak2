#ifndef GAME_INLINE_VARIABLES_H
#define GAME_INLINE_VARIABLES_H
// Members of the classes of the console variables, with the names of their types. The unit console has the copies.
#include "game/variables.h"

inline VariableBase::~VariableBase() {}
inline void VariableBase::PostChangeEvent() {}

inline Variable::~Variable() {}
inline const char* Variable::GetName() { return name; }
inline const char* VarRealUnit::GetTypeName() { return unitName; }
inline void* VarRealUnit::GetTarget() { return target; }

inline VarInteger::~VarInteger() {}

inline VarInt::~VarInt() {}
inline const char* VarInt::GetTypeName() { return isUnsigned ? "uint" : "int"; }
inline void* VarInt::GetTarget() { return target; }

inline VarInt32::~VarInt32() {}
inline const char* VarInt32::GetTypeName() { return isUnsigned ? "uint32" : "int32"; }
inline void* VarInt32::GetTarget() { return target; }

inline VarInt16::~VarInt16() {}
inline const char* VarInt16::GetTypeName() { return isUnsigned ? "uint16" : "int16"; }
inline void* VarInt16::GetTarget() { return target; }

inline VarInt8::~VarInt8() {}
inline const char* VarInt8::GetTypeName() { return isUnsigned ? "uint8" : "int8"; }
inline void* VarInt8::GetTarget() { return target; }

inline VarString::~VarString() {}
inline const char* VarString::GetTypeName() { return "string"; }
inline void* VarString::GetTarget() { return target; }

inline VarBool::~VarBool() {}
inline const char* VarBool::GetTypeName() { return "bool"; }
inline void* VarBool::GetTarget() { return target; }

inline VarToggle::~VarToggle() {}
inline const char* VarToggle::GetTypeName() { return "toggle"; }

inline VarReal::~VarReal() {}
inline void* VarReal::GetTarget() { return target; }

inline VarVector::~VarVector() {}
inline const char* VarVector::GetTypeName() { return normalize ? "unit vector" : "vector"; }
inline void* VarVector::GetTarget() { return target; }

inline VarMatrix4::~VarMatrix4() {}
inline const char* VarMatrix4::GetTypeName() { return "4x4 matrix"; }
inline void* VarMatrix4::GetTarget() { return target; }

inline VarMatrix3::~VarMatrix3() {}
inline const char* VarMatrix3::GetTypeName() { return "3x3 matrix"; }
inline void* VarMatrix3::GetTarget() { return target; }

#endif
