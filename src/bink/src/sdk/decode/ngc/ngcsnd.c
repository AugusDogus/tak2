// Adapted from mitsevox/n100f (Scooby-Doo! Night of 100 Frights decompilation), CC0-1.0.
// That game has an older sound driver; the functions without a counterpart there were matched to this game's code.
#include "ngcsdk.h"
#include "binkngc.h"
#include "binksnd.h"
#include "radmem.h"

typedef struct NGCSND {
    S32 volume;
    S32 left;
    S32 right;
    ARQRequest tasks[2];
    volatile S32 dmabusy;
    AXVPB* voices[2];
    U32 aram[2];
    U32 shift;
    U32 bufsize;
    U32 minsize;
    U8* buf;
    U8* buf2;
    U8* lockbuf;
    U32 writepos;
    volatile U32 dmapos;
    volatile S32 status;
    S32 paused;
    U32 buffered;
    U32 prime;
    U32 dmasize;
    U32 playpos;
    U32 lowwater;
    U32 lasttime;
    U32 timeout;
} NGCSND;

// The start of the handle that binkread.c owns.
struct Bink {
    U32 width;
    U32 height;
    U32 frames;
    U32 frame_num;
    U32 last_frame_num;
    U32 frame_rate;
    U32 frame_rate_div;
};

#define P ((NGCSND*)snd->priv)

static BINKSNDMEM audiomem = { 0, 0 };

static void MyAXSetVoiceState(NGCSND* p, U16 state)
{
    if (p->voices[0])
        AXSetVoiceState(p->voices[0], state);
    if (p->voices[1])
        AXSetVoiceState(p->voices[1], state);
}

static U32 get_play_pos(NGCSND* p)
{
    return (*(U32*)&p->voices[0]->pb.addr.currentAddressHi << p->shift) - p->aram[0];
}

static void MyAXSetVoiceAddr(NGCSND* p, S32 bits, S32 restart)
{
    AXPBADDR addr;
    U32 start;
    U32 end;
    U32 cur;

    addr.loopFlag = 1;
    addr.format = (bits == 16) ? 10 : 25;

    start = p->aram[0] >> p->shift;
    end = ((p->aram[0] + p->bufsize) >> p->shift) - 1;
    cur = restart ? start : *(U32*)&p->voices[0]->pb.addr.currentAddressHi;
    addr.loopAddressHi = start >> 16;
    addr.loopAddressLo = start;
    addr.endAddressHi = end >> 16;
    addr.endAddressLo = end;
    addr.currentAddressHi = cur >> 16;
    addr.currentAddressLo = cur;
    AXSetVoiceAddr(p->voices[0], &addr);

    if (p->voices[1])
    {
        start = p->aram[1] >> p->shift;
        end = ((p->aram[1] + p->bufsize) >> p->shift) - 1;
        cur = restart ? start : *(U32*)&p->voices[1]->pb.addr.currentAddressHi;
        addr.loopAddressHi = start >> 16;
        addr.loopAddressLo = start;
        addr.endAddressHi = end >> 16;
        addr.endAddressLo = end;
        addr.currentAddressHi = cur >> 16;
        addr.currentAddressLo = cur;
        AXSetVoiceAddr(p->voices[1], &addr);
    }
}

static void SetStreamVolumePan(AXVPB* v, S32 volume, S32 left, S32 right)
{
    AXPBMIX* mix = &v->pb.mix;

    memset(mix, 0, sizeof(*mix));
    mix->vL = left;
    mix->vR = right;
    v->pb.ve.currentVolume = volume;
    v->pb.ve.currentDelta = 0;
    v->pb.mixerCtrl = 3;
    v->sync |= AX_SYNC_FLAG_COPYVOL | AX_SYNC_FLAG_COPYAXPBMIX | AX_SYNC_FLAG_COPYMXRCTRL;
}

static void NGC_SoundVolume(BinkSnd* snd)
{
    if (P->voices[0])
        SetStreamVolumePan(P->voices[0], P->volume, P->left, (snd->chans == 1) ? P->right : 0);
    if (P->voices[1])
        SetStreamVolumePan(P->voices[1], P->volume, 0, P->right);
}

