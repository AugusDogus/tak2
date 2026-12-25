// The variables of the console: each kind reads its value from text and writes it as text.
#define OWNS_801C4748
#include "game/functions.h"
#include "game/events.h"
#include "game/offset.h"
#include "game/variables.h"

// VarRealUnit::toValue and toText when `scaled` is set. The scale is a float, passed as its bits.
typedef float (*VarScaledConvertFn)(int scaleBits, float value);

static const float kRadiansPerDegree = 0.017453292f;

extern "C" {
extern const char _ctype_[];    // character classes of the C library; bit 0: upper case
extern char lbl_803D52E8[0x40]; // text returned by VarReal::GetTypeName
extern char lbl_8037AE18[];     // vtable of VarRealUnit
extern char lbl_8037AEA8[];     // vtable of VariableBase

void VarRealUnit__SetUnitName(VarRealUnit* self, const char* unit);
int VarInt__ParseDigit(VarInteger* self, char c, int hex, int* digit);
}

static inline int ToLower(int c) { return (_ctype_ + 1)[(unsigned)c] & 1 ? c - 'A' + 'a' : c; }

// Sets a bool: text that starts with t, y or 1, and "on", mean true, everything else means false.
static inline void SetBool(VarBool* self, const char* text)
{
    char c = ToLower(*text);
    S32* target = self->target;
    int value = 0;
    if (c == 't' || c == 'y' || c == '1' || !strcasecmp(text, "on")) value = 1;
    *target = value;
}

Variable::Variable(int flags, const char* name, int changeEvent, EventHandler* listener)
{
    this->flags = flags;
    strncpy(this->name, name, sizeof(this->name) - 1);
    this->changeEvent = changeEvent;
    this->name[sizeof(this->name) - 1] = 0;
    this->listener = listener;
}

// The event carries the address of the value.
void Variable::PostChangeEvent()
{
    int id = changeEvent;
    if (id < 0) return;
    CEventDispatcher__Send((char*)&gEvents, id, (int)GetTarget(), 0, listener);
}

VarRealUnit::VarRealUnit(int flags, const char* name, F32* target, const char* unit, void* toValue, void* toText,
                         int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->target = target;
    VarRealUnit__SetUnitName(this, unit);
    scaled = 0;
    this->toValue = toValue;
    this->toText = toText;
}

VarRealUnit::VarRealUnit(int flags, const char* name, F32* target, const char* unit, void* toValue, void* toText, int scale,
                         int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->target = target;
    VarRealUnit__SetUnitName(this, unit);
    scaled = 1;
    this->scale = scale;
    this->toValue = toValue;
    this->toText = toText;
}

extern "C" void VarRealUnit__Destroy(VarRealUnit* self, int flags)
{
    OFF(char*, self, 0x04) = lbl_8037AE18;
    if (self->unitName) delete[] self->unitName;
    OFF(char*, self, 0x04) = lbl_8037AEA8;
    if (flags & 1) operator delete(self);
}

// Keeps a copy of the name of the unit, "real" when none is given.
extern "C" void VarRealUnit__SetUnitName(VarRealUnit* self, const char* unit)
{
    if (unit && *unit) {
        self->unitName = new char[strlen(unit) + 1];
        strcpy(self->unitName, unit);
    } else {
        self->unitName = new char[sizeof("real")];
        strcpy(self->unitName, "real");
    }
}

int VarRealUnit::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    if (scaled) {
        float value = atof(text);
        *target = ((VarScaledConvertFn)toValue)(scale, value);
    } else {
        *target = ((VarConvertFn)toValue)(atof(text));
    }
    return 1;
}

char* VarRealUnit::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    if (scaled) sprintf(out, "%g", ((VarScaledConvertFn)toText)(scale, *target));
    else sprintf(out, "%g", ((VarConvertFn)toText)(*target));
    return out;
}

VarInteger::VarInteger(int flags, const char* name, int isUnsigned, int hex, int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->isUnsigned = isUnsigned;
    this->hex = hex;
}

// Reads an integer: blanks, a sign, then digits, which are hexadecimal after 0x or if the variable says so.
// Returns 0 for text that is not a number and for a minus sign on an unsigned variable.
extern "C" int VarInt__Parse(VarInteger* self, const char* text)
{
    if (!text) return 0;
    const char* s = text;
    while (*s == ' ' || *s == '\t') s++;
    if (!*s) return 0;
    int negative = 0;
    if (*s == '-') {
        if (self->isUnsigned) return 0;
        negative = 1;
        s++;
    } else if (*s == '+') {
        s++;
    }
    int hex = self->hex;
    if (*s == '0') {
        char c = *++s;
        if (!c) return 0;
        if (c == 'x' || c == 'X') {
            hex = 1;
            s++;
        }
    }
    int value = 0;
    int base = 10;
    if (hex) base = 16;
    int digit;
    while (VarInt__ParseDigit(self, *s, hex, &digit)) {
        value = value * base + digit;
        s++;
    }
    if (negative) value = -(value & 0x7FFFFFFF);
    return value;
}

