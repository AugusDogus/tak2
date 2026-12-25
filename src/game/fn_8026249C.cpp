extern "C" {
extern float lbl_804057A0;
extern float lbl_80381BF0[];
extern float lbl_80381BF4[];
extern float lbl_80381BF8[];
}
extern "C" void SoundDriver__SetOutputModeGain(int m)
{
    switch (m) {
    case 0:
        lbl_804057A0 = lbl_80381BF0[0];
        break;
    case 1:
    case 3:
    case 4:
        lbl_804057A0 = lbl_80381BF4[0];
        break;
    case 2:
        lbl_804057A0 = lbl_80381BF8[0];
        break;
    }
}
