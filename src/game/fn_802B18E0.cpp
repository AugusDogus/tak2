extern "C" {
extern char gRenderStateCache[];              // 0x174-byte state
void memset(void*, int, int);
void fn_802BA6FC(void);
void fn_802B2148(void);
void fn_802B1CE8(void);
void RenderState__SetDefaults(void);
}
// Reset: subsystems, clear the 0x174-byte state, then re-initialise.
extern "C" void fn_802B18E0(void)
{
    fn_802BA6FC();
    fn_802B2148();
    memset(gRenderStateCache, 0, 0x174);
    fn_802B1CE8();
    RenderState__SetDefaults();
}
