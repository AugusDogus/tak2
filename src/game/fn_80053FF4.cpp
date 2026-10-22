extern "C" {
extern char* lbl_80404EF0;              // records (0x224 bytes each)
void fn_8005403C(char*);
}

// Run fn_8005403C on all four records.
extern "C" void fn_80053FF4(void) {
    for (unsigned int i = 0; i < 4; i++) fn_8005403C(lbl_80404EF0 + i * 0x224);
}
