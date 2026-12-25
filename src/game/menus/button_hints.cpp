// Building blocks of the graphical menus: ButtonHint (a picture with a text beside it), ScrollBar, and ButtonHintBar
// (a row of up to 12 button hints).
#include "game/functions.h"
#include "game/menu.h"

// The bits of a float as an integer: a cheap test of its sign and an ordered compare of positive values.
static inline int Bits(float x) {
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}

static inline float MaxPositive(float a, float b) {
    if (Bits(a) < Bits(b)) return b;
    return a;
}

// ---- ButtonHint ----

ButtonHint::ButtonHint() {
    AddChild(&icon);
    AddChild(&label);
    imageOn = 0;
    imageOff = 0;
    hintScale.x = 0.0f;
    hintScale.y = 0.0f;
    labelSide = kLabelRight;
}

void ButtonHint::SetHint(const char* text, void* textures, int imageOn, int imageOff) {
    icon.Init(textures, imageOn, 0, 1, 1);
    label.SetText(text);
    this->imageOn = imageOn;
    this->imageOff = imageOff;
}

// ButtonHint::DrawSelf
extern "C" void ButtonHint__DrawSelf(ButtonHint* self) {
    self->MenuItem::DrawSelf();
    int image = self->imageOn;
    if (!self->on) image = self->imageOff;
    self->icon.SetImage(image, 0, 1, 1);
}

void ButtonHint::TurnOn() { on = 1; }

void ButtonHint::TurnOff() { on = 0; }

void ButtonHint::Toggle() { on = on ^ 1; }

int ButtonHint::IsOn() { return on; }

float ButtonHint::GetWidth() {
    float width = 0.0f;
    if (icon.props.textures) width = icon.props.width;
    if (label.text.EzString_v10() > 0) width += label.GetTextWidth();
    return width;
}

float ButtonHint::GetHeight() {
    float height = 0.0f;
    float textHeight = height;
    if (icon.props.textures) height = icon.props.height;
    if (label.text.EzString_v10() > 0) textHeight = label.GetTextHeight();
    if (Bits(height) < Bits(textHeight)) height = textHeight;
    return height;
}

// Centres the icon and the text in the item. An item without a size gets the size of the two.
void ButtonHint::UpdateSprites() {
    TextBounds bounds;
    label.GetTextBounds(&bounds);
    float textWidth = bounds.width, textHeight = bounds.height;
    float iconWidth = icon.props.width * icon.props.scale.x;
    float iconHeight = icon.props.height * icon.props.scale.y;
    float totalWidth = iconWidth + textWidth;
    float totalHeight = MaxPositive(iconHeight, textHeight);
    if (*(S32*)&props.width == 0) props.width = totalWidth;
    if (*(S32*)&props.height == 0) props.height = totalHeight;
    float x, y;
    float left = props.width * 0.5f - totalWidth * 0.5f;
    float middle = props.height * 0.5f;
    switch (labelSide) {
    case kLabelRight: x = left + iconWidth; y = middle - textHeight * 0.5f; break;
    case kLabelLeft: x = left - textWidth; y = middle - textHeight * 0.5f; break;
    case kLabelRightBottom: x = left + iconWidth; y = middle + iconHeight * 0.5f - textHeight; break;
    case kLabelLeftBottom: x = left - textWidth; y = middle + iconHeight * 0.5f - textHeight; break;
    }
    icon.SetPos(left, middle - iconHeight * 0.5f);
    label.SetPos(x, y);
    MenuItem::UpdateSprites();
}

// ---- ScrollBar ----

ScrollBar::ScrollBar() {
    AddChild(&track);
    AddChild(&topCap);
    AddChild(&bottomCap);
    track.AddChild(&thumb);
    maxValue = 0;
    minValue = 0;
    value = 0;
    pageSize = 1;
}

