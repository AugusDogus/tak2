// Setters and getters of the text style of a TextItem.
#include "game/functions.h"
#include "game/text.h"

void TextItem::SetLineHeight(float h) { lineHeight = h; }

// The height of the text if no line height is set.
float TextItem::GetLineHeight() { return lineHeight > 0.0f ? lineHeight : GetTextHeight(); }

void TextItem::SetSpacing(float s) { spacing = s + 1.0f; }

void TextItem::SetCellWidth(float w) { cellWidth = w; }

void TextItem::SetLineGap(float g) { lineGap = g; }

float TextItem::GetLineGap() { return lineGap; }

// Returns the stored value, which is 1 more than the one given to SetSpacing.
float TextItem::GetSpacing() { return spacing; }

void TextItem::SetWrapWidth(float w) { wrapWidth = w; }

float TextItem::GetWrapWidth() { return wrapWidth; }

void TextItem::SetJustify(float j) { justify = j; }

float TextItem::GetJustify() { return justify; }

void TextItem::SetMaxSize(float w, float h) {
    maxWidth = w;
    maxHeight = h;
}

void TextItem::SetSubdivision(int n) {
    if (n < 1) n = 1;
    if (n > 8) n = 8;
    subdivision = n;
}

// See TextItem__Dropped1: a zero of each of these two is all that is left.
extern "C" int TextItem__Dropped2(TextItem* self) { return self->wrapWidth > 0.0f; }
extern "C" int TextItem__Dropped3(TextItem* self) { return self->cellWidth > 0.0f; }
