#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <array>
#include <string>
#include <vector>

#include "common/types.h"
#include "gdk/expr_api.h"

namespace py = pybind11;
using namespace agibot::gdk;

namespace {

std::vector<std::vector<double>> to_vec2d_from_ndarray(
    const py::array_t<double>& arr) {
  std::vector<std::vector<double>> out;
  py::buffer_info info = arr.request();
  if (info.ndim == 2) {
    const auto rows = static_cast<size_t>(info.shape[0]);
    const auto cols = static_cast<size_t>(info.shape[1]);
    const double* data = static_cast<const double*>(info.ptr);
    out.resize(rows, std::vector<double>(cols));
    for (size_t i = 0; i < rows; ++i) {
      for (size_t j = 0; j < cols; ++j) {
        out[i][j] = data[i * cols + j];
      }
    }
  } else if (info.ndim == 1) {
    const auto cols = static_cast<size_t>(info.shape[0]);
    const double* data = static_cast<const double*>(info.ptr);
    std::vector<double> row(cols);
    for (size_t j = 0; j < cols; ++j) row[j] = data[j];
    out.emplace_back(std::move(row));
  }
  return out;
}

std::vector<const double*> to_T_ptrs_from_list(
    const py::list& T_list, std::vector<std::array<double, 16>>& storage) {
  std::vector<const double*> ptrs;
  ptrs.reserve(T_list.size());
  for (auto item : T_list) {
    if (item.is_none()) {
      ptrs.push_back(nullptr);
      continue;
    }
    py::array arr = py::cast<py::array>(item);
    py::buffer_info info = arr.request();
    if (info.ndim == 2 && info.shape[0] == 4 && info.shape[1] == 4) {
      std::array<double, 16> buf{};
      const double* data = static_cast<const double*>(info.ptr);
      for (int k = 0; k < 16; ++k) buf[k] = data[k];
      storage.emplace_back(buf);
      ptrs.push_back(storage.back().data());
    } else if (info.ndim == 1 && info.shape[0] == 16) {
      std::array<double, 16> buf{};
      const double* data = static_cast<const double*>(info.ptr);
      for (int k = 0; k < 16; ++k) buf[k] = data[k];
      storage.emplace_back(buf);
      ptrs.push_back(storage.back().data());
    } else {
      ptrs.push_back(nullptr);
    }
  }
  return ptrs;
}

std::array<double, 3> to_vec3(const py::object& seq) {
  std::array<double, 3> v{0.0, 0.0, 0.0};
  auto s = seq.cast<py::sequence>();
  if (s.size() >= 3) {
    v[0] = s[0].cast<double>();
    v[1] = s[1].cast<double>();
    v[2] = s[2].cast<double>();
  }
  return v;
}

}  // namespace

