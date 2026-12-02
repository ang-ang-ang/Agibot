#include <pybind11/functional.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <functional>
#include <future>
#include <memory>
#include <string>

#include "common/dds.h"
#include "common/py_dds.h"
#define PYBIND11_DETAILED_ERROR_MESSAGES

namespace py = pybind11;
using namespace agibot::gdk;

// 工厂函数：创建 Subscriber（释放 GIL 以避免死锁）
static std::shared_ptr<PySubscriber> create_subscriber(const std::string& topic, const std::string& message_type, const QoS& qos) {
    py::gil_scoped_release release;
    return std::make_shared<PySubscriber>(topic, message_type, qos);
}

// 工厂函数：创建 Service（释放 GIL 以避免死锁）
static std::shared_ptr<PyService> create_service(const std::string& service_name, const std::string& request_type, const std::string& response_type, const QoS& qos) {
    py::gil_scoped_release release;
    return std::make_shared<PyService>(service_name, request_type, response_type, qos);
}

void bind_dds(py::module& m) {
  // bind RegisterPythonMessage
  m.def("RegisterPythonMessage", &RegisterPythonMessage, py::arg("proto_str"));

  py::enum_<agibot::gdk::QoSHistory>(m, "QoSHistory")
      .value("kKeepLast", agibot::gdk::QoSHistory::kKeepLast)
      .value("kKeepAll", agibot::gdk::QoSHistory::kKeepAll)
      .export_values();

  py::enum_<agibot::gdk::QoSReliability>(m, "QoSReliability")
      .value("kBestEffort", agibot::gdk::QoSReliability::kBestEffort)
      .value("kReliable", agibot::gdk::QoSReliability::kReliable)
      .export_values();

  py::enum_<agibot::gdk::QoSDurability>(m, "QoSDurability")
      .value("kVolatile", agibot::gdk::QoSDurability::kVolatile)
      .value("kTransientLocal", agibot::gdk::QoSDurability::kTransientLocal)
      .value("kTransientLocalAll",
             agibot::gdk::QoSDurability::kTransientLocalAll)
      .export_values();

  py::class_<agibot::gdk::QoS>(m, "QoS")
      .def(py::init<>())
      .def_readwrite("history", &agibot::gdk::QoS::history)
      .def_readwrite("depth", &agibot::gdk::QoS::depth)
      .def_readwrite("reliability", &agibot::gdk::QoS::reliability)
      .def_readwrite("durability", &agibot::gdk::QoS::durability)
      .def("__repr__", [](const agibot::gdk::QoS& self) {
        std::ostringstream oss;
        oss << "<QoS history=" << int(self.history) << ", depth=" << self.depth
            << ", reliability=" << int(self.reliability)
            << ", durability=" << int(self.durability) << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::SubMsgInfo>(m, "SubMsgInfo")
      .def(py::init<>())
      .def_readwrite("publish_ts_ns", &agibot::gdk::SubMsgInfo::publish_ts_ns)
      .def_readwrite("recv_ts_ns", &agibot::gdk::SubMsgInfo::recv_ts_ns)
      .def_readwrite("publish_id", &agibot::gdk::SubMsgInfo::publish_id)
      .def_readwrite("seq", &agibot::gdk::SubMsgInfo::seq)
      .def_readwrite("payload_size", &agibot::gdk::SubMsgInfo::payload_size)
      .def_readwrite("source_ts_ns", &agibot::gdk::SubMsgInfo::source_ts_ns)
      .def_readwrite("user_process_time",
                     &agibot::gdk::SubMsgInfo::user_process_time)
      .def_readwrite("frame_id", &agibot::gdk::SubMsgInfo::frame_id)
      .def("__repr__", [](const agibot::gdk::SubMsgInfo& self) {
        std::ostringstream oss;
        oss << "<SubMsgInfo publish_ts_ns=" << self.publish_ts_ns
            << ", recv_ts_ns=" << self.recv_ts_ns
            << ", publish_id=" << self.publish_id << ", seq=" << self.seq
            << ", payload_size=" << self.payload_size
            << ", source_ts_ns=" << self.source_ts_ns << ", frame_id='"
            << self.frame_id << "'";
        oss << ">";
        return oss.str();
      });

  py::class_<agibot::gdk::PubMsgInfo>(m, "PubMsgInfo")
      .def(py::init<>())
      .def_readwrite("source_ts_ns", &agibot::gdk::PubMsgInfo::source_ts_ns)
      .def_readwrite("user_process_time",
                     &agibot::gdk::PubMsgInfo::user_process_time)
      .def_readwrite("frame_id", &agibot::gdk::PubMsgInfo::frame_id)
      .def("__repr__", [](const agibot::gdk::PubMsgInfo& self) {
        std::ostringstream oss;
        oss << "<PubMsgInfo source_ts_ns=" << self.source_ts_ns
            << ", frame_id='" << self.frame_id << "'";
        oss << ">";
        return oss.str();
      });

  // bind PyPublisher
  py::class_<PyPublisher, std::shared_ptr<PyPublisher>>(m, "Publisher")
      .def(py::init<const std::string&, const std::string&, const QoS&>(), 
           py::arg("topic"), py::arg("message_type"), py::arg("qos"))
      .def("publish", 
           [](PyPublisher& self, py::object msg_obj, const PubMsgInfo& pub_info) -> bool {
             // 从 Python protobuf 对象序列化，然后反序列化为 C++ Message
             std::string data = py::bytes(msg_obj.attr("SerializeToString")());
             auto msg_type = py::str(msg_obj.attr("DESCRIPTOR").attr("full_name"));
             auto msg = std::shared_ptr<google::protobuf::Message>(GenerateMessage(msg_type));
             if (!msg || !msg->ParseFromString(data)) {
               throw std::runtime_error("Failed to parse protobuf message");
             }
             return self.publish(msg, pub_info);
           },
           py::arg("message"), py::arg("pub_info"));

  // bind PySubscriber
  py::class_<PySubscriber, std::shared_ptr<PySubscriber>>(m, "Subscriber")
      .def(py::init(&create_subscriber), 
           py::arg("topic"), py::arg("message_type"), py::arg("qos"))
      .def("subscribe",
           [](PySubscriber& self, bool wait) -> py::tuple {
             auto [msg, info] = self.subscribe(wait);
             if (msg) {
               // 将 C++ Message 序列化为 bytes，Python 端会反序列化
               std::string data;
               msg->SerializeToString(&data);
               // 返回序列化的 bytes，Python 端使用 ParseFromString 反序列化
               return py::make_tuple(py::bytes(data), info);
             }
             return py::make_tuple(py::none(), info);
           },
           py::arg("wait") = false)
      .def("read_frame_nearest",
           [](PySubscriber& self, uint64_t timestamp_ns) -> py::object {
             auto msg = self.read_frame_nearest(timestamp_ns);
             if (msg) {
               // 将 C++ Message 序列化为 bytes，Python 端会反序列化
               std::string data;
               msg->SerializeToString(&data);
               // 返回序列化的 bytes，Python 端使用 ParseFromString 反序列化
               return py::bytes(data);
             }
             return py::none();
           },
           py::arg("timestamp_ns"))
      .def("register_func", &PySubscriber::register_func, py::arg("func"))
      .def(
          "register_python_callback",
          [](PySubscriber& self, py::function func) {
            auto callback = [func](const char* name) -> int {
              try {
                py::gil_scoped_acquire gil;
                func(py::str(name));
                return 0;
              } catch (const std::exception& e) {
                throw std::runtime_error(
                    "[python] python_callback: exception " +
                    std::string(e.what()));
              }
            };
            self.register_python_callback(callback);
          },
          py::arg("func"));

  // bind PyClient
  py::class_<PyClient, std::shared_ptr<PyClient>>(m, "Client")
      .def(py::init<const std::string&, const std::string&, const std::string&, const QoS&>(), 
           py::arg("service_name"), py::arg("request_type"), py::arg("response_type"), py::arg("qos"))
      .def("wait_for_service", &PyClient::wait_for_service,
           py::arg("timeout_ms") = -1)
      .def(
          "call",
          [](PyClient& self, py::object request_obj, int timeout_ms) -> py::object {
            // 从 Python protobuf 对象序列化，然后反序列化为 C++ Message
            std::string data = py::bytes(request_obj.attr("SerializeToString")());
            auto req_type = py::str(request_obj.attr("DESCRIPTOR").attr("full_name"));
            auto req_msg = std::shared_ptr<google::protobuf::Message>(GenerateMessage(req_type));
            if (!req_msg || !req_msg->ParseFromString(data)) {
              throw std::runtime_error("Failed to parse request protobuf message");
            }
            auto resp = self.call(req_msg, timeout_ms);
            if (resp) {
              // 将 C++ Message 序列化为 bytes，Python 端会反序列化
              std::string resp_data;
              resp->SerializeToString(&resp_data);
              // 返回序列化的 bytes，Python 端使用 ParseFromString 反序列化
              return py::bytes(resp_data);
            }
            return py::none();
          },
          py::arg("request"), py::arg("timeout_ms") = -1);
  // bind PyService
  py::class_<PyService, std::shared_ptr<PyService>>(m, "Service")
      .def(py::init(&create_service), 
           py::arg("service_name"), py::arg("request_type"), py::arg("response_type"), py::arg("qos"))
      .def("read",
           [](PyService& self) -> py::object {
             auto msg = self.read();
             if (msg) {
               // 将 C++ Message 序列化为 bytes，Python 端会反序列化
               std::string data;
               msg->SerializeToString(&data);
               // 返回序列化的 bytes，Python 端使用 ParseFromString 反序列化
               return py::bytes(data);
             }
             return py::none();
           })
      .def("write",
           [](PyService& self, py::object msg_obj) -> int {
             // 从 Python protobuf 对象序列化，然后反序列化为 C++ Message
             std::string data = py::bytes(msg_obj.attr("SerializeToString")());
             auto msg_type = py::str(msg_obj.attr("DESCRIPTOR").attr("full_name"));
             auto msg = std::shared_ptr<google::protobuf::Message>(GenerateMessage(msg_type));
             if (!msg || !msg->ParseFromString(data)) {
               throw std::runtime_error("Failed to parse protobuf message");
             }
             return self.write(msg);
           },
           py::arg("message"))
      .def(
          "register_python_callback",
          [](PyService& self, py::function func) {
            auto callback = [func](const char* service_name) -> int {
              try {
                py::gil_scoped_acquire gil;
                func(py::str(service_name));
                return 0;
              } catch (const std::exception& e) {
                throw std::runtime_error(
                    "[python] service callback: exception " +
                    std::string(e.what()));
              }
            };
            self.register_python_callback(callback);
          },
          py::arg("func"));

  m.def("release_dds", &ReleaseDDS);
}

#ifdef BUILD_DDS_ONLY
PYBIND11_MODULE(agibot_gdk, m) { bind_dds(m); }
#endif
