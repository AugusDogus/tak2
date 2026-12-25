#ifndef GAME_INLINE_MENU_H
#define GAME_INLINE_MENU_H
// Names of the classes of the text menus, and how they make a new entry.
#include "game/text_menu.h"

inline const char* EzNode::GetTypeName() { return "EzNode"; }
inline EzNode* EzNode::Create() { return new EzNode; }
inline const char* BaseMenu::GetTypeName() { return "BaseMenu"; }
inline EzNode* BaseMenu::Create() { return new BaseMenu; }
inline const char* GameMenu::GetTypeName() { return "GameMenu"; }
inline EzNode* GameMenu::Create() { return new GameMenu; }
inline const char* DebugMenu::GetTypeName() { return "DebugMenu"; }
inline EzNode* DebugMenu::Create() { return new DebugMenu; }

#endif
