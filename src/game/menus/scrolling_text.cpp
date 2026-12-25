// ScrollingText: a column of text lines that scrolls when it is higher than its parent.
#define OWNS_802D8A88
#include "game/functions.h"
#include "game/engine.h"
#include "game/text.h"

// Values of ScrollingText::mode
enum ScrollMode {
    kScrollIfTooLong = 0,
    kScrollAlways = 1,
    kScrollSideways = 2     // only the first line, to the left
};

ScrollingText::~ScrollingText() { delete[] lines; }

// Advances the scroll offset and places the lines; those above or below the parent are hidden.
void ScrollingText::Draw() {
    MenuItem::Draw();
    if (!props.visible) return;
    float height = parent->GetHeight();
    float fitting = height / lineHeight;
    // Sets the height that the parent already has.
    if (fitting > (float)lineCount) parent->SetHeight(fitting * lineHeight);
    float offset;
    if (fitting < (float)lineCount || mode > kScrollIfTooLong) {
        float dt = (float)gTime.delta * 0.001f;
        offset = speed * dt + scroll;
    } else {
        offset = 0.0f;
    }
    scroll = offset;
    if (mode == kScrollSideways) {
        F32 x, y;
        lines->GetPos(&x, &y);
        float newX = x - scroll;
        lines->SetPos(newX, 0.0f);
        return;
    }
    for (int i = 0; i < lineCount; i++) {
        float y = lineHeight * (float)i - scroll;
        if (y < 0.0f || y > height) lines[i].HideSelf();
        else lines[i].SetPos(0.0f, y);
    }
}

void ScrollingText::SetFont(Font* font, float height, float spacing) {
    this->font = font;
    if (!font) this->font = (Font*)DefaultFont__Get();
    SetLineHeight(height);
    SetSpacing(spacing);
}

void ScrollingText::SetLineHeight(float h) { lineHeight = h; }

void ScrollingText::SetSpacing(float s) { spacing = s + 1.0f; }

// The members from 0x1C0 on have the order of those of TextItem from cellWidth on, and so have their setters.

// Cell width
void ScrollingText::ScrollingText_v104(float v) { unk_1C0 = v; }

// Line gap
void ScrollingText::ScrollingText_v105(float v) { unk_1C8 = v; }

// Justification
void ScrollingText::ScrollingText_v106(float v) { unk_1C4 = v; }

// Wrap width
void ScrollingText::ScrollingText_v107(float v) { unk_1CC = v; }

// Largest width and height
void ScrollingText::ScrollingText_v108(float a, float b) {
    unk_1D0[0] = a;
    unk_1D0[1] = b;
}

// Indent
void ScrollingText::ScrollingText_v109(float v) { unk_1D8 = v; }

// Gives the lines the layer n + 1. The layer of the item itself does not change.
void ScrollingText::SetLayer(int n) {
    for (int i = 0; i < lineCount; i++) lines[i].SetLayer(n + 1);
}

// Colours the lines, not the item itself.
void ScrollingText::SetColor(float r, float g, float b, float a) {
    for (int i = 0; i < lineCount; i++) lines[i].SetColor(r, g, b, a);
}
