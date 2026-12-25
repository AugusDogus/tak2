// MenuPanel, the window that the graphical menus are built on: its frame, its title, and how it opens and closes.
#include "game/functions.h"
#include "game/menu.h"

MenuPanel::MenuPanel() {
    AddChild(&frame);
    frame.AddChild(&backFrame);
    EnsureAnimSet(0);
    frame.EnsureAnimSet(0);
    isOpen = 0;
}

MenuPanel::~MenuPanel() {}

// Default look: a white, centred title without a shadow.
void MenuPanel::Reset() {
    MenuItem::Reset();
    frame.Reset();
    backFrame.Reset();
    SetTitleColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetTitleStyle(0.0f, 0.0f, 0.5f);
    SetTitleShadow(0, 0xFF, 2, 2);
}

// Off removes all keys of the frame's animators.
void MenuPanel::SetFrameAnimation(int on, FrameAnimation* animation) {
    if (on) animation->Apply(&frame);
    else frame.anims->ClearAllKeys();
}

// Makes the frame rock by 5 degrees to both sides and pulse, over and over. Off removes all keys of its animators.
void MenuPanel::SetIdleAnimation(int on) {
    if (on) {
        frame.anims->rotation.ClearKeys();
        frame.anims->rotation.SetKey(0.0f, -5.0f);
        frame.anims->rotation.AppendKey(2.0f, 5.0f);
        frame.anims->rotation.AppendKey(4.0f, -5.0f);
        frame.anims->rotation.SetSmooth(1);
        frame.anims->rotation.Restart(1);
        frame.anims->scale.x.ClearKeys();
        frame.anims->scale.x.SetKey(0.0f, 1.0f);
        frame.anims->scale.x.AppendKey(1.0f, 1.1f);
        frame.anims->scale.x.AppendKey(1.0f, 1.0f);
        frame.anims->scale.x.SetSmooth(1);
        frame.anims->scale.x.Restart(1);
        frame.anims->scale.y.ClearKeys();
        frame.anims->scale.y.SetKey(0.0f, 1.0f);
        frame.anims->scale.y.AppendKey(0.6f, 1.0f);
        frame.anims->scale.y.AppendKey(1.0f, 1.1f);
        frame.anims->scale.y.AppendKey(1.0f, 1.0f);
        frame.anims->scale.y.SetLoopStart(0.6f);
        frame.anims->scale.y.SetSmooth(1);
        frame.anims->scale.y.Restart(1);
    } else {
        frame.anims->ClearAllKeys();
    }
}

// Opens the panel in `time` seconds. Mode 0: it grows with a bounce, fades in and turns by 180 degrees.
// Mode 1: it comes in from the left, from two screen widths away, and fades in.
void MenuPanel::Open(float time, int mode) {
    if (!isOpen) {
        isOpen = 1;
        if (!anims) EnsureAnimSet(0);
        switch (mode) {
        case 0: {
            anims->scale.y.ClearKeys();
            anims->scale.y.SetSmooth(1);
            anims->scale.y.SetKey(0.0f, 0.0f);
            float t1 = time * 0.4f;
            anims->scale.y.SetKey(t1, 1.3f);
            float t2 = time * 0.6f;
            anims->scale.y.SetKey(t2, 0.9f);
            float narrow = 0.8f;
            float t3 = time * narrow;
            anims->scale.y.SetKey(t3, 1.05f);
            anims->scale.y.SetKey(time, 1.0f);
            anims->scale.y.Restart(0);
            anims->scale.x.ClearKeys();
            anims->scale.x.SetSmooth(1);
            anims->scale.x.SetKey(0.0f, 0.0f);
            anims->scale.x.SetKey(t1, narrow);
            anims->scale.x.SetKey(t2, 1.1f);
            anims->scale.x.SetKey(t3, 0.95f);
            anims->scale.x.SetKey(time, 1.0f);
            anims->scale.x.Restart(0);
            anims->treeColor.a.ClearKeys();
            anims->treeColor.a.SetKey(0.0f, 0.0f);
            anims->treeColor.a.SetKey(time * 0.2f, 1.0f);
            anims->treeColor.a.Restart(0);
            anims->rotation.ClearKeys();
            anims->rotation.SetSmooth(1);
            anims->rotation.SetKey(0.0f, 180.0f);
            anims->rotation.SetKey(time * 0.5f, 0.0f);
            anims->rotation.Restart(0);
            break;
        }
        case 1:
            anims->offset.x.ClearKeys();
            anims->offset.x.SetKey(0.0f, -GetScreenWidthF() * 2.0f);
            anims->offset.x.SetKey(time, 0.0f);
            anims->offset.x.SetEaseOut(1);
            anims->offset.x.Restart(0);
            anims->treeColor.a.ClearKeys();
            anims->treeColor.a.SetKey(0.0f, props.treeColor.a);
            anims->treeColor.a.SetKey(time, 1.0f);
            anims->treeColor.a.SetEaseOut(1);
            anims->treeColor.a.Restart(0);
            break;
        }
    }
}

