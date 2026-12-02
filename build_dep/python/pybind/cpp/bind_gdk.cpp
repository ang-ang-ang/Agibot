#define PYBIND11_DETAILED_ERROR_MESSAGES
#include <pybind11/pybind11.h>

namespace py = pybind11;

void bind_types(py::module& m);
void bind_robot(py::module& m);
void bind_camera(py::module& m);
void bind_imu(py::module& m);
void bind_lidar(py::module& m);
void bind_ultrasonic_radars(py::module& m);
void bind_dataview(py::module& m);
void bind_clock(py::module& m);
void bind_map(py::module& m);
void bind_slam(py::module& m);
void bind_pnc(py::module& m);
void bind_tf(py::module& m);
void bind_common(py::module& m);
void bind_bundle(py::module& m);
void bind_expr_api(py::module& m);
void bind_interaction(py::module& m);
void bind_dds(py::module& m);

PYBIND11_MODULE(agibot_gdk, m) {
  bind_types(m);
  bind_robot(m);
  bind_camera(m);
  bind_imu(m);
  bind_lidar(m);
  bind_ultrasonic_radars(m);
  bind_dataview(m);
  bind_clock(m);
  bind_map(m);
  bind_slam(m);
  bind_pnc(m);
  bind_tf(m);
  bind_common(m);
  bind_bundle(m);
  bind_expr_api(m);
  bind_interaction(m);
  bind_dds(m);
}
