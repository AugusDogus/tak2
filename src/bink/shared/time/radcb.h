/* Adapted from the n100f decompilation (github.com/mitsevox/n100f, CC0 1.0). */
#ifndef BINK_RADCB_H
#define BINK_RADCB_H

#include "bink_types.h"

/* dolphin/os.h, which this compiler does not accept */
typedef int BOOL;
typedef S64 OSTime;
typedef struct OSContext OSContext;
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);

struct OSAlarm
{
    OSAlarmHandler handler;
    U32 tag;
    OSTime fire;
    OSAlarm* prev;
    OSAlarm* next;
    OSTime period;
    OSTime start;
};

BOOL OSDisableInterrupts(void);
BOOL OSEnableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
OSTime OSGetTime(void);
void OSSetPeriodicAlarm(OSAlarm* alarm, OSTime start, OSTime period, OSAlarmHandler handler);
void OSCancelAlarm(OSAlarm* alarm);
void OSYieldThread(void);

typedef struct RADCB RADCB;
typedef U32 (*RADCBFUNC)(RADCB* cb, U32 ticks);

struct RADCB
{
    RADCB* next;
    RADCB* fire_next;
    U32 result;
    volatile S32 state;
    volatile S32 suspends;
    RADCBFUNC timer;
    RADCBFUNC handler;
};

typedef struct RADCBHANDLER
{
    volatile S32 state;
    volatile S32 suspends;
    OSAlarm alarm;
    RADCB* list;
    U32 ticks;
    S32 count;
    U32 hz;
} RADCBHANDLER;

RADCBHANDLER* RADCB_allocate_handler(S32 hz);
void RADCB_register_callback(RADCBHANDLER* h, RADCB* cb, RADCBFUNC timer, RADCBFUNC handler);
S32 RADCB_unregister_2_callbacks(RADCBHANDLER* h1, RADCB* cb1, RADCBHANDLER* h2, RADCB* cb2, U32 flags);
void RADCB_resume_handler(RADCBHANDLER* h);
S32 RADCB_try_to_suspend_callback(RADCBHANDLER* h, RADCB* cb);
void RADCB_suspend_callback(RADCBHANDLER* h, RADCB* cb);
void RADCB_suspend_2_callbacks(RADCBHANDLER* h1, RADCB* cb1, RADCBHANDLER* h2, RADCB* cb2);
void RADCB_resume_callback(RADCBHANDLER* h, RADCB* cb);
void RADCB_free_handler(RADCBHANDLER* h);
void RADCB_idle_on_callbacks(void);

#endif
