#include <pybind11/pybind11.h>
#include "gdk/gdk.h"             

namespace py = pybind11;

void bind_clock(py::module & m)
{
    m.doc() = "agibot gdk python bindings";
    py::class_<agibot::gdk::Clock>(m, "Clock")
        .def_static("now_ns", &agibot::gdk::Clock::NowNs,
                    "Return monotonic timestamp in nanoseconds (uint64_t)")
        .def_static("now_sec", &agibot::gdk::Clock::NowSec,
                    "Return monotonic timestamp in seconds (double)");
}