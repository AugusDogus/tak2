// WindowFrame, the window of the menus: a background with a title, framed by four corners and up to five tiles per edge.
#define OWNS_802D9814
#include "game/functions.h"
#include "game/menu.h"

const int kEdgeTiles = 5;

// The shadow members of MenuItemProps, copied as one value.
struct ShadowSettings {
    S32 on;
    U8 alpha;
    S8 x, y;
};

// A macro, because an inline function changes the code of the loop over the edge tiles.
#define SHADOW(item) (*(ShadowSettings*)&(item).props.shadow)

// titleBar is not made a child, so the window does not draw it.
WindowFrame::WindowFrame()
{
    AddChild(&back);
    AddChild(&topLeft);
    AddChild(&topRight);
    AddChild(&bottomRight);
    AddChild(&bottomLeft);
    for (int i = 0; i < kEdgeTiles; i++) {
        AddChild(&top[i]);
        AddChild(&right[i]);
        AddChild(&bottom[i]);
        AddChild(&left[i]);
    }
    AddChild(&title);
    WindowFrame::SetTitle(0.5f, 0.0f, "");
    back.SetAlpha(0.7f);
    titleBar.SetAlpha(0.65f);
    edgeShiftX = 0.0f;
    edgeShiftY = 0.0f;
}

WindowFrame::~WindowFrame() {}

void WindowFrame::ShowBack() { back.ShowSelf(); }
void WindowFrame::HideBack() { back.HideSelf(); }

// x and y are in units of the size of the window; the title is aligned to that point in the same way.
void WindowFrame::SetTitle(float x, float y, const char* text)
{
    title.SetText(text);
    titlePivot.x = x;
    titlePivot.y = y;
}

void WindowFrame::WindowFrame_v104() {}
void WindowFrame::HideTitleBar() { titleBar.HideSelf(); }