void bind_expr_api(py::module& m) {
  using AdapterExperimentalAPI = agibot::gdk::ExperimentalAPI;

  py::class_<AdapterExperimentalAPI>(m, "ExperimentalAPI")
      .def(py::init<>())
      .def(
          "publish_object_list",
          [](AdapterExperimentalAPI& self, py::array_t<double> predn,
             py::list T_list, py::object obb_extents, int camera_id,
             const std::string& frame_id, py::object timestamp, int kpt_num,
             bool include_keypoints) -> int {
            auto pred = to_vec2d_from_ndarray(predn);
            std::vector<std::array<double, 16>> T_storage;
            auto T_ptrs = to_T_ptrs_from_list(T_list, T_storage);
            auto obb = to_vec3(obb_extents);
            double ts = -1.0;
            if (!timestamp.is_none()) ts = timestamp.cast<double>();
            auto ec =
                self.PublishObjectList(pred, T_ptrs, obb, camera_id, frame_id,
                                       ts, kpt_num, include_keypoints);
            return static_cast<int>(ec);
          },
          py::arg("predn"), py::arg("T_list"), py::arg("obb_extents"),
          py::arg("camera_id"),
          py::arg("frame_id") = std::string("camera_head_front"),
          py::arg("timestamp") = py::none(), py::arg("kpt_num") = 13,
          py::arg("include_keypoints") = false)
      .def(
          "publish_object_list_from_poses",
          [](AdapterExperimentalAPI& self, py::list T_list,
             py::object obb_extents, int camera_id, const std::string& frame_id,
             py::object timestamp, py::object pose_conf) -> int {
            std::vector<std::array<double, 16>> T_storage;
            auto T_ptrs = to_T_ptrs_from_list(T_list, T_storage);
            auto obb = to_vec3(obb_extents);
            double ts = -1.0;
            if (!timestamp.is_none()) ts = timestamp.cast<double>();
            std::vector<double> conf;
            if (!pose_conf.is_none()) {
              auto seq = pose_conf.cast<py::sequence>();
              conf.reserve(seq.size());
              for (auto item : seq) conf.push_back(py::cast<double>(item));
            }
            auto ec = self.PublishObjectListFromPoses(T_ptrs, conf, obb,
                                                      camera_id, frame_id, ts);
            return static_cast<int>(ec);
          },
          py::arg("T_list"), py::arg("obb_extents"), py::arg("camera_id"),
          py::arg("frame_id") = std::string("camera_head_front"),
          py::arg("timestamp") = py::none(), py::arg("pose_conf") = py::none())
      .def(
          "publish_skill_response",
          [](AdapterExperimentalAPI& self, const std::string& frame_id,
             py::object timestamp_ns, uint32_t result, const std::string& uuid,
             const std::string& reason) -> int {
            SkillResponse resp;
            resp.frame_id = frame_id;
            resp.timestamp_ns =
                timestamp_ns.is_none() ? 0 : timestamp_ns.cast<uint64_t>();
            resp.result = result;
            resp.uuid = uuid;
            resp.reason = reason;
            auto ec = self.PublishSkillResponse(resp);
            return static_cast<int>(ec);
          },
          py::arg("frame_id") = std::string(""),
          py::arg("timestamp_ns") = py::none(), py::arg("result"),
          py::arg("uuid"), py::arg("reason") = std::string(""))
      .def(
          "publish_skill_state",
          [](AdapterExperimentalAPI& self, py::object timestamp_ns,
             const std::string& name, uint32_t state, uint32_t seq,
             const std::string& detail) -> int {
            SkillState st;
            st.timestamp_ns =
                timestamp_ns.is_none() ? 0 : timestamp_ns.cast<uint64_t>();
            st.name = name;
            st.state = state;
            st.seq = seq;
            st.detail = detail;
            auto ec = self.PublishSkillState(st);
            return static_cast<int>(ec);
          },
          py::arg("timestamp_ns") = py::none(), py::arg("name"),
          py::arg("state"), py::arg("seq") = 0,
          py::arg("detail") = std::string(""))
      .def(
          "get_last_skill_request",
          [](AdapterExperimentalAPI& self,
             const std::string& skill_name) -> py::object {
            SkillRequest req{};
            if (!self.GetLastSkillRequest(skill_name, req)) {
              return py::none();
            }
            py::dict d;
            d["timestamp_ns"] = py::int_(req.timestamp_ns);
            d["skill_name"] = py::str(req.skill_name);
            d["command"] = py::int_(req.command);
            d["command_source"] = py::str(req.command_source);
            d["params_json"] = py::str(req.params_json);
            d["uuid"] = py::str(req.uuid);
            d["detail"] = py::str(req.detail);
            d["timeout"] = py::float_(req.timeout);
            return std::move(d);
          },
          py::arg("skill_name"));

  m.def(
      "publish_object_list",
      [](py::array_t<double> predn, py::list T_list, py::object obb_extents,
         int camera_id, const std::string& frame_id, py::object timestamp,
         int kpt_num, bool include_keypoints) -> int {
        auto pred = to_vec2d_from_ndarray(predn);
        std::vector<std::array<double, 16>> T_storage;
        auto T_ptrs = to_T_ptrs_from_list(T_list, T_storage);
        auto obb = to_vec3(obb_extents);
        double ts = -1.0;
        if (!timestamp.is_none()) ts = timestamp.cast<double>();
        AdapterExperimentalAPI js;
        auto ec = js.PublishObjectList(pred, T_ptrs, obb, camera_id, frame_id,
                                       ts, kpt_num, include_keypoints);
        return static_cast<int>(ec);
      },
      py::arg("predn"), py::arg("T_list"), py::arg("obb_extents"),
      py::arg("camera_id"),
      py::arg("frame_id") = std::string("camera_head_front"),
      py::arg("timestamp") = py::none(), py::arg("kpt_num") = 13,
      py::arg("include_keypoints") = false);

  m.def(
      "publish_object_list_from_poses",
      [](py::list T_list, py::object obb_extents, int camera_id,
         const std::string& frame_id, py::object timestamp,
         py::object pose_conf) -> int {
        std::vector<std::array<double, 16>> T_storage;
        auto T_ptrs = to_T_ptrs_from_list(T_list, T_storage);
        auto obb = to_vec3(obb_extents);
        double ts = -1.0;
        if (!timestamp.is_none()) ts = timestamp.cast<double>();
        std::vector<double> conf;
        if (!pose_conf.is_none()) {
          auto seq = pose_conf.cast<py::sequence>();
          conf.reserve(seq.size());
          for (auto item : seq) conf.push_back(py::cast<double>(item));
        }
        AdapterExperimentalAPI js;
        auto ec = js.PublishObjectListFromPoses(T_ptrs, conf, obb, camera_id,
                                                frame_id, ts);
        return static_cast<int>(ec);
      },
      py::arg("T_list"), py::arg("obb_extents"), py::arg("camera_id"),
      py::arg("frame_id") = std::string("camera_head_front"),
      py::arg("timestamp") = py::none(), py::arg("pose_conf") = py::none());
}
