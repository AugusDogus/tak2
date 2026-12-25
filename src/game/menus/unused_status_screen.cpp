// UnusedStatusScreen, a display with a two-part bar, sprites and texts that the game never creates.
#include "game/functions.h"
#include "game/menu.h"

// UnusedStatusScreen::Reset: the size of the two images of the bar next to each other. As a member it would put the vtable
// into this file.
extern "C" void UnusedStatusScreen__Reset(UnusedStatusScreen* self)
{
    self->MenuItem::Reset();
    self->SetSize((float)self->sprites[0].props.imageWidth + (float)self->sprites[1].props.imageWidth,
                  (float)self->sprites[0].props.imageHeight);
}

// Fits the two parts of the bar into the size of the screen: the widths in proportion to their images, the height by the
// first image.
void UnusedStatusScreen::DrawSelf()
{
    UpdateMatrix();
    if (!props.textures) return;
    float x = 0.0f;
    float scale = props.width / ((float)sprites[0].props.imageWidth + (float)sprites[1].props.imageWidth);
    sprites[0].MenuItem::UseImageSize();
    sprites[1].MenuItem::UseImageSize();
    x = (float)sprites[0].props.imageWidth * scale;
    float width = (float)sprites[1].props.imageWidth * scale;
    scale = props.height / sprites[0].props.height;
    sprites[0].props.width = x;
    sprites[1].props.width = width;
    sprites[0].props.height = (float)sprites[0].props.imageHeight * scale;
    sprites[1].props.height = (float)sprites[1].props.imageHeight * scale;
    float y = 0.0f;
    sprites[0].MenuItem::SetPos(y, y);
    sprites[1].MenuItem::SetPos(x, y);
    sprites[0].MenuItem::SetLayer(props.layer - 100);
    sprites[1].MenuItem::SetLayer(props.layer - 100);
    sprites[0].MenuItem::SetShadow(props.shadow.on, props.shadow.alpha, props.shadow.x, props.shadow.y);
    sprites[1].MenuItem::SetShadow(props.shadow.on, props.shadow.alpha, props.shadow.x, props.shadow.y);
}

