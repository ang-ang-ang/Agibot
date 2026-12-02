#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "gdk/gdk.h"

namespace py = pybind11;

void bind_tf(py::module& m) {
  m.doc() = "agibot gdk python bindings";
  py::class_<agibot::gdk::TF>(m, "TF")
      .def(py::init<>())
      .def(
          "get_all_tf_from_base_link",
          [](agibot::gdk::TF& self) {
            std::vector<agibot::gdk::TransformStamped> transforms;
            auto res = self.GetAllTfFromBaseLink(transforms);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return transforms;
            } else {
              throw std::runtime_error("Failed to get all tf from base link");
            }
          },
          "Get all transforms from base link")
      .def(
          "get_tf_from_base_link",
          [](agibot::gdk::TF& self, const std::string& child_frame_id) {
            agibot::gdk::Transform transform;
            auto res = self.GetTfFromBaseLink(child_frame_id, transform);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return transform;
            } else {
              throw std::runtime_error("Failed to get tf from base link");
            }
          },
          "Get transform from base link", py::arg("child_frame_id"))
      .def(
          "get_tf_from_sensor",
          [](agibot::gdk::TF& self,
             const agibot::gdk::SensorExtrinsicType& sensor_extrinsic_type) {
            agibot::gdk::Transform transform;
            auto res = self.GetTfFromSensor(sensor_extrinsic_type, transform);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return transform;
            } else {
              throw std::runtime_error("Failed to get tf from sensor");
            }
          },
          "Get transform from sensor", py::arg("sensor_extrinsic_type"))
      .def(
          "lookup_transform_latest",
          [](agibot::gdk::TF& self, const std::string& target_frame,
             const std::string& source_frame, bool return_timestamp = false) {
            agibot::gdk::Transform transform;
            uint64_t timestamp_ns = 0;
            auto res = self.LookupTransformLatest(
                target_frame, source_frame, transform,
                return_timestamp ? &timestamp_ns : nullptr);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              if (return_timestamp) {
                return py::make_tuple(transform, timestamp_ns);
              } else {
                return py::make_tuple(transform, py::none());
              }
            } else {
              throw std::runtime_error("Failed to lookup latest transform");
            }
          },
          "Lookup latest transform between two frames",
          py::arg("target_frame"), py::arg("source_frame"),
          py::arg("return_timestamp") = false)
      .def(
          "lookup_transform",
          [](agibot::gdk::TF& self, const std::string& target_frame,
             const std::string& source_frame, uint64_t time_ns) {
            agibot::gdk::Transform transform;
            auto res =
                self.LookupTransform(target_frame, source_frame, time_ns, transform);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return transform;
            } else {
              throw std::runtime_error("Failed to lookup transform at time");
            }
          },
          "Lookup transform between two frames at specific time (supports "
          "interpolation)",
          py::arg("target_frame"), py::arg("source_frame"), py::arg("time_ns"))
      .def(
          "can_transform",
          [](agibot::gdk::TF& self, const std::string& target_frame,
             const std::string& source_frame) {
            return self.CanTransform(target_frame, source_frame);
          },
          "Check if transform exists between two frames",
          py::arg("target_frame"), py::arg("source_frame"))
      .def(
          "get_all_frame_names",
          [](agibot::gdk::TF& self) { return self.GetAllFrameNames(); },
          "Get all frame names")
      .def(
          "get_latest_timestamp",
          [](agibot::gdk::TF& self, const std::string& frame_id) {
            uint64_t timestamp_ns = 0;
            auto res = self.GetLatestTimestamp(frame_id, timestamp_ns);
            if (res == agibot::gdk::GDKRes::kSuccess) {
              return timestamp_ns;
            } else {
              throw std::runtime_error("Failed to get latest timestamp");
            }
          },
          "Get latest timestamp for a specific frame", py::arg("frame_id"))
      .def(
          "clear", [](agibot::gdk::TF& self) { self.Clear(); },
          "Clear all cached transforms");
}