// Value of the digit c; 0 if it is not a digit.
extern "C" int VarInt__ParseDigit(VarInteger* self, char c, int hex, int* digit)
{
    int d = c - '0';
    if ((unsigned char)d <= 9) {
        *digit = d;
        return 1;
    }
    if (hex) {
        if ((unsigned)(c - 'a') <= 5) {
            *digit = c - 'a' + 10;
            return 1;
        }
        if ((unsigned)(c - 'A') <= 5) {
            *digit = c - 'A' + 10;
            return 1;
        }
    }
    return 0;
}

static inline void DivideBy(unsigned& value, unsigned base) { value /= base; }

// Writes an integer the way the variable wants it: signed or not, decimal or 0x and hexadecimal.
// The text is empty if it does not fit into size bytes.
extern "C" void VarInt__Format(VarInteger* self, unsigned value, char* out, int size)
{
    if (!out) return;
    if (size <= 0) return;
    if (size == 1) {
        out[0] = 0;
        return;
    }
    int length = 0;
    if (!self->isUnsigned && (int)value < 0) {
        out[0] = '-';
        length = 1;
        value = -value;
    }
    unsigned base = 10;
    if (self->hex) {
        if (length + 2 >= size) {
            out[0] = 0;
            return;
        }
        out[length++] = '0';
        out[length++] = 'x';
        base = 16;
    }
    length++;
    for (unsigned rest = value; rest >= base; rest /= base) length++;
    if (size <= length) {
        out[0] = 0;
        return;
    }
    out[length] = 0;
    length--;
    do {
        unsigned digit = value % base;
        if (digit <= 9) out[length--] = digit + '0';
        else out[length--] = digit + 'a' - 10;
        DivideBy(value, base);
    } while (value);
}

VarInt::VarInt(int flags, const char* name, S32* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener)
    : VarInteger(flags, name, isUnsigned, hex, changeEvent, listener)
{
    this->target = target;
}

int VarInt::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    *target = VarInt__Parse(this, text);
    return 1;
}

char* VarInt::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    VarInt__Format(this, *target, out, size);
    return out;
}

VarInt32::VarInt32(int flags, const char* name, S32* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener)
    : VarInteger(flags, name, isUnsigned, hex, changeEvent, listener)
{
    this->target = target;
}

int VarInt32::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    *target = VarInt__Parse(this, text);
    return 1;
}

char* VarInt32::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    VarInt__Format(this, *target, out, size);
    return out;
}

// Bug of the original: a negative number keeps the upper half of the 32-bit value, so it becomes 0xFFFF (0 for multiples of 0x8000).
int VarInt16::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    int value = VarInt__Parse(this, text);
    if (isUnsigned) *target = ((U16*)&value)[1];
    else if (value < 0) *target = (unsigned)-(-value & 0x7FFF) >> 16;
    else *target = ((U16*)&value)[1] & 0x7FFF;
    return 1;
}

char* VarInt16::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    VarInt__Format(this, *target, out, size);
    return out;
}

VarInt8::VarInt8(int flags, const char* name, U8* target, int isUnsigned, int hex, int changeEvent, EventHandler* listener)
    : VarInteger(flags, name, isUnsigned, hex, changeEvent, listener)
{
    this->target = target;
}

// The same bug as in VarInt16: a negative number becomes 0xFF (0 for multiples of 0x80).
int VarInt8::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    int value = VarInt__Parse(this, text);
    if (isUnsigned) *target = ((U8*)&value)[3];
    else if (value < 0) *target = (unsigned)-(-value & 0x7F) >> 24;
    else *target = ((U8*)&value)[3] & 0x7F;
    return 1;
}

char* VarInt8::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    VarInt__Format(this, *target, out, size);
    return out;
}

VarString::VarString(int flags, const char* name, char* target, int size, int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->target = target;
    this->size = size;
}

int VarString::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    strncpy(target, text, size);
    target[size - 1] = 0;
    return 1;
}

char* VarString::GetAsString(char* out, int size)
{
    int unreadable = (flags >> 1) & 1;    // VAR_NO_READ
    if (unreadable) return 0;
    strncpy(out, target, size - 1);
    out[size - 1] = unreadable;           // 0
    return out;
}

VarBool::VarBool(int flags, const char* name, S32* target, int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->target = target;
}

int VarBool::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    SetBool(this, text);
    return 1;
}

