// MenuPage, the page of the on-screen display: a message, a meter, three icons with counts and a caption.
#define OWNS_8005F440
#include "game/functions.h"
#include "game/menu.h"

// The first page of the list, null if there is none.
extern "C" MenuPage* MenuPage__GetFirst() { return lbl_80404F60; }

MenuPage::MenuPage() {
    MenuPage* last = lbl_80404F60;
    nextPage = 0;
    if (!last) {
        lbl_80404F60 = this;
    } else {
        while (last->nextPage) last = last->nextPage;
        last->nextPage = this;
    }
    textures = 0;
}

MenuPage::~MenuPage() {
    MenuPage::MenuPage_v102();
    if (lbl_80404F60 == this) {
        lbl_80404F60 = nextPage;
    } else {
        MenuPage* page = lbl_80404F60;
        while (page->nextPage != this) page = page->nextPage;
        page->nextPage = nextPage;
    }
}

// Builds the tree of items and fills the screen with the page.
void MenuPage::Setup() {
    textures = 0;
    AddChild(&icon0);
    AddChild(&icon1);
    AddChild(&icon2);
    AddChild(&caption);
    AddChild(&message);
    icon0.AddChild(&count0);
    icon1.AddChild(&count1);
    icon2.AddChild(&count2);
    icon0.EnsureAnimSet(-1);
    icon1.EnsureAnimSet(-1);
    icon2.EnsureAnimSet(-1);
    SetSize(GetScreenWidthF(), GetScreenHeightF());
    SetPivot(0.5f, 0.5f);
    SetScreenPos(0.5f, 0.5f);
}

void MenuPage::MenuPage_v102() { ReleaseTextures(); }

// Shows a yellow text at (x, y), in units of the screen. It fades in and pops up to full size.
void MenuPage::ShowMessage(const char* text, float x, float y) {
    message.SetText(text);
    message.SetSpacing(-4.0f);
    message.SetLineHeight(56.0f);
    message.SetScreenPos(x, y);
    message.SetColor(1.0f, 1.0f, 0.0f, 1.0f);
    message.SetPivot(0.5f, 0.5f);
    message.DisableShadow();
    message.EnsureAnimSet(0);
    message.anims->treeColor.a.SetKey(0.0f, message.props.treeColor.a);
    message.anims->treeColor.a.SetKey(0.1f, 1.0f);
    message.anims->treeColor.a.SetSmooth(1);
    message.anims->treeColor.a.Restart(0);
    message.anims->scale.x.SetKey(0.0f, 0.2f);
    message.anims->scale.x.SetKey(0.25f, 1.25f);
    message.anims->scale.x.SetKey(0.5f, 1.0f);
    message.anims->scale.x.SetSmooth(1);
    message.anims->scale.x.Restart(0);
    message.anims->scale.y.SetKey(0.0f, 0.2f);
    message.anims->scale.y.SetKey(0.175f, 1.5f);
    message.anims->scale.y.SetKey(0.5f, 1.0f);
    message.anims->scale.y.SetSmooth(1);
    message.anims->scale.y.Restart(0);
}

// Fades the message out in three seconds.
void MenuPage::HideMessage() {
    message.EnsureAnimSet(0);
    message.anims->treeColor.a.SetKey(0.0f, message.props.treeColor.a);
    message.anims->treeColor.a.SetKey(3.0f, 0.0f);
    message.anims->treeColor.a.SetSmooth(1);
    message.anims->treeColor.a.Restart(0);
}

// Returns whether the texture database was loaded.
int MenuPage::LoadTextures(const char* name) {
    ReleaseTextures();
    textures = (void*)dblLoad(name, 0, 0);
    if (!textures) return 0;
    return 1;
}

void MenuPage::ReleaseTextures() {
    if (textures) {
        Database__UnloadFile(textures, 0);
        textures = 0;
    }
}

void* MenuPage::GetTextures() { return textures; }

// Changes the image and the count of icon i, 0 to 2.
void MenuPage::SetIcon(int i, int image, int count) {
    MenuItem* icon = 0;
    switch (i) {
    case 0: icon = &icon0; break;
    case 1: icon = &icon1; break;
    case 2: icon = &icon2; break;
    }
    if (icon) icon->Init(GetTextures(), image, 0, 1, 1);
    SetIconCount(i, count);
}

void MenuPage::SetIconCount(int i, int count) {
    TextItem* label = 0;
    switch (i) {
    case 0: label = &count0; break;
    case 1: label = &count1; break;
    case 2: label = &count2; break;
    }
    if (label) label->SetText(CMenuItem__Printf("%d", count));
}

// The frame of the meter with this image, and in it the bar: dark red at the top, light yellow at the bottom.
void MenuPage::SetupMeter(int image) {
    AddChild(&meterFrame);
    meterFrame.AddChild(&meterBar);
    meterFrame.Init(GetTextures(), image, 0, 1, 1);
    meterFrame.SetPivot(0.46875f, 0.7890625f);
    meterFrame.SetScreenPos(0.9f, 0.85f);
    meterFrame.SetScale(0.8f, 0.65f);
    meterBar.Init(GetTextures(), kNoImage, 0, 1, 1);
    meterBar.SetSize(34.0f, 143.0f);
    meterBar.SetPivot(0.5f, 1.0f);
    meterBar.SetPos(61.0f, 152.0f);
    meterBar.SetLayer(-0x65);
    meterBar.SetCornerColor(0, 0.7f, 0.0f, 0.3f, 1.0f);
    meterBar.SetCornerColor(1, 0.7f, 0.0f, 0.3f, 1.0f);
    meterBar.SetCornerColor(2, 1.0f, 1.0f, 0.5f, 1.0f);
    meterBar.SetCornerColor(3, 1.0f, 1.0f, 0.5f, 1.0f);
    meterBar.EnsureAnimSet(0);
}

