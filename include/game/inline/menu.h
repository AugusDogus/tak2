#ifndef GAME_INLINE_MENU_H
#define GAME_INLINE_MENU_H
// Names of the classes of the text menus.
#include "game/menu.h"

inline const char* EzNode::GetTypeName() { return "EzNode"; }
inline const char* BaseMenu::GetTypeName() { return "BaseMenu"; }
inline const char* GameMenu::GetTypeName() { return "GameMenu"; }
inline const char* DebugMenu::GetTypeName() { return "DebugMenu"; }

#endif