// Closes the panel in `time` seconds. Mode 0: it shrinks to nothing and fades out at the end.
// Mode 1: it leaves to the right, to two screen widths away, and fades out.
void MenuPanel::Transition(float time, int mode) {
    if (isOpen) {
        isOpen = 0;
        if (!anims) EnsureAnimSet(0);
        switch (mode) {
        case 0:
            anims->scale.x.ClearKeys();
            anims->scale.x.SetSmooth(1);
            anims->scale.x.SetKey(0.0f, 1.0f);
            anims->scale.x.SetKey(time, 0.0f);
            anims->scale.x.Restart(0);
            anims->scale.y.ClearKeys();
            anims->scale.y.SetSmooth(1);
            anims->scale.y.SetKey(0.0f, 1.0f);
            anims->scale.y.SetKey(time, 0.0f);
            anims->scale.y.Restart(0);
            anims->treeColor.a.ClearKeys();
            anims->treeColor.a.SetSmooth(1);
            anims->treeColor.a.SetKey(0.0f, 1.0f);
            anims->treeColor.a.SetKey(time * 0.7f, 1.0f);
            anims->treeColor.a.SetKey(time, 0.0f);
            anims->treeColor.a.Restart(0);
            break;
        case 1:
            anims->offset.x.ClearKeys();
            anims->offset.x.SetKey(0.0f, props.offset.x);
            anims->offset.x.SetKey(time, GetScreenWidthF() * 2.0f);
            anims->offset.x.SetEaseIn(1);
            anims->offset.x.Restart(0);
            anims->treeColor.a.ClearKeys();
            anims->treeColor.a.SetKey(0.0f, props.treeColor.a);
            anims->treeColor.a.SetKey(time, 0.0f);
            anims->treeColor.a.SetEaseOut(1);
            anims->treeColor.a.Restart(0);
            break;
        }
    }
}

// The title is centred on the upper edge.
void MenuPanel::SetTitle(const char* text) { frame.SetTitle(0.5f, 0.0f, text); }

void MenuPanel::SetTitleColor(float r, float g, float b, float a) { frame.title.SetColor(r, g, b, a); }

void MenuPanel::SetTitleStyle(float height, float spacing, float justify) {
    frame.title.SetLineHeight(height);
    frame.title.SetSpacing(spacing);
    frame.title.SetJustify(justify);
}

void MenuPanel::SetTitleShadow(int on, int alpha, int x, int y) { frame.title.SetShadow(on, alpha, x, y); }

int MenuPanel::IsOpen() { return isOpen; }

// Gives the frame the texture, size and colours of the panel. The back frame gets the size and the image 9 before that of the
// frame, but keeps its colours.
void MenuPanel::UpdateSprites() {
    frame.SetTexture(props.textures, props.image, 0, 1, 1);
    frame.SetPos(props.width * props.pivot.x, props.height * props.pivot.y);
    frame.SetPivot(props.pivot.x, props.pivot.y);
    frame.SetSize(props.width, props.height);
    frame.SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
    for (int i = 0; i < 4; i++) {
        frame.SetCornerColor(i, props.corners[i].r, props.corners[i].g, props.corners[i].b, props.corners[i].a);
    }
    if (props.image == kNoImage) backFrame.SetTexture(props.textures, kNoImage, 0, 1, 1);
    else backFrame.SetTexture(props.textures, props.image - 9, 0, 1, 1);
    backFrame.SetSize(props.width, props.height);
    backFrame.HideBack();
}
