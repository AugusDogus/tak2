extern "C" {
extern char* lbl_80404EF0;              // records (0x224 bytes each)
void fn_800540CC(char*);
}

// Run fn_800540CC on all four records.
extern "C" void fn_80054084(void) {
    for (unsigned int i = 0; i < 4; i++) fn_800540CC(lbl_80404EF0 + i * 0x224);
}
