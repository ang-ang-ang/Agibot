#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "common/data_view.h"

namespace py = pybind11;

void bind_dataview(py::module& m) {
  py::enum_<agibot::gdk::DataView::OwnershipType>(m, "OwnershipType")
      .value("OWNED", agibot::gdk::DataView::OwnershipType::OWNED)
      .value("BORROWED", agibot::gdk::DataView::OwnershipType::BORROWED)
      .export_values();

  py::class_<agibot::gdk::DataView>(m, "DataView")
      // 构造函数
      .def(py::init<>())
      .def(py::init<const void*, size_t>())
      .def(py::init<const std::vector<uint8_t>&>())
      .def(py::init<const agibot::gdk::DataView&>())

      // 数据访问方法
      .def("data", &agibot::gdk::DataView::data)
      .def("mutable_data", &agibot::gdk::DataView::mutable_data)
      .def("size", &agibot::gdk::DataView::size)

      // 所有权相关方法
      .def("is_owned", &agibot::gdk::DataView::IsOwned)
      .def("clone", &agibot::gdk::DataView::Clone)

      // 静态方法
      .def_static("create_owned_from", &agibot::gdk::DataView::CreateOwnedFrom)
      .def("assign_owned_data", &agibot::gdk::DataView::AssignOwnedData)

      // 属性访问
      .def_property_readonly("data_ptr", &agibot::gdk::DataView::data)
      .def_property_readonly("size", &agibot::gdk::DataView::size)
      .def_property_readonly("is_owned", &agibot::gdk::DataView::IsOwned)

      // 转换为numpy数组的方法
      .def("to_numpy",
           [](const agibot::gdk::DataView& self) -> py::object {
             if (self.data() && self.size() > 0) {
               return py::array_t<uint8_t>(
                   {static_cast<py::ssize_t>(self.size())},  // shape
                   {sizeof(uint8_t)},                        // stride
                   self.data(),                              // data pointer
                   py::cast(self));  // keep DataView alive
             }
             return py::array_t<uint8_t>();
           })

      // 从numpy数组创建DataView的静态方法
      .def_static(
          "from_numpy",
          [](py::array_t<uint8_t>& arr) -> agibot::gdk::DataView {
            auto buf = arr.request();
            if (buf.ndim != 1) {
              throw std::runtime_error("Number of dimensions must be 1");
            }
            return agibot::gdk::DataView::CreateOwnedFrom(buf.ptr, buf.size);
          })

      // 字符串表示
      .def("__repr__",
           [](const agibot::gdk::DataView& self) {
             return "DataView(size=" + std::to_string(self.size()) +
                    ", owned=" + std::to_string(self.IsOwned()) + ")";
           })

      // 长度方法（用于Python的len()函数）
      .def("__len__", &agibot::gdk::DataView::size)

      // 索引访问（只读）
      .def("__getitem__",
           [](const agibot::gdk::DataView& self, size_t index) -> uint8_t {
             if (index >= self.size()) {
               throw py::index_error("Index out of range");
             }
             return self.data()[index];
           })

      // 切片访问
      .def("__getitem__",
           [](const agibot::gdk::DataView& self,
              py::slice slice) -> agibot::gdk::DataView {
             size_t start, stop, step, slice_length;
             if (!slice.compute(self.size(), &start, &stop, &step,
                                &slice_length)) {
               throw py::error_already_set();
             }

             if (step != 1) {
               throw std::runtime_error("Step must be 1 for DataView slicing");
             }

             if (start >= self.size() || stop > self.size() || start >= stop) {
               return agibot::gdk::DataView();
             }

             return agibot::gdk::DataView(self.data() + start, stop - start);
           });
}
