extern "C" {
extern int gLevelDbl[];

void fn_801C07C0(int, float, float);
void fn_801C0790(int);
int Sound__RegisterEnvSoundTables(int);
int fn_801C093C(void);
}
// Per-channel sound volumes, then the sound system start-up (TU literals; Equivalent because lbl_803521BC carries trailing dead data, so the pool cannot be owned).
extern "C" void fn_8006D308(void)
{
    fn_801C07C0(0, 0.5f, 1.0f);
    fn_801C07C0(1, 0.75f, 1.0f);
    fn_801C07C0(2, 0.5f, 1.0f);
    fn_801C07C0(3, 0.75f, 1.0f);
    fn_801C07C0(4, 0.5f, 1.0f);
    fn_801C07C0(5, 0.5f, 1.0f);
    fn_801C07C0(6, 0.4f, 1.0f);
    fn_801C07C0(7, 0.4f, 1.0f);
    fn_801C07C0(8, 0.5f, 1.0f);
    fn_801C07C0(9, 0.5f, 1.0f);
    fn_801C07C0(10, 0.5f, 1.0f);
    fn_801C07C0(11, 0.5f, 1.0f);
    fn_801C07C0(12, 0.9f, 1.0f);
    fn_801C07C0(13, 0.9f, 1.0f);
    fn_801C07C0(14, 0.5f, 1.0f);
    fn_801C07C0(15, 0.5f, 1.0f);
    fn_801C07C0(16, 1.0f, 1.0f);
    fn_801C07C0(17, 1.0f, 1.0f);
    fn_801C07C0(18, 1.0f, 1.0f);
    fn_801C07C0(19, 0.9f, 1.0f);
    fn_801C07C0(19, 1.0f, 1.0f);
    fn_801C0790(1);
    Sound__RegisterEnvSoundTables(gLevelDbl[0]);
    fn_801C093C();
}
