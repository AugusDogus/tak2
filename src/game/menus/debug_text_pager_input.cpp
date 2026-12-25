// DebugTextPager: showing and hiding, and the default input handlers that hand the pad on to the menu actions.
#define OWNS_802D9814
#include "game/functions.h"
#include "game/menu.h"

void DebugTextPager::Show()
{
    visible = 1;
    OnShow();
}

void DebugTextPager::Hide()
{
    visible = 0;
    OnHide();
}

void DebugTextPager::OnStickUp() { OnUp(); }
void DebugTextPager::OnStickDown() { OnDown(); }
void DebugTextPager::OnStickLeft() { OnLeft(); }
void DebugTextPager::OnStickRight() { OnRight(); }

// Pad buttons, as MainMenuBase::PollInput assigns them.
void DebugTextPager::DebugTextPager_v15() { OnCancel(); }               // Y
void DebugTextPager::DebugTextPager_v16() {}                            // X
void DebugTextPager::DebugTextPager_v17() { OnCancel(); }               // B
void DebugTextPager::DebugTextPager_v18() { OnSelect(); }               // A
void DebugTextPager::DebugTextPager_v19() { DebugTextPager_v27(); }     // START
void DebugTextPager::DebugTextPager_v20() { DebugTextPager_v28(); }     // pad key 14

// Actions, for the menus to override.
void DebugTextPager::OnUp() {}
void DebugTextPager::OnDown() {}
void DebugTextPager::OnLeft() {}
void DebugTextPager::OnRight() {}
void DebugTextPager::OnSelect() {}
void DebugTextPager::OnCancel() {}
void DebugTextPager::DebugTextPager_v27() {}
void DebugTextPager::DebugTextPager_v28() {}
void DebugTextPager::OnShow() {}
void DebugTextPager::OnHide() {}
