typedef void (*Hook)(void);
extern "C" Hook gLoadIdleCallback[];
// Call the per-chunk hook when set.
extern "C" void LoadIdleCallback(void)
{
    if (gLoadIdleCallback[0]) gLoadIdleCallback[0]();
}
