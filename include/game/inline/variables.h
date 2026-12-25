#ifndef GAME_INLINE_VARIABLES_H
#define GAME_INLINE_VARIABLES_H
// Names of the types of the console variables.
#include "game/variables.h"

inline const char* VarInt::GetTypeName() { return isUnsigned ? "uint" : "int"; }
inline const char* VarInt32::GetTypeName() { return isUnsigned ? "uint32" : "int32"; }
inline const char* VarInt16::GetTypeName() { return isUnsigned ? "uint16" : "int16"; }
inline const char* VarInt8::GetTypeName() { return isUnsigned ? "uint8" : "int8"; }
inline const char* VarString::GetTypeName() { return "string"; }
inline const char* VarBool::GetTypeName() { return "bool"; }
inline const char* VarToggle::GetTypeName() { return "toggle"; }
inline const char* VarVector::GetTypeName() { return normalize ? "unit vector" : "vector"; }
inline const char* VarMatrix4::GetTypeName() { return "4x4 matrix"; }
inline const char* VarMatrix3::GetTypeName() { return "3x3 matrix"; }

#endif
