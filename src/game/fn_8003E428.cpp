extern "C" {
void fn_802D979C(void*);
void fn_802D2A60(void*);                // draw
}

// Draw the menu screen: base, list, and the layer at +0x1b8.
extern "C" void fn_8003E428(char* s) {
    fn_802D979C(s);
    fn_802D2A60(s + 0x10);
    fn_802D2A60(s + 0x1b8);
}
