// UnusedStatusScreen, a display with a two-part bar, sprites and texts that the game never creates.
#include "game/functions.h"
#include "game/menu.h"

// The size of the two images of the bar next to each other
void UnusedStatusScreen::Reset()
{
    MenuItem::Reset();
    SetSize((float)barLeft.props.imageWidth + (float)barRight.props.imageWidth, (float)barLeft.props.imageHeight);
}

// Fits the two parts of the bar into the size of the screen: the widths in proportion to their images, the height by the
// first image.
void UnusedStatusScreen::DrawSelf()
{
    UpdateMatrix();
    if (!props.textures) return;
    float x = 0.0f;
    float scale = props.width / ((float)barLeft.props.imageWidth + (float)barRight.props.imageWidth);
    barLeft.MenuItem::UseImageSize();
    barRight.MenuItem::UseImageSize();
    x = (float)barLeft.props.imageWidth * scale;
    float width = (float)barRight.props.imageWidth * scale;
    scale = props.height / barLeft.props.height;
    barLeft.props.width = x;
    barRight.props.width = width;
    barLeft.props.height = (float)barLeft.props.imageHeight * scale;
    barRight.props.height = (float)barRight.props.imageHeight * scale;
    float y = 0.0f;
    barLeft.MenuItem::SetPos(y, y);
    barRight.MenuItem::SetPos(x, y);
    barLeft.MenuItem::SetLayer(props.layer - 100);
    barRight.MenuItem::SetLayer(props.layer - 100);
    barLeft.MenuItem::SetShadow(props.shadow.on, props.shadow.alpha, props.shadow.x, props.shadow.y);
    barRight.MenuItem::SetShadow(props.shadow.on, props.shadow.alpha, props.shadow.x, props.shadow.y);
}

