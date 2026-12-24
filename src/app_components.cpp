#include "app_components.h"
#include "component_registry.h"
#include "pins.h"

namespace app {
PushButtonComponent& getButton() {
  static PushButtonComponent button(wiring::button);
  return button;
}

HaSwitchComponent& getSwitch() {
  static HaSwitchComponent control(false);
  return control;
}

bool registerComponents(ComponentRegistry& components) {
  return components.add(getButton()) &&
         components.addExposed(getSwitch(), "starter_switch", "Starter switch");
}
}
