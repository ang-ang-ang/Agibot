#pragma once

#include "common/types.h"

namespace agibot {
namespace gdk {

class MapImpl;

/// @class Map
/// @brief map management
/// @details provide map related functions
class Map {
 public:
  Map();
  ~Map();

  /// @brief get map
  /// @param map_id map id, input parameter
  /// @param map_info map info, output parameter
  /// @return GDKRes, success or error
  GDKRes GetMap(const uint8_t map_id, MapInfo& map_info);

  /// @brief get current using map
  /// @param map_name map name, output parameter
  /// @return GDKRes, success or error
  GDKRes GetCurrMap(MapName& map_name);

  /// @brief get all map
  /// @param map_names map names, output parameter
  /// @return GDKRes, success or error
  GDKRes GetAllMap(std::vector<MapName>& map_names);

  /// @brief switch map
  /// @param map_id map id, input parameter
  /// @return GDKRes, success or error
  GDKRes SwitchMap(const uint8_t map_id);

  /// @brief remove map
  /// @param map_id map id, input parameter
  /// @return GDKRes, success or error
  GDKRes RemoveMap(const uint8_t map_id);

 private:
  GDKRes Init();

  std::unique_ptr<agibot::gdk::MapImpl> map_impl_;
};
}  // namespace gdk
}  // namespace agibot
