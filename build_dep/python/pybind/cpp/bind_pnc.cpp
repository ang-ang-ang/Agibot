#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_pnc(py::module& m) {
  py::class_<agibot::gdk::Pnc>(m, "Pnc")
      .def(py::init<>())
      .def("normal_navi",
           [](agibot::gdk::Pnc& self, const agibot::gdk::NaviReq& navi_req) {
             auto res = self.NormalNavi(navi_req);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("NormalNavi failed");
             }
           })
      .def("high_precision_navi",
           [](agibot::gdk::Pnc& self, const agibot::gdk::NaviReq& navi_req) {
             auto res = self.HighPrecisionNavi(navi_req);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("HighPrecisionNavi failed");
             }
           })
      .def("relative_move",
           [](agibot::gdk::Pnc& self, const agibot::gdk::NaviReq& navi_req) {
             auto res = self.RelativeMove(navi_req);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("RelativeMove failed");
             }
           })
      .def("cancel_task",
           [](agibot::gdk::Pnc& self, uint32_t task_id) {
             auto res = self.CancelTask(task_id);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("CancelTask failed");
             }
           })
      .def("pause_task",
           [](agibot::gdk::Pnc& self, uint32_t task_id) {
             auto res = self.PauseTask(task_id);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("PauseTask failed");
             }
           })
      .def("resume_task",
           [](agibot::gdk::Pnc& self, uint32_t task_id) {
             auto res = self.ResumeTask(task_id);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("ResumeTask failed");
             }
           })
      .def("get_task_state",
           [](agibot::gdk::Pnc& self) {
             agibot::gdk::PNCTaskState task_state;
             auto res = self.GetTaskState(task_state);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("GetTaskState failed");
             }
             return task_state;
           })
      .def("move_chassis",
           [](agibot::gdk::Pnc& self, const agibot::gdk::Twist& twist) {
             auto res = self.MoveChassis(twist);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("MoveChassis failed");
             }
           })
      .def("request_chassis_control",
           [](agibot::gdk::Pnc& self, int32_t control_mode) {
             auto res = self.RequestChassisControl(control_mode);
             if (res != agibot::gdk::GDKRes::kSuccess) {
               throw std::runtime_error("RequestChassisControl failed");
             }
           });
}