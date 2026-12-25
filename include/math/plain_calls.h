// GCC knows sinf, sqrtf, strcpy and others as built-in functions and may merge, reorder or expand their calls.
// A few functions of the game match only if these are ordinary calls. Include this at the start of such a file or
// in front of the functions, and math/plain_calls_end.h behind them: what follows has the built-in functions again.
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
