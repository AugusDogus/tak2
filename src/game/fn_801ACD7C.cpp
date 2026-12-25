// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    S32 sec;
    S32 min;
    S32 hour;
    S32 mday;
    S32 mon;
    S32 year;
    S32 wday;
    S32 yday;
    S32 msec;
    S32 usec;
} CalendarTime;

typedef struct {
    S32 year;
    S32 month;
    S32 day;
    S32 hour;
    S32 minute;
    S32 second;
    S32 f18;
    S32 f1C;
} DateTime;

long long OSGetTime(void);
void OSTicksToCalendarTime(long long, CalendarTime *);

DateTime *MemoryCard__GetCurrentDateTime(DateTime *out) {
    DateTime dt;
    CalendarTime ct;

    OSTicksToCalendarTime(OSGetTime(), &ct);
    dt.year = ct.year;
    dt.month = ct.mon + 1;
    dt.day = ct.mday;
    dt.f18 = 0;
    dt.hour = ct.hour;
    dt.minute = ct.min;
    dt.second = ct.sec;
    dt.f1C = 1;
    *out = dt;
    return out;
}
}
