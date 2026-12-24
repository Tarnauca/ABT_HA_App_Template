#pragma once
#include "components/push_button_component.h"
#include "components/ha_switch_component.h"

class ComponentRegistry;

namespace app {
PushButtonComponent& getButton();
HaSwitchComponent& getSwitch();
bool registerComponents(ComponentRegistry& components);
}
