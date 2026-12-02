#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_slam(py::module& m) {
  py::class_<agibot::gdk::Slam>(m, "Slam")
      .def(py::init<>())
      .def("start_mapping",
           [](agibot::gdk::Slam& self) {
             auto res = self.StartMapping();
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("StartMapping failed");
             }
           })
      .def("stop_mapping",
           [](agibot::gdk::Slam& self) {
             auto res = self.StopMapping();
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("StopMapping failed");
             }
           })
      .def("cancel_mapping",
           [](agibot::gdk::Slam& self) {
             auto res = self.CancelMapping();
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("StopMapping failed");
             }
           })
      .def("record_spec_loc",
           [](agibot::gdk::Slam& self) {
             auto res = self.RecordSpecLoc();
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("RecordSpecLoc failed");
             }
           })
      .def("get_odom_info",
           [](agibot::gdk::Slam& self) {
             agibot::gdk::OdomInfo odom_info;
             auto res = self.GetOdomInfo(odom_info);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetOdomInfo failed");
             }
             return odom_info;
           })
      .def("get_slam_state",
           [](agibot::gdk::Slam& self) {
             uint32_t state;
             auto res = self.GetSlamState(state);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetSlamState failed");
             }
             return state;
           })
      .def("get_curr_pose", [](agibot::gdk::Slam& self) {
        agibot::gdk::Pose pose;
        auto res = self.GetCurrPose(pose);
        if (res != agibot::gdk::GDKRes::kSuccess) {
          throw std::runtime_error("GetCurrPose failed");
        }
        return pose;
      });
}