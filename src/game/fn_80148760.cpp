#include "port/types.h"
extern "C" char gEvents[];
extern "C" int fn_801150AC(char*, int);
extern "C" int fn_8011B814(char*, int, char*);
extern "C" void fn_8011BDD8(char*, int);
extern "C" void fn_80086FA8(char*, char*);
extern "C" void CEventDispatcher_Send(char*, int, GP(char)*, char*, char*);
extern "C" void ShowPlaceObject_80148760(char* p, int pa4) { if (fn_801150AC(PORT_F(GP(char), p, 0), pa4)) { char* g = PORT_F(GP(char), p, 0); char* x = 0; char* c = PORT_F(GP(char), g, 0x64dc); if (c) x = PORT_F(GP(char), c, 0x4f0); fn_8011B814(PORT_F(GP(char), g, 0x5bf8), PORT_F(S32, PORT_F(GP(char), g, 0x5bf8), 0x1c0), x); } else { fn_8011BDD8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0); char* g = PORT_F(GP(char), p, 0); fn_80086FA8(PORT_F(GP(char), g, 0x64dc), g); GP(char) t = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x64dc); CEventDispatcher_Send(gEvents, 0x20007, &t, PORT_F(GP(char), p, 0), t ? t + 0x194 : 0); } }
