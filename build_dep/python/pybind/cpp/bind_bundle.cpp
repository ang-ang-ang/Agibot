#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/pytypes.h>
#include <pybind11/numpy.h>

#include "gdk/gdk.h"
#include "gdk/bundle.h"

namespace py = pybind11;

void bind_bundle(py::module& m) {
  // Bind BundleDType enum
  py::enum_<agibot::gdk::BundleDType>(m, "BundleDType")
      .value("FLOAT16", agibot::gdk::BundleDType::FLOAT16)
      .value("FLOAT32", agibot::gdk::BundleDType::FLOAT32)
      .value("FLOAT64", agibot::gdk::BundleDType::FLOAT64)
      .value("INT8", agibot::gdk::BundleDType::INT8)
      .value("INT16", agibot::gdk::BundleDType::INT16)
      .value("INT32", agibot::gdk::BundleDType::INT32)
      .value("INT64", agibot::gdk::BundleDType::INT64)
      .value("UINT8", agibot::gdk::BundleDType::UINT8)
      .value("UINT16", agibot::gdk::BundleDType::UINT16)
      .value("UINT32", agibot::gdk::BundleDType::UINT32)
      .value("UINT64", agibot::gdk::BundleDType::UINT64)
      .value("STRING", agibot::gdk::BundleDType::STRING)
      .export_values();

  // Bind BundleTensor
  py::class_<agibot::gdk::BundleTensor>(m, "BundleTensor")
      .def(py::init<>())
      .def_readwrite("dtype", &agibot::gdk::BundleTensor::dtype)
      .def_readwrite("shape", &agibot::gdk::BundleTensor::shape)
      .def_property_readonly(
        "data",
        [](const agibot::gdk::BundleTensor& self) -> py::object {
          return py::array_t<uint8_t>(
              {static_cast<py::ssize_t>(self.data_view.size())},  // shape
              {sizeof(uint8_t)},                                  // stride
              self.data_view.data(),  // data pointer
              py::cast(self));        // keep CosineDataPacket alive
        });
        
  // Bind BundleData
  py::class_<agibot::gdk::BundleData, std::shared_ptr<agibot::gdk::BundleData>>(m, "BundleData")
      .def(py::init<>())
      .def_readonly("timestamp_ns", &agibot::gdk::BundleData::timestamp_ns)
      .def_property_readonly(
          "bundle_info",
          [](const agibot::gdk::BundleData& self) {
            py::dict d;
            for (const auto& kv : self.bundle_info) {
              d[py::str(kv.first)] = py::cast(kv.second);
            }
            return d;
          });

  // Bind Bundle facade
  py::class_<agibot::gdk::Bundle>(m, "Bundle")
      .def(py::init<>())
      .def("get_latest_bundle",
           [](agibot::gdk::Bundle& self, float timeout_ms) {
             std::shared_ptr<agibot::gdk::BundleData> bundle =
                 std::make_shared<agibot::gdk::BundleData>();
             auto res = self.GetLatestBundle(timeout_ms, bundle);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return bundle;
             }
             throw std::runtime_error("Failed to get latest bundle");
           })
      .def("get_nearest_bundle",
           [](agibot::gdk::Bundle& self, uint64_t timestamp_ns, float timeout_ms) {
             std::shared_ptr<agibot::gdk::BundleData> bundle =
                 std::make_shared<agibot::gdk::BundleData>();
             auto res = self.GetNearestBundle(timestamp_ns, timeout_ms, bundle);
             if (res == agibot::gdk::GDKRes::kSuccess) {
               return bundle;
             }
             throw std::runtime_error("Failed to get nearest bundle");
           })
      .def("close", &agibot::gdk::Bundle::Close);
}


