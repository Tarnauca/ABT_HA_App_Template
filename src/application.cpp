#include <Arduino.h>
#include "abt_application.h"
#include "app_components.h"

bool application::setup(ComponentRegistry& components) {
  if (!app::registerComponents(components)) return false;
  app::getSwitch().onChange([](bool on) {
    Serial.println(on ? F("Starter switch ON") : F("Starter switch OFF"));
    return true;
  });
  app::getButton().onPress([] {
    if (!app::getSwitch().toggle()) Serial.println(F("Switch change rejected"));
  });
  return true;
}
