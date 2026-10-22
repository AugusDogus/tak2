extern "C" {
extern char lbl_8034E408[];
extern char lbl_8034E460[];
extern char lbl_8034E498[];
extern char lbl_8034E508[];
}

// Message text for a result code.
extern "C" char* fn_8004F378(unsigned int code) {
    switch (code) {
    case 0xd: return lbl_8034E408;
    case 0xe:
    case 0xf: return lbl_8034E460;
    case 0x10: return lbl_8034E498;
    default: return lbl_8034E508;
    }
}
