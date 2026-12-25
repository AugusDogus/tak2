// GCC knows sinf, sqrtf, strcpy and others as built-in functions and may merge, reorder or expand their calls.
// A few functions of the game match only if these are ordinary calls. Include this first in such a file, and
// math/plain_calls_end.h at its end: the next file of the same unit has the built-in functions again.
#ifndef MATH_PLAIN_CALLS_H
#define MATH_PLAIN_CALLS_H
extern "C" {
float call_sinf(float) asm("sinf");
float call_cosf(float) asm("cosf");
float call_sqrtf(float) asm("sqrtf");
char* call_strcpy(char*, const char*) asm("strcpy");
}
#endif
#define sinf call_sinf
#define cosf call_cosf
#define sqrtf call_sqrtf
#define strcpy call_strcpy
