#include "port/types.h"
struct Cal { S32 sec, min, hour, mday, mon, year, wday, yday, msec, usec; };
struct Date { S32 year, mon, day, hour, min, sec, a, b; };
extern "C" long long OSGetTime(void);
extern "C" void fn_8019DA70(long long, Cal*);
extern "C" Date fn_801ACD7C(void) { Cal c; fn_8019DA70(OSGetTime(), &c); Date d; d.year = c.year; d.mon = c.mon + 1; d.day = c.mday; d.hour = c.hour; d.min = c.min; d.sec = c.sec; d.a = 0; d.b = 1; return d; }
