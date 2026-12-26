#pragma once
#include "esphome/core/component.h"
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/core/log.h"

namespace esphome::status_tile {

// Bepaalt de domeinspecifieke Home Assistant-service voor een tap-actie.
static const char *service_for(const char *entity, const char *state) {
  auto is = [&](const char *domain) { return std::strncmp(entity, domain, std::strlen(domain)) == 0; };
  auto now = [&](const char *word) { return std::strcmp(state, word) == 0; };

  if (is("switch.")) return "switch.toggle";
  if (is("input_boolean.")) return "input_boolean.toggle";
  if (is("light.")) return "light.toggle";
  if (is("fan.")) return "fan.toggle";
  if (is("lock.")) return (now("unlocked") || now("open")) ? "lock.lock" : "lock.unlock";
  if (is("cover.")) return (now("open") || now("opening")) ? "cover.close_cover" : "cover.open_cover";
  return nullptr;
}

// The plugin: one tile type, "status", any number of times on a screen, each with its own entity.
class StatusTilePlugin : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
};

}  // namespace esphome::status_tile