static S32 NGC_SoundInit(BinkSnd* snd, U32 frames, U32 framerate, U32 frameratediv)
{
    U32 i;
    U32 rate;
    AXPBADPCM adpcm;

    if (audiomem.alloc == 0)
        return 0;

    P->timeout = 720;
    P->status = 0;

    rate = (snd->freq * snd->bits) >> 3;
    P->minsize = ((rate / 20) + 63) & ~63;
    P->bufsize = P->minsize * 16;
    P->prime = P->minsize * 12;
    P->dmasize = P->minsize * 12;
    P->lowwater = P->bufsize * 90 / 100;

    if (framerate && frameratediv)
    {
        U32 total = (F64)frames * (F64)frameratediv * (F64)rate / (F64)framerate;

        if (total < P->prime)
            P->prime = total;
    }

    snd->best_size = P->minsize * snd->chans;
    if (snd->bits != 16)
        snd->best_size *= 2;
    snd->size_mask = -(snd->chans * 32);

    P->buf = radmalloc((P->bufsize + P->minsize) * snd->chans);
    if (P->buf == 0)
        return 0;
    P->lockbuf = P->buf + P->bufsize;

    P->aram[0] = audiomem.alloc(P->bufsize * snd->chans);
    if (P->aram[0] == 0)
    {
        radfree(P->buf);
        return 0;
    }

    if (snd->chans > 1)
    {
        P->buf2 = P->lockbuf + P->minsize * snd->chans;
        P->aram[1] = P->aram[0] + P->bufsize;
    }

    P->shift = (snd->bits == 16);
    P->buffered = 0;
    P->writepos = 0;
    P->dmapos = 0;

    memset(&adpcm, 0, sizeof(adpcm));
    adpcm.gain = (snd->bits == 16) ? 0x800 : 0x100;

    for (i = 0; i < snd->chans; i++)
    {
        P->voices[i] = AXAcquireVoice(31, 0, 0);
        if (P->voices[i] == 0)
        {
            radfree(P->buf);
            audiomem.free(P->aram[0]);
            return 0;
        }
    }

    MyAXSetVoiceAddr(P, snd->bits, 1);

    for (i = 0; i < snd->chans; i++)
    {
        AXPBSRC src;

        src.ratioHi = 1;
        src.ratioLo = 0;
        src.currentAddressFrac = 0;
        src.last_samples[0] = 0;
        src.last_samples[1] = 0;
        src.last_samples[2] = 0;
        src.last_samples[3] = 0;
        AXSetVoiceSrcType(P->voices[i], 1);
        AXSetVoiceSrc(P->voices[i], &src);
        AXSetVoiceSrcRatio(P->voices[i], (F32)(snd->freq / (96086.0 / 3.0)));
        AXSetVoiceAdpcm(P->voices[i], &adpcm);
    }

    NGC_SoundVolume(snd);
    return 1;
}

static void NGC_SoundShutdown(BinkSnd* snd)
{
    P->paused = 1;
    MyAXSetVoiceState(P, 0);

    if (P->voices[0])
        AXFreeVoice(P->voices[0]);
    if (P->voices[1])
        AXFreeVoice(P->voices[1]);

    while (P->dmabusy)
        ;

    radfree(P->buf);
    audiomem.free(P->aram[0]);
    memset(P, 0, sizeof(*P));
}

static void ConvDataToStereo8(U32* src, U16* l, U16* r, U32 len)
{
    U32 i;

    for (i = 0; i < len >> 1; i++)
    {
        U32 v = *src++;
        *l++ = ((v >> 16) & 0xFF00) | ((v >> 8) & 0xFF);
        *r++ = ((v >> 8) & 0xFF00) | (v & 0xFF);
    }

    if (len & 1)
    {
        U16 v = *(U16*)src;
        *(U8*)l = v >> 8;
        *(U8*)r = v;
    }
}

static void ConvDataToStereo16(U32* src, U32* l, U32* r, U32 len)
{
    U32 i;

    for (i = 0; i < len >> 2; i++)
    {
        U32 a = src[0];
        U32 b = src[1];
        src += 2;
        *l++ = (b >> 16) | (a & 0xFFFF0000);
        *r++ = (b & 0xFFFF) | (a << 16);
    }

    if (len & 3)
    {
        U32 v = *src;
        *(U16*)l = v >> 16;
        *(U16*)r = v;
    }
}

static U32 NGC_SoundPlay(BinkSnd* snd, U32 len, ARQCallback callback)
{
    len = len / P->minsize * P->minsize;
    if (P->dmapos + len > P->bufsize)
        len = P->bufsize - P->dmapos;

    if (P->voices[1])
        DCFlushRangeNoSync(P->buf2 + P->dmapos, len);
    DCFlushRangeNoSync(P->buf + P->dmapos, len);
    PPCSync();

    if (P->voices[1])
        ARQPostRequest(&P->tasks[1], 0, 0, 1, (U32)(P->buf2 + P->dmapos), P->aram[1] + P->dmapos, len, 0);
    P->tasks[0].owner = (U32)snd;
    ARQPostRequest(&P->tasks[0], (U32)snd, 0, 1, (U32)(P->buf + P->dmapos), P->aram[0] + P->dmapos, len, callback);

    P->dmapos += len;
    if (P->dmapos >= P->bufsize)
        P->dmapos -= P->bufsize;
    return len;
}

