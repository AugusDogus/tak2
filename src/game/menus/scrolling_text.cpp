// ScrollingText: a column of text lines that scrolls when it is higher than its parent.
#include "game/functions.h"
#include "game/engine.h"
#include "game/text.h"

// Values of ScrollingText::mode
enum ScrollMode {
    kScrollIfTooLong = 0,
    kScrollAlways = 1,
    kScrollSideways = 2     // only the first line, to the left
};

// The functions named Dropped are not in the game: its linker dropped what nothing calls, but kept the constants. Their code is a guess.
extern "C" void ScrollingText__Dropped1(ScrollingText* self)
{
    self->scroll = 0.0f;
    self->speed = 30.0f;
    self->wrapWidth = 300.0f;
    self->lineHeight = 24.0f;
}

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

// The second one had a line break, the default line height, the test for a fixed cell width and the spacing of TextItem::Layout.
extern "C" float ScrollingText__Dropped2(ScrollingText* self, const char* text, int glyphWidth)
{
    if (strstr(text, "\n")) return 0.0f;
    float height = self->lineHeight;
    if (height == 0.0f) height = 32.0f;
    if (__builtin_fabsf(self->cellWidth) < 1e-7f) height *= 0.5f;
    return (float)glyphWidth + self->spacing * (1.0f / 48.0f) * height;
}

void ScrollingText::SetFont(Font* font, float height, float spacing) {
    this->font = font;
    if (!font) this->font = DefaultFont__Get();
    SetLineHeight(height);
    SetSpacing(spacing);
}

void ScrollingText::SetLineHeight(float h) { lineHeight = h; }

void ScrollingText::SetSpacing(float s) { spacing = s + 1.0f; }

void ScrollingText::SetCellWidth(float w) { cellWidth = w; }

void ScrollingText::SetLineGap(float g) { lineGap = g; }

void ScrollingText::SetJustify(float j) { justify = j; }

void ScrollingText::SetWrapWidth(float w) { wrapWidth = w; }

void ScrollingText::SetMaxSize(float w, float h) {
    maxWidth = w;
    maxHeight = h;
}

void ScrollingText::SetIndent(float x) { indent = x; }

// Gives the lines the layer n + 1. The layer of the item itself does not change.
void ScrollingText::SetLayer(int n) {
    for (int i = 0; i < lineCount; i++) lines[i].SetLayer(n + 1);
}

// Colours the lines, not the item itself.
void ScrollingText::SetColor(float r, float g, float b, float a) {
    for (int i = 0; i < lineCount; i++) lines[i].SetColor(r, g, b, a);
}
