extern "C" void GXSetGPMetric(int, int);
// GX write-gather pipe.
// GX write-gather pipe at 0xCC008000 (hardware register block at 0xCC000000).
struct HW { char pad[0x8000]; union { unsigned char u8; unsigned short u16; unsigned u32; } fifo; };
#define GX_U8(x) (((volatile HW*)0xcc000000)->fifo.u8 = (x))
#define GX_U16(x) (((volatile HW*)0xcc000000)->fifo.u16 = (x))
#define GX_U32(x) (((volatile HW*)0xcc000000)->fifo.u32 = (x))
// Enable/disable the extra texture stage: BP/XF register writes straight into the GX FIFO.
extern "C" void DEMOSetGPHangMetric(int on)
{
    if (on) {
        GXSetGPMetric(0x23, 0x16);
        GX_U8(0x61);
        GX_U32(0x2402c004);
        GX_U8(0x61);
        GX_U32(0x23000020);
        GX_U8(0x10);
        GX_U16(0);
        GX_U16(0x1006);
        GX_U32(0x84400);
    } else {
        GX_U8(0x61);
        GX_U32(0x24000000);
        GX_U8(0x61);
        GX_U32(0x23000000);
        GX_U8(0x10);
        GX_U16(0);
        GX_U16(0x1006);
        GX_U32(0);
    }
}
