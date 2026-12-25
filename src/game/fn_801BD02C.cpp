extern "C" { extern int* lbl_80405660; float Profiler__ComputeSectionTime(int); }
extern "C" float fn_801BD02C(int i) {
    return Profiler__ComputeSectionTime(lbl_80405660[i]) * 0.009999999776482582f;
}
