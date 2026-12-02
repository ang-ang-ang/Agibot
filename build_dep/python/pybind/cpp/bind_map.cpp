#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_map(py::module& m) {
  py::class_<agibot::gdk::Map>(m, "Map")
      .def(py::init<>())
      .def("get_map",
           [](agibot::gdk::Map& self, uint8_t map_id) {
             agibot::gdk::MapInfo map_info;
             auto res = self.GetMap(map_id, map_info);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetMap failed");
             }
             return map_info;
           })
      .def("get_curr_map",
           [](agibot::gdk::Map& self) {
             agibot::gdk::MapName map_name;
             auto res = self.GetCurrMap(map_name);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetCurrMap failed");
             }
             return map_name;
           })
      .def("get_all_map",
           [](agibot::gdk::Map& self) {
             std::vector<agibot::gdk::MapName> map_names;
             auto res = self.GetAllMap(map_names);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetAllMap failed");
             }
             return map_names;
           })
      .def("switch_map",
           [](agibot::gdk::Map& self, uint8_t map_id) {
             auto res = self.SwitchMap(map_id);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("SwitchMap failed");
             }
           })
      .def("remove_map", [](agibot::gdk::Map& self, uint8_t map_id) {
        auto res = self.RemoveMap(map_id);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("RemoveMap failed");
        }
      });
}