void ScrollBar::Setup(void* textures, int thumbImage, int topImage, int bottomImage, float x, float y, float w, float h,
                      int trackImage) {
    track.Init(textures, trackImage, 0, 1, 1);
    topCap.Init(textures, topImage, 0, 1, 1);
    bottomCap.Init(textures, bottomImage, 0, 1, 1);
    thumb.Init(textures, thumbImage, 0, 1, 1);
    SetPos(x, y);
    SetSize(w, h);
    Layout();
}

void ScrollBar::SetRange(int minValue, int maxValue) {
    this->minValue = minValue;
    this->maxValue = maxValue;
}

void ScrollBar::SetPageSize(int n) { pageSize = n; }

void ScrollBar::SetValue(int v) {
    int lowest = minValue;
    value = v;
    if (v < lowest) value = lowest;
    if (value > maxValue) value = maxValue;
}

int ScrollBar::GetValue() { return value; }

void ScrollBar::AddValue(int d) { SetValue(GetValue() + d); }

// ScrollBar::DrawSelf
extern "C" void ScrollBar__DrawSelf(ScrollBar* self) {
    self->MenuItem::DrawSelf();
    self->Layout();
}

// The caps are squares as wide as the bar, the track lies between them.
void ScrollBar::Layout() {
    float width = props.width;
    float trackLength = props.height - (width + width);
    float range = maxValue - minValue + pageSize;
    float unit = (trackLength - width * 0.25f) / range;
    float thumbLength = unit * pageSize;
    track.SetSize(width, trackLength);
    track.SetPos(0.0f, width);
    topCap.SetSize(props.width, width);
    topCap.SetPos(0.0f, 0.0f);
    bottomCap.SetSize(props.width, width);
    bottomCap.SetPos(0.0f, props.height - width);
    thumb.SetSize(props.width * 0.75f, thumbLength);
    thumb.SetPos(props.width * 0.125f, unit * (float)value + props.width * 0.125f);
}

// ---- ButtonHintBar ----

ButtonHintBar::ButtonHintBar() {
    stacked = 0;
    for (unsigned i = 0; i < kHints; i++) AddChild(&hints[i]);
}

void ButtonHintBar::SetStacked(int on) { stacked = on; }

void ButtonHintBar::SetHint(U32 i, const char* text, void* textures, int image) {
    if (i < kHints) hints[i].SetHint(text, textures, image, image);
}

void ButtonHintBar::ClearHint(U32 i) {
    if (i >= kHints) return;
    hints[i].Clear();
}

void ButtonHintBar::ClearHints() {
    for (unsigned i = 0; i < kHints; i++) hints[i].Clear();
}

void ButtonHintBar::SetLabel(int i, const char* text) { hints[i].label.SetText(text); }

void ButtonHintBar::SetIcon(U32 i, void* textures, int image) {
    if (i >= kHints) return;
    hints[i].icon.SetTexture(textures, image, 0, 1, 1);
}

void ButtonHintBar::SetIconSize(U32 i, float w, float h) {
    if (i >= kHints) return;
    hints[i].icon.SetSize(w, h);
}

void ButtonHintBar::SetLabelStyles(float height, float spacing, float justify) {
    for (unsigned i = 0; i < kHints; i++) {
        hints[i].label.SetLineHeight(height);
        hints[i].label.SetSpacing(spacing);
        hints[i].label.SetJustify(justify);
    }
}

void ButtonHintBar::SetLabelStyle(int i, float height, float spacing, float justify) {
    hints[i].label.SetLineHeight(height);
    hints[i].label.SetSpacing(spacing);
    hints[i].label.SetJustify(justify);
}

void ButtonHintBar::SetLabelColors(float r, float g, float b, float a) {
    for (unsigned i = 0; i < kHints; i++) hints[i].label.SetColor(r, g, b, a);
}

void ButtonHintBar::SetLabelColor(int i, float r, float g, float b, float a) { hints[i].label.SetColor(r, g, b, a); }