// Called at the end of Init: gives the sprites their images, which follow the image of the screen, and places everything.
void UnusedStatusScreen::OnInit()
{
    sprites[0].MenuItem::Init(props.textures, props.image, 0, 1, 1);
    sprites[1].MenuItem::Init(props.textures, props.image + 1, 0, 1, 1);
    sprites[2].MenuItem::Init(props.textures, props.image + 2, 0, 1, 1);
    sprites[3].MenuItem::Init(props.textures, props.image + 3, 0, 1, 1);
    sprites[4].MenuItem::Init(props.textures, props.image + 4, 0, 1, 1);
    sprites[5].MenuItem::Init(props.textures, props.image + 5, 0, 1, 1);
    sprites[6].MenuItem::Init(props.textures, props.image + 6, 0, 1, 1);
    sprites[7].MenuItem::Init(props.textures, props.image + 7, 0, 1, 1);
    sprites[8].MenuItem::Init(props.textures, props.image + 8, 0, 1, 1);
    sprites[9].MenuItem::Init(props.textures, props.image + 9, 0, 1, 1);
    sprites[10].MenuItem::Init(props.textures, props.image + 10, 0, 1, 1);
    sprites[11].MenuItem::Init(props.textures, props.image + 11, 0, 1, 1);
    sprites[12].MenuItem::Init(props.textures, props.image + 12, 0, 1, 1);
    sprites[13].MenuItem::Init(props.textures, props.image + 13, 0, 1, 1);
    sprites[14].MenuItem::Init(props.textures, props.image + 14, 0, 1, 1);
    sprites[15].MenuItem::Init(props.textures, props.image + 15, 0, 1, 1);
    sprites[2].MenuItem::SetPos(150.0f, 80.0f);
    sprites[3].MenuItem::SetPos(132.0f, 83.0f);
    sprites[4].MenuItem::SetPos(16.0f, 21.0f);
    sprites[6].MenuItem::SetPos(155.0f, 44.0f);
    sprites[5].MenuItem::SetPos(180.0f, 64.0f);
    sprites[7].MenuItem::SetPos(174.0f, 30.0f);
    sprites[8].MenuItem::SetPos(-16.0f, -2.0f);
    sprites[9].MenuItem::SetPos(153.0f, 0.0f);
    sprites[10].MenuItem::SetPos(-14.0f, 132.0f);
    sprites[11].MenuItem::SetPos(64.0f, -14.0f);
    sprites[12].MenuItem::SetPos(-16.0f, 64.0f);
    sprites[13].MenuItem::SetPos(124.0f, 117.0f);
    sprites[14].MenuItem::SetPos(15.0f, 21.0f);
    sprites[15].MenuItem::SetPos(-13.0f, 44.0f);
    texts[0].MenuItem::SetPos(49.0f, 9.0f);
    texts[1].MenuItem::SetPos(64.0f, 32.0f);
    texts[2].MenuItem::SetPos(19.0f, 0.0f);
    texts[3].MenuItem::SetPos(42.0f, 0.0f);
    texts[4].MenuItem::SetPos(22.0f, -4.0f);
    texts[5].MenuItem::SetPos(0.0f, 6.0f);
    texts[6].MenuItem::SetPos(44.0f, 7.0f);
    texts[7].MenuItem::SetPos(0.0f, 0.0f);
    texts[8].MenuItem::SetPos(0.0f, 3.0f);
    texts[9].MenuItem::SetPos(74.0f, 20.0f);
    texts[10].MenuItem::SetPos(0.0f, 0.0f);
    texts[0].MenuItem::SetPivot(0.0f, 0.5f);
    texts[1].MenuItem::SetPivot(0.0f, 0.5f);
    texts[2].MenuItem::SetPivot(0.0f, 0.5f);
    texts[3].MenuItem::SetPivot(0.0f, 0.5f);
    texts[4].MenuItem::SetPivot(0.0f, 0.5f);
    texts[5].MenuItem::SetPivot(1.0f, 0.5f);
    texts[6].MenuItem::SetPivot(0.0f, 0.5f);
    texts[7].MenuItem::SetPivot(1.0f, 0.5f);
    texts[8].MenuItem::SetPivot(1.0f, 0.5f);
    texts[9].MenuItem::SetPivot(0.0f, 0.5f);
    texts[10].MenuItem::SetPivot(1.0f, 0.5f);
    texts[0].TextItem::SetSpacing(-4.0f);
    texts[1].TextItem::SetSpacing(-4.0f);
    texts[2].TextItem::SetSpacing(-4.0f);
    texts[3].TextItem::SetSpacing(-4.0f);
    texts[4].TextItem::SetSpacing(-4.0f);
    texts[5].TextItem::SetSpacing(-4.0f);
    texts[6].TextItem::SetSpacing(-4.0f);
    texts[7].TextItem::SetSpacing(-4.0f);
    texts[8].TextItem::SetSpacing(-4.0f);
    texts[9].TextItem::SetSpacing(-4.0f);
    texts[10].TextItem::SetSpacing(-4.0f);
    texts[0].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[1].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[2].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[3].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[4].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[5].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[6].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[7].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[8].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[9].TextItem::SetMaxSize(184.0f, 0.0f);
    texts[10].TextItem::SetMaxSize(184.0f, 0.0f);
    MenuItem::OnInit();
}

// Not in retail: its linker dropped what nothing calls, but kept the constants. What the code did with them is a guess: it showed
// a value by the length of a part of the bar.
#ifdef WHOLE_UNIT
void UnusedStatusScreen__Dropped1(UnusedStatusScreen* self, int percent) { self->sprites[0].SetScale((float)percent, 1.0f); }
void UnusedStatusScreen__Dropped2(UnusedStatusScreen* self, int percent) { self->sprites[1].SetScale((float)percent, 1.0f); }
#endif
