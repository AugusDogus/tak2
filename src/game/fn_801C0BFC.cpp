extern "C" { extern float lbl_8037A2A4[]; extern float lbl_8037A2A8[]; int Sound__Play3DWithSourceAndVolumePitch(void*, int, float, float, int); }
extern "C" int Sfx_Play3DAtPos(void* a, int pa4, int pa5) { Sound__Play3DWithSourceAndVolumePitch(a, pa4, lbl_8037A2A4[0], lbl_8037A2A8[0], pa5); }