static void dmaDone(u32 req)
{
    BinkSnd* snd = (BinkSnd*)((ARQRequest*)req)->owner;

    P->dmabusy = 0;
}

static void startVoices(u32 req)
{
    BinkSnd* snd = (BinkSnd*)((ARQRequest*)req)->owner;

    if (!P->paused && snd->on && P->status)
    {
        P->playpos = get_play_pos(P);
        P->lasttime = RADTimerRead();
        P->status = 2;
        MyAXSetVoiceState(P, 1);
    }
    P->dmabusy = 0;
}

static void NGC_SoundPause(BinkSnd* snd)
{
    MyAXSetVoiceState(P, 0);
}

static void NGC_SoundCheckPlay(BinkSnd* snd)
{
    if (P->buffered >= P->dmasize && !P->paused && !P->dmabusy)
    {
        P->dmabusy = 1;
        if (P->status == 0)
        {
            P->status = 1;
            P->buffered -= NGC_SoundPlay(snd, P->buffered, startVoices);
        }
        else
            P->buffered -= NGC_SoundPlay(snd, P->buffered, dmaDone);
        P->dmasize = P->minsize;
    }
}

static void NGC_SoundResume(BinkSnd* snd)
{
    S32 status = P->status;

    MyAXSetVoiceAddr(P, snd->bits, 0);
    NGC_SoundCheckPlay(snd);
    if (status == 2)
        MyAXSetVoiceState(P, 1);
}

static S32 Ready(BinkSnd* snd)
{
    U32 pos;
    U32 now;
    U32 avail;

    if (P->paused || !snd->on || !P->voices[0])
        return 0;
    if (P->status == 1)
        return 0;
    if (P->status == 0)
        return P->buffered < P->prime;

    NGC_SoundCheckPlay(snd);
    pos = get_play_pos(P);
    P->playpos = pos;
    now = RADTimerRead();
    if (now - P->lasttime >= P->timeout)
    {
        P->lasttime = now;
        goto starved;
    }
    P->lasttime = now;

    if (pos < P->writepos)
        avail = pos + P->bufsize - P->writepos;
    else
        avail = pos - P->writepos;
    if (avail < 1024)
        avail = 0;
    else
        avail = (avail - 1024) & ~3;

    if (avail >= P->lowwater)
    {
        U32 end;

starved:
        snd->starved = 1;
        P->writepos = (pos / P->minsize + 1) * P->minsize;
        if (P->writepos >= P->bufsize)
            P->writepos -= P->bufsize;
        P->dmapos = P->writepos;
        P->buffered = P->minsize;

        end = P->writepos + P->minsize;
        if (end >= P->bufsize)
        {
            memset(P->buf + P->writepos, 0, P->bufsize - P->writepos);
            memset(P->buf, 0, end - P->bufsize);
            if (P->voices[1])
            {
                memset(P->buf2 + P->writepos, 0, P->bufsize - P->writepos);
                memset(P->buf2, 0, end - P->bufsize);
            }
            P->writepos = end - P->bufsize;
        }
        else
        {
            memset(P->buf + P->writepos, 0, P->minsize);
            if (P->voices[1])
                memset(P->buf2 + P->writepos, 0, P->minsize);
            P->writepos = end;
        }
        return 1;
    }

    if (avail >= P->minsize && P->buffered < P->prime)
        return 1;
    return 0;
}

static S32 Lock(BinkSnd* snd, U8** addr, U32* len)
{
    *addr = P->lockbuf;
    *len = P->minsize * snd->chans;
    return 1;
}

static S32 Unlock_mono(BinkSnd* snd, U32 len)
{
    U32 end = P->writepos + len;

    if (end >= P->bufsize)
    {
        memcpy(P->buf + P->writepos, P->lockbuf, P->bufsize - P->writepos);
        memcpy(P->buf, P->lockbuf + P->bufsize - P->writepos, end - P->bufsize);
        P->writepos = end - P->bufsize;
    }
    else
    {
        memcpy(P->buf + P->writepos, P->lockbuf, len);
        P->writepos = end;
    }

    P->buffered += len;
    NGC_SoundCheckPlay(snd);
    return 1;
}

