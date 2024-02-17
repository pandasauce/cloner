#include <iostream>
#include "Cloner.h"

namespace Cloner {
void Cloner::clone(const json &src, json &dst, const ClonerOptions &options) {
  if (options.include_max_clients) {
    dst.at("RaceConfig").at("MaxClients") = src.at("RaceConfig").at("MaxClients");
  }
  if (options.include_cars) {
    dst.at("RaceConfig").at("Cars") = src.at("RaceConfig").at("Cars");
  }
  if (options.include_tyres) {
    dst.at("RaceConfig").at("LegalTyres") = src.at("RaceConfig").at("LegalTyres");
  }
  if (options.include_entry_lists) {
    if (!src.at("EntryList").empty() && src.at("EntryList").contains("CAR_0")) {
      dst.at("EntryList") = src.at("EntryList");
      bool src_is_new = src.at("EntryList").at("CAR_0").contains("CSPCarFlags");
      if (!src_is_new) {
        for (auto &it : dst.at("EntryList")) {
          it["ClassID"] = "00000000-0000-0000-0000-000000000000";
          it["ConnectAsSpectator"] = false;
          json csp_car_flags;
          csp_car_flags["allow_color_change"] = false;
          csp_car_flags["allow_immediate_refuel"] = false;
          csp_car_flags["allow_immediate_repair"] = false;
          csp_car_flags["allow_teleporting"] = false;
          csp_car_flags["block_joystick"] = false;
          csp_car_flags["block_keyboard"] = false;
          csp_car_flags["block_steering_wheel"] = false;
          csp_car_flags["force_headlights"] = false;
          it["CSPCarFlags"] = csp_car_flags;
          it["RaceNumber"] = 0;
        }
      }
    }
  }
  if (options.include_time_and_weather) {
    if (src.at("RaceConfig").at("Weather").size() != 1
        || dst.at("RaceConfig").at("Weather").size() != 1) {
      std::cerr << "More than one weather preset per race is not supported" << std::endl;
      throw std::exception{};
    }
    json src_weather = src.at("RaceConfig").at("Weather").at("WEATHER_0");
    json dst_weather = dst.at("RaceConfig").at("Weather").at("WEATHER_0");
    bool src_is_new = !src_weather.contains("CMGraphics") && src_weather.contains("PracticeGraphicsName")
        && src_weather.contains("TrackWetness");
    bool dst_is_new = !dst_weather.contains("CMGraphics") && dst_weather.contains("PracticeGraphicsName")
        && dst_weather.contains("TrackWetness");
    if (!dst_is_new) {
      std::cerr << "Destination race is not in the new format" << std::endl;
      throw std::exception{};
    }
    if (src_is_new) {
      dst.at("RaceConfig").at("Weather").at("WEATHER_0") =
          src.at("RaceConfig").at("Weather").at("WEATHER_0");
    } else {
      // Only clone the known-compatible fields
      clone_weather_subfield(src, dst, "BaseTemperatureAmbient");
      clone_weather_subfield(src, dst, "BaseTemperatureRoad");
      clone_weather_subfield(src, dst, "VariationAmbient");
      clone_weather_subfield(src, dst, "VariationRoad");
      clone_weather_subfield(src, dst, "Graphics");
      clone_weather_subfield(src, dst, "Graphics", "PracticeGraphicsName");
      clone_weather_subfield(src, dst, "WindBaseDirection");
      clone_weather_subfield(src, dst, "WindBaseSpeedMax");
      clone_weather_subfield(src, dst, "WindBaseSpeedMin");
      clone_weather_subfield(src, dst, "WindVariationDirection");
      clone_weather_subfield(src, dst, "CMWFXDate");
      clone_weather_subfield(src, dst, "CMWFXDateUnModified");
      clone_weather_subfield(src, dst, "CMWFXTimeMulti");
      clone_weather_subfield(src, dst, "CMWFXType");
      clone_weather_subfield(src, dst, "CMWFXDate", "CMWFXPracticeDate");
    }
  }
}

void Cloner::clone_weather_subfield(const json &src,
                                    json &dst,
                                    const std::string &src_key,
                                    const std::string &dst_key) {
  const std::string _dst_key = dst_key.empty() ? src_key : dst_key;
  dst.at("RaceConfig").at("Weather").at("WEATHER_0").at(_dst_key) =
      src.at("RaceConfig").at("Weather").at("WEATHER_0").at(src_key);
}
} // Cloner