void ButtonHintBar::SetLabelOffset(int i, float x, float y) { hints[i].label.SetOffset(x, y); }

void ButtonHintBar::SetLabelAlpha(int i, float a) { hints[i].label.SetAlpha(a); }

void ButtonHintBar::SetIconAlpha(int i, float a) { hints[i].icon.SetAlpha(a); }

void ButtonHintBar::SetIconColor(int i, float r, float g, float b, float a) { hints[i].icon.SetColor(r, g, b, a); }

void ButtonHintBar::SetHintOffset(int i, float x, float y) { hints[i].SetOffset(x, y); }

void ButtonHintBar::SetHintScale(int i, float x, float y) {
    hints[i].hintScale.x = x;
    hints[i].hintScale.y = y;
}

void ButtonHintBar::SetLabelShadows(int on, int alpha, int x, int y) {
    for (unsigned i = 0; i < kHints; i++) hints[i].label.SetShadow(on, alpha, x, y);
}

// ButtonHintBar::UpdateSprites: spreads the hints that are not empty over the width of the bar, and shrinks them if they
// do not fit. Two hints get a third of the free space before and between them, a single one stands in the middle. A bar
// without a size gets the size of its hints. Stacked hints are only aligned by the justification of their text.
extern "C" void ButtonHintBar__UpdateSprites(ButtonHintBar* self) {
    struct { F32 w, h; } size[ButtonHintBar::kHints];
    float maxHeight = 0.0f;
    float total = 0.0f;
    float fitX = 1.0f;
    float fitY = 1.0f;
    int used = 0;
    unsigned i;
    for (i = 0; i < ButtonHintBar::kHints; i++) {
        size[i].w = self->hints[i].GetWidth() + 6.0f;
        size[i].h = self->hints[i].GetHeight();
        if (Bits(size[i].w) > 0 && Bits(size[i].h) > 0) {
            used++;
            if (!(maxHeight >= size[i].h)) maxHeight = size[i].h;
            total += size[i].w;
        }
    }
    if (Bits(self->props.width) == 0) self->props.width = total;
    if (Bits(self->props.height) == 0) self->props.height = maxHeight;
    if (Bits(self->props.width) < Bits(total)) fitX = self->props.width / total;
    if (Bits(self->props.height) < Bits(maxHeight)) fitY = self->props.height / maxHeight;
    float rest = self->props.width - total;
    float gap = 0.0f;
    if (used > 2 && Bits(rest) > 0) gap = rest / (float)(used - 1);
    float y = self->props.height * 0.5f;
    float x = 0.0f;
    if (used == 2) {
        x = rest * 0.33f;
        gap = x;
    } else if (used == 1) {
        x = rest * 0.5f;
    }
    for (i = 0; i < ButtonHintBar::kHints; i++) {
        float scaleX = self->hints[i].hintScale.x;
        float scaleY = self->hints[i].hintScale.y;
        if (scaleX == 0.0f) scaleX = 1.0f;
        if (scaleY == 0.0f) scaleY = 1.0f;
        if (!self->stacked) {
            if (Bits(size[i].w) > 0 && Bits(size[i].h) > 0) {
                x += size[i].w * 0.5f;
                self->hints[i].SetSize(size[i].w, maxHeight);
                self->hints[i].SetPos(x * fitX, y * fitY);
                self->hints[i].SetScale(fitX * scaleX, fitY * scaleY);
                self->hints[i].SetPivot(0.5f, 0.5f);
                x = x + size[i].w * 0.5f + gap;
            }
        } else {
            self->hints[i].SetSize(size[i].w, maxHeight);
            self->hints[i].SetPos(-0.5f * self->hints[i].GetWidth() * self->hints[i].label.GetJustify(), 0.0f);
            self->hints[i].SetScale(scaleX, scaleY);
            self->hints[i].SetPivot(0.0f, 0.0f);
        }
    }
    self->MenuItem::UpdateSprites();
}