// The icon at the foot of the meter.
void MenuPage::SetMeterIcon(int image) {
    meterIcon.Init(GetTextures(), image, 0, 1, 1);
    meterIcon.SetSize(40.0f, 40.0f);
    meterIcon.SetPivot(0.5f, 0.5f);
    meterIcon.SetPos(60.0f, 202.0f);
    meterIcon.SetParent(&meterFrame);
    meterIcon.SetLayer(0);
}

// Fills the meter up to v, 0 to 1. The bar moves there in 0.3 seconds if it has animators.
void MenuPage::SetMeter(float v) {
    if (!meterBar.anims) {
        meterBar.SetClipRect(0.0f, 1.0f - v, 1.0f, 1.0f);
        return;
    }
    float from = meterBar.props.clip[0].y;
    meterBar.anims->clip[0].y.SetKey(0.0f, from);
    float to = 1.0f - v;
    meterBar.anims->clip[0].y.SetKey(0.3f, to);
    meterBar.anims->clip[0].y.Restart(0);
    meterBar.anims->clip[1].y.SetKey(0.0f, from);
    meterBar.anims->clip[1].y.SetKey(0.3f, to);
    meterBar.anims->clip[1].y.Restart(0);
}

// Places icon n, here 1 to 3, near the bottom of the screen, with its count to the right of it.
void MenuPage::SetupIcon(int n, int image) {
    float x, y;
    TextItem* label = 0;
    MenuItem* icon = 0;
    x = y = 0.0f;
    switch (n) {
    case 1:
        x = 0.15f;
        label = &count0;
        y = 0.85f;
        icon = &icon0;
        break;
    case 2:
        x = 0.45f;
        label = &count1;
        y = 0.85f;
        icon = &icon1;
        break;
    case 3:
        x = 0.75f;
        label = &count2;
        y = 0.85f;
        icon = &icon2;
        break;
    }
    if (!icon) return;
    icon->Init(GetTextures(), image, 0, 1, 1);
    icon->SetPivot(0.5f, 0.5f);
    icon->SetScreenPos(x, y);
    if (!label) return;
    label->SetPos(icon->GetWidth() + 8.0f, icon->GetHeight() * 0.5f);
    label->SetPivot(0.0f, 0.5f);
    label->SetLineHeight(45.0f);
    label->SetSpacing(-4.0f);
    label->SetShadow(1, 0xFF, 2, 2);
}

// The caption starts invisible; ShowCaption fades it in.
void MenuPage::SetupCaption() {
    caption.EnsureAnimSet(-1);
    caption.SetEffect(new TwirlTextEffect(0.5f, 1.0f, 0.5f, 60.0f, 0.0f, 1));
    caption.SetLineHeight(80.0f);
    caption.SetSpacing(-4.0f);
    caption.SetPivot(0.5f, 0.5f);
    caption.SetScreenPos(0.5f, 0.35f);
    caption.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
}

// Shows a twirling text for `time` seconds: it shrinks from double size while it fades in, then grows slowly and
// fades out in the last tenth. Plays the sound "menu_error".
void MenuPage::ShowCaption(const char* text, float time, float r, float g, float b, float a) {
    Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
    caption.SetText(text);
    caption.SetEffect(new TwirlTextEffect(0.8f, 1.2f, 0.5f, 60.0f, 0.0f, 1));
    caption.SetColor(r, g, b, a);
    caption.anims->scale.x.ClearKeys();
    caption.anims->scale.x.SetKey(0.0f, 2.0f);
    float shrunk = time * 0.1f;
    caption.anims->scale.x.SetKey(shrunk, 1.0f);
    caption.anims->scale.x.SetKey(time, 1.3f);
    caption.anims->scale.x.SetSmooth(1);
    caption.anims->scale.x.Restart(0);
    caption.anims->scale.y.ClearKeys();
    caption.anims->scale.y.SetKey(0.0f, 2.0f);
    caption.anims->scale.y.SetKey(shrunk, 1.0f);
    caption.anims->scale.y.SetKey(time, 1.3f);
    caption.anims->scale.y.SetSmooth(1);
    caption.anims->scale.y.Restart(0);
    caption.anims->treeColor.a.ClearKeys();
    caption.anims->treeColor.a.SetKey(0.0f, 0.0f);
    caption.anims->treeColor.a.SetKey(shrunk, 1.0f);
    caption.anims->treeColor.a.SetKey(time * 0.9f, 1.0f);
    caption.anims->treeColor.a.SetKey(time, 0.0f);
    caption.anims->treeColor.a.SetSmooth(1);
    caption.anims->treeColor.a.Restart(0);
}

void MenuPage::MakeOpaque() { props.treeColor.a = 1.0f; }
void MenuPage::MakeTransparent() { props.treeColor.a = 0.0f; }

void MenuPage::MenuPage_v116() {}
void MenuPage::MenuPage_v117() {}
void MenuPage::MenuPage_v118() {}
void MenuPage::MenuPage_v119() {}
void MenuPage::MenuPage_v120() {}
void MenuPage::MenuPage_v121() {}
void MenuPage::MenuPage_v122() {}
void MenuPage::MenuPage_v123() {}
