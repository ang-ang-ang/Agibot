#include <pybind11/pybind11.h>

#include "gdk/gdk.h"

namespace py = pybind11;

void bind_common(py::module& m) {
  m.def("gdk_init", &agibot::gdk::GDKInit);
  m.def("gdk_release", &agibot::gdk::GDKRelease);
}