// Called at the end of Init: gives the sprites their images, which follow the image of the screen, and places everything.
void UnusedStatusScreen::OnInit()
{
    barLeft.MenuItem::Init(props.textures, props.image, 0, 1, 1);
    barRight.MenuItem::Init(props.textures, props.image + 1, 0, 1, 1);
    sprite2.MenuItem::Init(props.textures, props.image + 2, 0, 1, 1);
    sprite3.MenuItem::Init(props.textures, props.image + 3, 0, 1, 1);
    sprite4.MenuItem::Init(props.textures, props.image + 4, 0, 1, 1);
    sprite5.MenuItem::Init(props.textures, props.image + 5, 0, 1, 1);
    sprite6.MenuItem::Init(props.textures, props.image + 6, 0, 1, 1);
    sprite7.MenuItem::Init(props.textures, props.image + 7, 0, 1, 1);
    sprite8.MenuItem::Init(props.textures, props.image + 8, 0, 1, 1);
    sprite9.MenuItem::Init(props.textures, props.image + 9, 0, 1, 1);
    sprite10.MenuItem::Init(props.textures, props.image + 10, 0, 1, 1);
    sprite11.MenuItem::Init(props.textures, props.image + 11, 0, 1, 1);
    sprite12.MenuItem::Init(props.textures, props.image + 12, 0, 1, 1);
    sprite13.MenuItem::Init(props.textures, props.image + 13, 0, 1, 1);
    sprite14.MenuItem::Init(props.textures, props.image + 14, 0, 1, 1);
    sprite15.MenuItem::Init(props.textures, props.image + 15, 0, 1, 1);
    sprite2.MenuItem::SetPos(150.0f, 80.0f);
    sprite3.MenuItem::SetPos(132.0f, 83.0f);
    sprite4.MenuItem::SetPos(16.0f, 21.0f);
    sprite6.MenuItem::SetPos(155.0f, 44.0f);
    sprite5.MenuItem::SetPos(180.0f, 64.0f);
    sprite7.MenuItem::SetPos(174.0f, 30.0f);
    sprite8.MenuItem::SetPos(-16.0f, -2.0f);
    sprite9.MenuItem::SetPos(153.0f, 0.0f);
    sprite10.MenuItem::SetPos(-14.0f, 132.0f);
    sprite11.MenuItem::SetPos(64.0f, -14.0f);
    sprite12.MenuItem::SetPos(-16.0f, 64.0f);
    sprite13.MenuItem::SetPos(124.0f, 117.0f);
    sprite14.MenuItem::SetPos(15.0f, 21.0f);
    sprite15.MenuItem::SetPos(-13.0f, 44.0f);
    text0.MenuItem::SetPos(49.0f, 9.0f);
    text1.MenuItem::SetPos(64.0f, 32.0f);
    text2.MenuItem::SetPos(19.0f, 0.0f);
    text3.MenuItem::SetPos(42.0f, 0.0f);
    text4.MenuItem::SetPos(22.0f, -4.0f);
    text5.MenuItem::SetPos(0.0f, 6.0f);
    text6.MenuItem::SetPos(44.0f, 7.0f);
    text7.MenuItem::SetPos(0.0f, 0.0f);
    text8.MenuItem::SetPos(0.0f, 3.0f);
    text9.MenuItem::SetPos(74.0f, 20.0f);
    text10.MenuItem::SetPos(0.0f, 0.0f);
    text0.MenuItem::SetPivot(0.0f, 0.5f);
    text1.MenuItem::SetPivot(0.0f, 0.5f);
    text2.MenuItem::SetPivot(0.0f, 0.5f);
    text3.MenuItem::SetPivot(0.0f, 0.5f);
    text4.MenuItem::SetPivot(0.0f, 0.5f);
    text5.MenuItem::SetPivot(1.0f, 0.5f);
    text6.MenuItem::SetPivot(0.0f, 0.5f);
    text7.MenuItem::SetPivot(1.0f, 0.5f);
    text8.MenuItem::SetPivot(1.0f, 0.5f);
    text9.MenuItem::SetPivot(0.0f, 0.5f);
    text10.MenuItem::SetPivot(1.0f, 0.5f);
    text0.TextItem::SetSpacing(-4.0f);
    text1.TextItem::SetSpacing(-4.0f);
    text2.TextItem::SetSpacing(-4.0f);
    text3.TextItem::SetSpacing(-4.0f);
    text4.TextItem::SetSpacing(-4.0f);
    text5.TextItem::SetSpacing(-4.0f);
    text6.TextItem::SetSpacing(-4.0f);
    text7.TextItem::SetSpacing(-4.0f);
    text8.TextItem::SetSpacing(-4.0f);
    text9.TextItem::SetSpacing(-4.0f);
    text10.TextItem::SetSpacing(-4.0f);
    text0.TextItem::SetMaxSize(184.0f, 0.0f);
    text1.TextItem::SetMaxSize(184.0f, 0.0f);
    text2.TextItem::SetMaxSize(184.0f, 0.0f);
    text3.TextItem::SetMaxSize(184.0f, 0.0f);
    text4.TextItem::SetMaxSize(184.0f, 0.0f);
    text5.TextItem::SetMaxSize(184.0f, 0.0f);
    text6.TextItem::SetMaxSize(184.0f, 0.0f);
    text7.TextItem::SetMaxSize(184.0f, 0.0f);
    text8.TextItem::SetMaxSize(184.0f, 0.0f);
    text9.TextItem::SetMaxSize(184.0f, 0.0f);
    text10.TextItem::SetMaxSize(184.0f, 0.0f);
    MenuItem::OnInit();
}

// Not in retail: its linker dropped what nothing calls, but kept the constants. What the code did with them is a guess: it showed
// a value by the length of a part of the bar.
#ifdef WHOLE_UNIT
void UnusedStatusScreen__Dropped1(UnusedStatusScreen* self, int percent) { self->barLeft.SetScale((float)percent, 1.0f); }
void UnusedStatusScreen__Dropped2(UnusedStatusScreen* self, int percent) { self->barRight.SetScale((float)percent, 1.0f); }
#endif