char* VarBool::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    strcpy(out, *target ? "on" : "off");
    return out;
}

VarToggle::VarToggle(const char* name, S32* target, int changeEvent, EventHandler* listener)
    : VarBool(VAR_QUIET | VAR_COMMAND, name, target, changeEvent, listener)
{
}

// Without a value the variable changes to its other state.
int VarToggle::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    if (!text || !*text) *target ^= 1;
    else SetBool(this, text);
    return 1;
}

// "real", "deg", or "*" and the scale.
const char* VarReal::GetTypeName()
{
    if (scale == 1.0f) return "real";
    if (scale == kRadiansPerDegree) {
        sprintf(lbl_803D52E8, "deg");
        return lbl_803D52E8;
    }
    sprintf(lbl_803D52E8, "*%g", scale);
    return lbl_803D52E8;
}

int VarReal::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    if (scale == 1.0f) *target = atof(text);
    else *target = (float)atof(text) * scale;
    *reciprocal = 1.0f / *target;
    return 1;
}

char* VarReal::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    float value;
    if (scale != 1.0f) value = *target / scale;
    else value = *target;
    sprintf(out, "%g", value);
    return out;
}

VarVector::VarVector(int flags, const char* name, Vec3f* target, int normalize, int changeEvent, EventHandler* listener)
    : Variable(flags, name, changeEvent, listener)
{
    this->target = target;
    this->normalize = normalize;
}

// Three numbers, with or without brackets.
int VarVector::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    Vec3f v;
    if (sscanf(text, " [ %f %f %f ] ", &v.x, &v.y, &v.z) != 3 && sscanf(text, " %f %f %f ", &v.x, &v.y, &v.z) != 3) return 0;
    target->Set(v.x, v.y, v.z);
    if (normalize) {
        Vec3f* t = target;
        float length = t->Length();
        *t *= 1.0f / length;
    }
    return 1;
}

char* VarVector::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    // The same text in both cases, as in the original.
    if (normalize) sprintf(out, "[%g %g %g]", target->x, target->y, target->z);
    else sprintf(out, "[%g %g %g]", target->x, target->y, target->z);
    return out;
}

// Sixteen numbers, with or without brackets around each row.
int VarMatrix4::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    float m[16];
    if (sscanf(text, " [ %f %f %f %f ] [ %f %f %f %f ] [ %f %f %f %f ] [ %f %f %f %f ] ", &m[0], &m[1], &m[2], &m[3], &m[4],
               &m[5], &m[6], &m[7], &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16 ||
        sscanf(text, " %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f ", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6],
               &m[7], &m[8], &m[9], &m[10], &m[11], &m[12], &m[13], &m[14], &m[15]) == 16) {
        target[0] = m[0];
        target[1] = m[1];
        target[2] = m[2];
        target[3] = m[3];
        target[4] = m[4];
        target[5] = m[5];
        target[6] = m[6];
        target[7] = m[7];
        target[8] = m[8];
        target[9] = m[9];
        target[10] = m[10];
        target[11] = m[11];
        target[12] = m[12];
        target[13] = m[13];
        target[14] = m[14];
        target[15] = m[15];
        return 1;
    }
    return 0;
}

// The format has only three places in the first row: the numbers move up by one and the last one is not printed.
char* VarMatrix4::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    float* m = target;
    sprintf(out, "\n\t[%g %g %g]\n\t[%g %g %g %g]\n\t[%g %g %g %g]\n\t[%g %g %g %g]\n", m[0], m[1], m[2], m[3], m[4], m[5],
            m[6], m[7], m[8], m[9], m[10], m[11], m[12], m[13], m[14], m[15]);
    return out;
}

// Nine numbers, with or without brackets around each row.
int VarMatrix3::SetFromString(const char* text)
{
    if (flags & VAR_NO_WRITE) return 0;
    float m[9];
    if (sscanf(text, " [ %f %f %f ] [ %f %f %f ] [ %f %f %f ] ", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7],
               &m[8]) == 9 ||
        sscanf(text, " %f %f %f %f %f %f %f %f %f ", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5], &m[6], &m[7], &m[8]) == 9) {
        target[0] = m[0];
        target[1] = m[1];
        target[2] = m[2];
        target[3] = m[3];
        target[4] = m[4];
        target[5] = m[5];
        target[6] = m[6];
        target[7] = m[7];
        target[8] = m[8];
        return 1;
    }
    return 0;
}

char* VarMatrix3::GetAsString(char* out, int size)
{
    if (flags & VAR_NO_READ) return 0;
    float* m = target;
    sprintf(out, "\n\t[%g %g %g]\n\t[%g %g %g]\n\t[%g %g %g]\n", m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8]);
    return out;
}