// Textures, sizes and layers of all parts, then the size of the window: one tile per edge. The image of the window is the
// background, the next one a corner and the one after that an edge tile. Without an image the border is 4 units wide.
void WindowFrame::Reset()
{
    MenuItem::Reset();
    if (props.image == kNoImage) {
        back.SetTexture(props.textures, props.image, 0, 1, 1);
        titleBar.SetTexture(props.textures, props.image, 0, 1, 1);
        topLeft.SetTexture(props.textures, props.image, 0, 1, 1);
        topRight.SetTexture(props.textures, props.image, 0, 1, 1);
        bottomRight.SetTexture(props.textures, props.image, 0, 1, 1);
        bottomLeft.SetTexture(props.textures, props.image, 0, 1, 1);
        topLeft.SetSize(4.0f, 4.0f);
        topRight.SetSize(4.0f, 0.0f);
        bottomRight.SetSize(4.0f, 4.0f);
        bottomLeft.SetSize(4.0f, 4.0f);
        for (int i = 0; i < kEdgeTiles; i++) {
            top[i].SetTexture(props.textures, props.image, 0, 1, 1);
            right[i].SetTexture(props.textures, props.image, 0, 1, 1);
            bottom[i].SetTexture(props.textures, props.image, 0, 1, 1);
            left[i].SetTexture(props.textures, props.image, 0, 1, 1);
            top[i].SetSize(4.0f, 4.0f);
            right[i].SetSize(4.0f, 0.0f);
            bottom[i].SetSize(4.0f, 4.0f);
            left[i].SetSize(4.0f, 4.0f);
        }
    } else {
        back.SetTexture(props.textures, props.image, 0, 1, 1);
        titleBar.SetTexture(props.textures, props.image, 0, 1, 1);
        topRight.SetTexture(props.textures, props.image + 1, 0, 1, 1);
        bottomRight.SetTexture(props.textures, props.image + 1, 0, 1, 1);
        bottomRight.SetRotation(90.0f);
        topLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
        topLeft.SetScale(-1.0f, 1.0f);
        bottomLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
        bottomLeft.SetScale(-1.0f, 1.0f);
        bottomLeft.SetRotation(-90.0f);
        for (int i = 0; i < kEdgeTiles; i++) {
            top[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
            right[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
            right[i].SetRotation(90.0f);
            right[i].SetScale(1.0f, -1.0f);
            left[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
            left[i].SetRotation(-90.0f);
            left[i].SetScale(1.0f, -1.0f);
            bottom[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
        }
        topLeft.UseImageSize();
        topRight.UseImageSize();
        bottomRight.UseImageSize();
        bottomLeft.UseImageSize();
        for (int i = 0; i < kEdgeTiles; i++) {
            top[i].UseImageSize();
            right[i].UseImageSize();
            bottom[i].UseImageSize();
            left[i].UseImageSize();
        }
    }
    SetTitle(0.5f, 0.0f, "");
    back.SetLayer(-50);
    topLeft.SetLayer(-50);
    topRight.SetLayer(-50);
    bottomRight.SetLayer(-50);
    bottomLeft.SetLayer(-50);
    for (int i = 0; i < kEdgeTiles; i++) {
        top[i].SetLayer(-52);
        right[i].SetLayer(-52);
        bottom[i].SetLayer(-52);
        left[i].SetLayer(-52);
    }
    titleBar.SetLayer(-51);
    float w = topLeft.GetWidth();
    w += top[0].GetWidth();
    w += topRight.GetWidth();
    float h = topLeft.GetHeight();
    h += left[0].GetHeight();
    h += bottomLeft.GetHeight();
    SetSize(w, h);
}

// The same image for every part.
void WindowFrame::SetFrameTexture(void* textures, int image)
{
    props.textures = textures;
    props.image = image;
    back.SetTexture(textures, image, 0, 1, 1);
    titleBar.SetTexture(textures, image, 0, 1, 1);
    topLeft.SetTexture(textures, image, 0, 1, 1);
    topRight.SetTexture(textures, image, 0, 1, 1);
    bottomRight.SetTexture(textures, image, 0, 1, 1);
    bottomLeft.SetTexture(textures, image, 0, 1, 1);
    for (int i = 0; i < kEdgeTiles; i++) {
        top[i].SetTexture(textures, image, 0, 1, 1);
        right[i].SetTexture(textures, image, 0, 1, 1);
        bottom[i].SetTexture(textures, image, 0, 1, 1);
        left[i].SetTexture(textures, image, 0, 1, 1);
    }
}

void WindowFrame::SetBorderTexture(void* textures, int image)
{
    topLeft.SetTexture(textures, image, 0, 1, 1);
    topRight.SetTexture(textures, image, 0, 1, 1);
    bottomRight.SetTexture(textures, image, 0, 1, 1);
    bottomLeft.SetTexture(textures, image, 0, 1, 1);
    for (int i = 0; i < kEdgeTiles; i++) {
        top[i].SetTexture(textures, image, 0, 1, 1);
        right[i].SetTexture(textures, image, 0, 1, 1);
        bottom[i].SetTexture(textures, image, 0, 1, 1);
        left[i].SetTexture(textures, image, 0, 1, 1);
    }
}

// Fits all parts to the size of the window. The border begins outside the window, 20 units at the sides and 30 at the top
// and bottom. An edge shows as many of its tiles as fit; in a window smaller than two corners the corners are clipped.
void WindowFrame::UpdateSprites()
{
    float marginX = 20.0f;
    float marginY = 30.0f;
    // The original tests the bits of the alpha value as an integer.
    if (!props.visible || !*(S32*)&props.treeColor.a) return;
    if (props.textures) {
        if (props.image == kNoImage) {
            back.SetTexture(props.textures, props.image, 0, 1, 1);
            titleBar.SetTexture(props.textures, props.image, 0, 1, 1);
            topLeft.SetTexture(props.textures, props.image, 0, 1, 1);
            topRight.SetTexture(props.textures, props.image, 0, 1, 1);
            bottomRight.SetTexture(props.textures, props.image, 0, 1, 1);
            bottomLeft.SetTexture(props.textures, props.image, 0, 1, 1);
            for (int i = 0; i < kEdgeTiles; i++) {
                top[i].SetTexture(props.textures, props.image, 0, 1, 1);
                right[i].SetTexture(props.textures, props.image, 0, 1, 1);
                bottom[i].SetTexture(props.textures, props.image, 0, 1, 1);
                left[i].SetTexture(props.textures, props.image, 0, 1, 1);
            }
            topLeft.SetSize(4.0f, 4.0f);
            topRight.SetSize(4.0f, 4.0f);
            bottomRight.SetSize(4.0f, 4.0f);
            bottomLeft.SetSize(4.0f, 4.0f);
        } else {
            back.SetTexture(props.textures, props.image, 0, 1, 1);
            titleBar.SetTexture(props.textures, props.image, 0, 1, 1);
            topRight.SetTexture(props.textures, props.image + 1, 0, 1, 1);
            bottomRight.SetTexture(props.textures, props.image + 1, 0, 1, 1);
            bottomRight.SetRotation(90.0f);
            topLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
            topLeft.SetScale(-1.0f, 1.0f);
            bottomLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
            bottomLeft.SetScale(-1.0f, 1.0f);
            bottomLeft.SetRotation(-90.0f);
            for (int i = 0; i < kEdgeTiles; i++) {
                top[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
                top[i].UseImageSize();
                top[i].SetOffset(0.0f, -edgeShiftY);
                right[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
                right[i].SetRotation(-90.0f);
                right[i].SetScale(1.0f, -1.0f);
                right[i].SetOffset(top[i].GetHeight() + edgeShiftX, top[i].GetWidth());
                left[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
                left[i].SetRotation(90.0f);
                left[i].SetScale(1.0f, -1.0f);
                left[i].SetOffset(-edgeShiftX, 0.0f);
                bottom[i].SetTexture(props.textures, props.image + 2, 0, 1, 1);
                bottom[i].SetRotation(180.0f);
                bottom[i].SetOffset(top[i].GetWidth(), top[i].GetHeight() + edgeShiftY);
            }
            topLeft.UseImageSize();
            topRight.UseImageSize();
            bottomRight.UseImageSize();
            bottomLeft.UseImageSize();
            for (int i = 0; i < kEdgeTiles; i++) {
                top[i].UseImageSize();
                bottom[i].UseImageSize();
                right[i].UseImageSize();
                left[i].UseImageSize();
            }
        }

        // Places of the top left (x0, y0) and bottom right (x1, y1) corner pieces, and the area between them.
        float x0 = -marginX;
        float y0 = -marginY;
        float innerX = x0 + topLeft.props.width + marginX;
        float innerY = y0 + topLeft.props.height + marginY;
        float x1 = x0 + props.width - bottomRight.props.width + marginX * 2.0f;
        float y1 = y0 + props.height - bottomRight.props.height + marginY * 2.0f;
        float innerW = x1 - innerX;
        float innerH = y1 - innerY;
        int i;
        topLeft.SetPos(x0 + topLeft.GetWidth(), y0);
        topRight.SetPos(x1, y0);
        bottomRight.SetPos(x1 + bottomRight.GetWidth(), y1);
        bottomLeft.SetPos(x0, y1);
        for (i = 0; i < kEdgeTiles; i++) {
            top[i].SetPos(top[0].GetWidth() * 0.5f + x0 - 16.0f + top[0].GetWidth() * (float)i, top[0].GetHeight() * 0.5f + y0 - 8.0f);
            bottom[i].SetPos(bottom[0].GetWidth() * 0.5f + x0 - 16.0f + top[0].GetWidth() * (float)i, bottom[0].GetHeight() * 0.5f + y1 + 8.0f);
            left[i].SetPos(left[0].GetHeight() * 0.5f + x0 - 8.0f, left[0].GetWidth() * 0.5f + y0 - 16.0f + top[0].GetWidth() * (float)i);
            right[i].SetPos(right[0].GetHeight() * 0.5f + x1 + 8.0f, right[0].GetWidth() * 0.5f + y0 - 16.0f + top[0].GetWidth() * (float)i);
        }

        // A tile is 128 units long; one more is shown if the rest is longer than half a corner.
        float edgeW = innerW + marginX * 2.0f;
        float edgeH = innerH + marginY * 2.0f;
        int tilesX = (int)(edgeW / 128.0f);
        int tilesY = (int)(edgeH / 128.0f);
        if (fmodf(edgeW, top[0].GetWidth()) > topLeft.GetWidth() * 0.5f) tilesX++;
        if (fmodf(edgeH, top[0].GetWidth()) > topLeft.GetWidth() * 0.5f) tilesY++;

        // Part of the corners and edges that is drawn, below 1 if opposite corners overlap.
        float clipV = innerH / topLeft.GetHeight() * 0.5f + 1.0f;
        if (clipV < 0.0f) clipV = 0.0f;
        if (clipV > 1.0f) clipV = 1.0f;
        float clipU = innerW / topLeft.GetWidth() * 0.5f + 1.0f;
        if (clipU < 0.0f) clipU = 0.0f;
        if (clipU > 1.0f) clipU = 1.0f;
        topLeft.SetClipRect(0.0f, 0.0f, clipU, clipV);
        topRight.SetClipRect(1.0f - clipU, 0.0f, 1.0f, clipV);
        bottomRight.SetClipRect(1.0f - clipU, 1.0f - clipV, 1.0f, 1.0f);
        bottomLeft.SetClipRect(0.0f, 1.0f - clipV, clipU, 1.0f);
        for (i = 0; i < kEdgeTiles; i++) {
            top[i].SetClipRect(0.0f, 0.0f, 1.0f, clipV);
            right[i].SetClipRect(1.0f - clipU, 0.0f, 1.0f, 1.0f);
            bottom[i].SetClipRect(0.0f, 1.0f - clipV, 1.0f, 1.0f);
            left[i].SetClipRect(0.0f, 0.0f, clipU, 1.0f);
        }
        if (innerW < 0.0f) innerW = 0.0f;
        if (innerH < 0.0f) innerH = 0.0f;
        for (i = 0; i < kEdgeTiles; i++) {
            top[i].HideSelf();
            bottom[i].HideSelf();
            left[i].HideSelf();
            right[i].HideSelf();
        }
        for (i = 0; i < tilesX; i++) {
            top[i].ShowSelf();
            bottom[i].ShowSelf();
        }
        for (i = 0; i < tilesY; i++) {
            left[i].ShowSelf();
            right[i].ShowSelf();
        }

        float imageW = (float)top[0].props.imageWidth;
        float imageH = (float)left[0].props.imageHeight;
        if (imageW < innerW) imageW = innerW;
        if (imageH < innerH) imageH = innerH;
        topLeft.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
        bottomLeft.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
        topRight.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
        bottomRight.SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
        for (i = 0; i < kEdgeTiles; i++) {
            left[i].SetUVRect(0.0f, 0.0f, 1.0f, innerH / imageH);
            top[i].SetUVRect(0.0f, 0.0f, innerW / imageW, 1.0f);
            right[i].SetUVRect(0.0f, 0.0f, 1.0f, innerH / imageH);
            bottom[i].SetUVRect(0.0f, 0.0f, innerW / imageW, 1.0f);
        }

        back.SetPos(innerX - marginX, innerY - marginY);
        back.SetSize(innerW + marginX, innerH + marginY);
        titleBar.SetPos(innerX - marginX, innerY - marginY);
        titleBar.SetSize(innerW + marginX, GetTitleBarHeight());

        // The border has the colour of the window, the background and the title bar fade from light to dark blue.
        topLeft.SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
        topRight.SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
        bottomRight.SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
        bottomLeft.SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
        for (i = 0; i < kEdgeTiles; i++) {
            top[i].SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
            right[i].SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
            bottom[i].SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
            left[i].SetColor(props.color.r, props.color.g, props.color.b, props.color.a);
        }
        back.SetCornerColor(0, 0.322f, 0.616f, 0.733f, back.GetAlpha());
        back.SetCornerColor(1, 0.322f, 0.616f, 0.733f, back.GetAlpha());
        back.SetCornerColor(2, 0.0f, 0.031f, 0.259f, back.GetAlpha());
        back.SetCornerColor(3, 0.0f, 0.031f, 0.259f, back.GetAlpha());
        titleBar.SetCornerColor(0, 0.118f, 0.216f, 0.529f, titleBar.GetAlpha());
        titleBar.SetCornerColor(1, 0.118f, 0.216f, 0.529f, titleBar.GetAlpha());
        titleBar.SetCornerColor(2, 0.047f, 0.118f, 0.286f, titleBar.GetAlpha());
        titleBar.SetCornerColor(3, 0.047f, 0.118f, 0.286f, titleBar.GetAlpha());

        SHADOW(back) = SHADOW(*this);
        SHADOW(titleBar) = SHADOW(*this);
        SHADOW(topLeft) = SHADOW(*this);
        SHADOW(topRight) = SHADOW(*this);
        SHADOW(bottomRight) = SHADOW(*this);
        SHADOW(bottomLeft) = SHADOW(*this);
        for (i = 0; i < kEdgeTiles; i++) {
            SHADOW(top[i]) = SHADOW(*this);
            SHADOW(right[i]) = SHADOW(*this);
            SHADOW(bottom[i]) = SHADOW(*this);
            SHADOW(left[i]) = SHADOW(*this);
        }
    }
    title.SetPivot(titlePivot.x, titlePivot.y);
    title.SetPos(props.width * titlePivot.x, props.height * titlePivot.y);
    title.SetMaxSize(back.props.width, back.props.height);
    if (!props.textures) title.SetMaxSize(props.width, props.height);
}

// Width of a corner image; gives the top left corner its texture first.
float WindowFrame::GetBorderWidth()
{
    topLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
    return (float)topLeft.props.imageWidth;
}

float WindowFrame::GetBorderHeight()
{
    topLeft.SetTexture(props.textures, props.image + 1, 0, 1, 1);
    return (float)topLeft.props.imageHeight;
}

float WindowFrame::GetTitleBarHeight() { return title.GetLineHeight(); }
