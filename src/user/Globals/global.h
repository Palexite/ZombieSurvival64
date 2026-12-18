#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "data/maps_def.h"
#include "data/chars_def.h"
#include "UI/Panel.h"

#include "baseobject.h"

namespace P64::User {
extern uint8_t flags;
// 1 = Human, 0 = Zombie
extern uint8_t portTeam;
extern data::maps::mapDef mapSelected;
extern std::vector<UI::Panel*> panels;

extern void addPanel(UI::Panel* panel);

}