static S32 Unlock_stereo16(BinkSnd* snd, U32 len)
{
    U32 end;

    len >>= 1;
    end = P->writepos + len;
    if (end >= P->bufsize)
    {
        ConvDataToStereo16((U32*)P->lockbuf, (U32*)(P->buf + P->writepos), (U32*)(P->buf2 + P->writepos),
                           P->bufsize - P->writepos);
        ConvDataToStereo16((U32*)(P->lockbuf + (P->bufsize - P->writepos) * 2), (U32*)P->buf, (U32*)P->buf2,
                           end - P->bufsize);
        P->writepos = end - P->bufsize;
    }
    else
    {
        ConvDataToStereo16((U32*)P->lockbuf, (U32*)(P->buf + P->writepos), (U32*)(P->buf2 + P->writepos), len);
        P->writepos = end;
    }

    P->buffered += len;
    NGC_SoundCheckPlay(snd);
    return 1;
}

static S32 Unlock_stereo8(BinkSnd* snd, U32 len)
{
    U32 end;

    len >>= 1;
    end = P->writepos + len;
    if (end >= P->bufsize)
    {
        ConvDataToStereo8((U32*)P->lockbuf, (U16*)(P->buf + P->writepos), (U16*)(P->buf2 + P->writepos),
                          P->bufsize - P->writepos);
        ConvDataToStereo8((U32*)(P->lockbuf + (P->bufsize - P->writepos) * 2), (U16*)P->buf, (U16*)P->buf2,
                          end - P->bufsize);
        P->writepos = end - P->bufsize;
    }
    else
    {
        ConvDataToStereo8((U32*)P->lockbuf, (U16*)(P->buf + P->writepos), (U16*)(P->buf2 + P->writepos), len);
        P->writepos = end;
    }

    P->buffered += len;
    NGC_SoundCheckPlay(snd);
    return 1;
}

static void Volume(BinkSnd* snd, S32 volume)
{
    if (volume < 0)
        volume = 0;
    if (volume > 32767)
        volume = 32767;
    P->volume = powf(volume, 1.6666666f) * 0.000976582368720213;
    NGC_SoundVolume(snd);
}

static void Pan(BinkSnd* snd, S32 pan)
{
    F32 right;

    if (pan < 0)
        pan = 0;
    if (pan > 65536)
        pan = 65536;
    right = (F32)pan * (1.0f / 65536.0f);
    P->left = powf(1.0f - right, 0.3f) * 32768.0f;
    P->right = powf(right, 0.3f) * 32768.0f;
    NGC_SoundVolume(snd);
}

static S32 SetOnOff(BinkSnd* snd, S32 status)
{
    if (status)
    {
        if (snd->on == 0)
        {
            snd->on = 1;
            P->status = 0;
            P->buffered = 0;
            P->writepos = 0;
            P->dmapos = 0;
            P->dmasize = P->prime;
            MyAXSetVoiceAddr(P, snd->bits, 1);
        }
    }
    else if (snd->on == 1)
    {
        MyAXSetVoiceState(P, 0);
        snd->on = 0;
    }
    return snd->on;
}

static S32 Pause(BinkSnd* snd, S32 status)
{
    if (status)
    {
        if (P->paused == 0)
        {
            P->paused = 1;
            NGC_SoundPause(snd);
        }
    }
    else if (P->paused == 1)
    {
        P->paused = 0;
        NGC_SoundResume(snd);
    }
    return P->paused;
}

static void Close(BinkSnd* snd)
{
    NGC_SoundShutdown(snd);
}

static S32 Open(BinkSnd* snd, U32 freq, S32 bits, S32 chans, U32 flags, struct Bink* bink)
{
    memset(snd, 0, sizeof(*snd));
    snd->starved = 0;
    snd->freq = freq;
    snd->bits = bits;
    snd->chans = chans;
    P->volume = 32767;
    P->left = 26616;
    P->right = 26616;
    P->paused = 0;
    snd->on = 1;
    snd->ready = Ready;
    snd->lock = Lock;
    snd->unlock = (snd->chans != 1) ? (snd->bits == 8) ? Unlock_stereo8 : Unlock_stereo16 : Unlock_mono;
    snd->volume = Volume;
    snd->pan = Pan;
    snd->pause = Pause;
    snd->set_onoff = SetOnOff;
    snd->close = Close;

    if (bink)
    {
        if (!NGC_SoundInit(snd, bink->frames, bink->frame_rate, bink->frame_rate_div))
            return 0;
    }
    else
    {
        if (!NGC_SoundInit(snd, 0, 0, 0))
            return 0;
    }
    snd->latency = 0;
    return 1;
}

BinkSndOpen BinkOpenNGCSound(BINKSNDMEM* mem)
{
    if (mem == 0)
    {
        audiomem.alloc = 0;
        audiomem.free = 0;
    }
    else
        audiomem = *mem;
    return Open;
}
