#include "port/types.h"
extern "C" {
int EventNameRegistry__Insert(int, int, int);
}
extern "C" void EventAddName(int pa3, int pa4, int pa5) { EventNameRegistry__Insert(pa3, pa4, pa5); }
