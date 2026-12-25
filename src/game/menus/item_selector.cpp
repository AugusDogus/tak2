// ItemSelector, first part: a window with a row or column of entries. Construction, drawing and the reaction to buttons.
#define OWNS_802CBAA0
#include "game/functions.h"
#include "game/menu.h"

ItemSelector::ItemSelector() {
    frame.SetParent(&root);
    frame.AddChild(&backFrame);
    frame.AddChild(&unk_5C90);
    frame.AddChild(&unk_636C);
    unk_5C90.AddChild(&unk_5E2C);
    root.EnsureAnimSet(0);
    horizontal = 0;
    isOpen = 0;
    callback = 0;
}

ItemSelector::~ItemSelector() {}

// The images of the front frame are 9 after those of the back frame. Always returns 1.
int ItemSelector::Init(int horizontal, void* textures, int image) {
    backFrame.Init(textures, image, 0, 1, 1);
    frame.Init(textures, image + 9, 0, 1, 1);
    this->horizontal = horizontal;
    return 1;
}

void ItemSelector::SetTexture(int, void* textures, int image) {
    backFrame.Init(textures, image, 0, 1, 1);
    frame.Init(textures, image + 9, 0, 1, 1);
}

// Spreads the entries evenly over the height of the frame, below the title bar, and draws the window.
void ItemSelector::Draw() {
    float width = frame.GetWidth();
    backFrame.SetSize(width, frame.GetHeight());
    backFrame.HideBack();
    frame.GetBorderWidth();
    frame.GetBorderHeight();
    float titleHeight = frame.GetTitleBarHeight();
    frame.GetWidth();
    float height = frame.GetHeight() - titleHeight * 0.66f - titleHeight;
    int count = GetChildCount();
    float step = height / (float)count;
    float lineHeight = step;
    lineHeight *= 1.2f;
    float top = step * 0.5f + titleHeight;
    if (lineHeight < 35.0f) lineHeight = 35.0f;
    if (lineHeight > frame.title.GetLineHeight() * 0.75f) lineHeight = frame.title.GetLineHeight() * 0.75f;
    ItemSelectorEntry* entry = (ItemSelectorEntry*)GetFirstChild();
    for (int i = 0; i < count; i++) {
        entry->text.SetLineHeight(lineHeight);
        entry->text.SetPivot(0.5f, 0.5f);
        entry->text.SetPos(frame.GetWidth() * 0.5f, step * (float)i + top);
        entry = (ItemSelectorEntry*)entry->GetNext();
    }
    root.Draw();
}

void ItemSelector::SetPos(float x, float y) { root.SetPos(x, y); }

void ItemSelector::SetPivot(float x, float y) { frame.SetPivot(x, y); }

void ItemSelector::SetScale(float x, float y) { frame.SetScale(x, y); }

void ItemSelector::SetSize(float w, float h) { frame.SetSize(w, h); }

void ItemSelector::OnUp() {
    if (!horizontal) SelectPrev();
}

void ItemSelector::OnDown() {
    if (!horizontal) SelectNext();
}

void ItemSelector::OnLeft() {
    if (horizontal == 1) SelectPrev();
}

void ItemSelector::OnRight() {
    if (horizontal == 1) SelectNext();
}

void ItemSelector::OnSelect() {
    if (callback) CallFunctionWithArg((void*)callback, selectedId);
}
