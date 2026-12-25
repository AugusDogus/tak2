// FullScreenMenu: showing and hiding, and the default input handlers that hand the pad on to the menu actions.
#include "game/functions.h"
#include "game/menu.h"

void FullScreenMenu::Show()
{
    visible = 1;
    OnShow();
}

void FullScreenMenu::Hide()
{
    visible = 0;
    OnHide();
}

void FullScreenMenu::OnStickUp() { OnUp(); }
void FullScreenMenu::OnStickDown() { OnDown(); }
void FullScreenMenu::OnStickLeft() { OnLeft(); }
void FullScreenMenu::OnStickRight() { OnRight(); }

// Pad buttons, as MainMenuBase::PollInput assigns them.
void FullScreenMenu::OnButtonY() { OnCancel(); }               // Y
void FullScreenMenu::OnButtonX() {}                            // X
void FullScreenMenu::OnButtonB() { OnCancel(); }               // B
void FullScreenMenu::OnButtonA() { OnSelect(); }               // A
void FullScreenMenu::OnButtonStart() { OnStart(); }     // START
void FullScreenMenu::OnButtonSelect() { OnSelectKey(); }     // PADKEY_SELECT

// Actions, for the menus to override.
void FullScreenMenu::OnUp() {}
void FullScreenMenu::OnDown() {}
void FullScreenMenu::OnLeft() {}
void FullScreenMenu::OnRight() {}
void FullScreenMenu::OnSelect() {}
void FullScreenMenu::OnCancel() {}
void FullScreenMenu::OnStart() {}
void FullScreenMenu::OnSelectKey() {}
void FullScreenMenu::OnShow() {}
void FullScreenMenu::OnHide() {}
