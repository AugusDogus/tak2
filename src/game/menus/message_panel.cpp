// The two kinds of MenuPanel with text in them: MessagePanel (a message and a button) and TextPanel (eight texts and
// four buttons).
#define OWNS_802D04E0
#include "game/functions.h"
#include "game/menu.h"

// ---- MessagePanel ----

MessagePanel::MessagePanel()
{
    frame.AddChild(&message);
    frame.AddChild(&button);
}

// MessagePanel::Reset: the panel in the middle of the screen, with a light yellow title and message.
extern "C" void MessagePanel__Reset(MessagePanel* self)
{
    self->MenuPanel::Reset();
    self->message.Reset();
    self->SetSize(320.0f, 256.0f);
    self->SetPivot(0.5f, 0.5f);
    self->SetScreenPos(0.5f, 0.5f);
    self->SetColor(0.0f, 0.0f, 0.7f, 0.4f);
    self->backFrame.SetColor(1.0f, 1.0f, 0.6f, 1.0f);
    self->SetTitleColor(1.0f, 1.0f, 0.6f, 1.0f);
    self->SetTitleStyle(75.0f, 0.0f, 0.5f);
    self->SetTitleShadow(1, 255, 2, 2);
    self->SetMessageColor(1.0f, 1.0f, 0.6f, 1.0f);
    self->SetMessageStyle(40.0f, 0.0f);
    self->SetMessageShadow(0, 255, 2, 2);
}

void MessagePanel::SetMessage(const char* text)
{
    message.SetText(text);
}

void MessagePanel::SetMessageStyle(float height, float spacing)
{
    message.SetLineHeight(height);
    message.SetSpacing(spacing);
}

void MessagePanel::SetMessageColor(float r, float g, float b, float a)
{
    message.SetColor(r, g, b, a);
}

void MessagePanel::SetMessageShadow(int on, int alpha, int x, int y)
{
    message.SetShadow(on, alpha, x, y);
    button.icon.SetShadow(on, alpha, x, y);
    button.label.SetShadow(on, alpha, x, y);
}

void MessagePanel::SetButton(const char* text, void* textures, int image)
{
    button.SetHint(text, textures, image, image);
    button.SetPivot(0.5f, 0.5f);
}

void MessagePanel::SetButtonStyle(float height, float spacing)
{
    button.label.SetLineHeight(height);
    button.label.SetSpacing(spacing);
}

// Centres the message in the space inside the border and below the title, and puts the button on the lower edge.
void MessagePanel::UpdateSprites()
{
    MenuPanel::UpdateSprites();
    float borderW = frame.GetBorderWidth();
    float borderH = frame.GetBorderHeight();
    float titleH = frame.title.GetLineHeight();
    float h = props.height - (borderH + borderH) - titleH * 0.8f;
    float w = props.width - (borderW + borderW);
    message.SetPivot(0.5f, 0.5f);
    message.SetPos(w * 0.5f + borderW, h * 0.5f + titleH);
    message.SetMaxSize(0.0f, h);
    message.SetWrapWidth(w);
    message.SetJustify(0.5f);
    button.SetPivot(0.5f, 1.0f);
    button.SetPos(w * 0.25f + borderW, props.height);
}

// ---- TextPanel ----

TextPanel::TextPanel()
{
    int i;
    for (i = 0; i < 8; i++) frame.AddChild(&texts[i]);
    for (i = 0; i < 4; i++) frame.AddChild(&buttons[i]);
}

// TextPanel::Reset: as for a MessagePanel, all buttons in the upper left corner.
extern "C" void TextPanel__Reset(TextPanel* self)
{
    int i;
    self->MenuPanel::Reset();
    for (i = 0; i < 8; i++) self->texts[i].Reset();
    self->SetSize(320.0f, 256.0f);
    self->SetPivot(0.5f, 0.5f);
    self->SetScreenPos(0.5f, 0.5f);
    self->SetColor(0.0f, 0.0f, 0.7f, 0.4f);
    self->backFrame.SetColor(1.0f, 1.0f, 0.6f, 1.0f);
    self->SetTitleColor(1.0f, 1.0f, 0.6f, 1.0f);
    self->SetTitleStyle(75.0f, 0.0f, 0.5f);
    self->SetTitleShadow(1, 255, 2, 2);
    for (i = 0; i <= 7; i++) {
        self->SetTextColor(i, 1.0f, 1.0f, 0.6f, 1.0f);
        self->SetTextStyle(i, 40.0f, 0.0f);
        self->SetTextShadow(i, 0, 255, 2, 2);
    }
    for (i = 0; i <= 3; i++) {
        self->SetButtonPos(i, 0.0f, 0.0f);
        self->SetButtonPivot(i, 0.5f, 1.0f);
    }
}

void TextPanel::SetText(int i, const char* text)
{
    texts[i].SetText(text);
}

void TextPanel::SetTextStyle(int i, float height, float spacing)
{
    texts[i].SetLineHeight(height);
    texts[i].SetSpacing(spacing);
}

void TextPanel::SetTextColor(int i, float r, float g, float b, float a)
{
    texts[i].SetColor(r, g, b, a);
}

void TextPanel::SetTextShadow(int i, int on, int alpha, int x, int y)
{
    texts[i].SetShadow(on, alpha, x, y);
}

void TextPanel::SetButtonShadow(int i, int on, int alpha, int x, int y)
{
    buttons[i].icon.SetShadow(on, alpha, x, y);
    buttons[i].label.SetShadow(on, alpha, x, y);
}

void TextPanel::SetButton(int i, const char* text, void* textures, int image)
{
    buttons[i].SetHint(text, textures, image, image);
    buttons[i].SetPivot(0.5f, 0.5f);
}

void TextPanel::SetButtonStyle(float height, float spacing)
{
    for (int i = 0; i < 4; i++) {
        buttons[i].label.SetLineHeight(height);
        buttons[i].label.SetSpacing(spacing);
    }
}

void TextPanel::SetButtonPos(int i, float x, float y)
{
    buttons[i].SetPos(x, y);
}

void TextPanel::SetButtonPivot(int i, float x, float y)
{
    buttons[i].SetPivot(x, y);
}

// Centres every text in the space inside the border and below the title: they all lie at the same place.
void TextPanel::UpdateSprites()
{
    MenuPanel::UpdateSprites();
    float borderW = frame.GetBorderWidth();
    float borderH = frame.GetBorderHeight();
    float titleH = frame.title.GetLineHeight();
    float h = props.height - (borderH + borderH) - titleH * 0.8f;
    float w = props.width - (borderW + borderW);
    for (int i = 0; i < 8; i++) {
        texts[i].SetPivot(0.5f, 0.5f);
        texts[i].SetPos(w * 0.5f + borderW, h * 0.5f + titleH);
        texts[i].SetMaxSize(0.0f, h);
        texts[i].SetWrapWidth(w);
        texts[i].SetJustify(0.5f);
    }
}
