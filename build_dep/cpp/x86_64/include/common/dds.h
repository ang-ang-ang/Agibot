#pragma once

#include <google/protobuf/message.h>

#include <functional>
#include <future>
#include <memory>
#include <string>

namespace agibot {
namespace gdk {

/// @enum QoSHistory
/// @brief qos history
/// @details qos history related information
enum class QoSHistory : int {
  kKeepLast = 0,
  kKeepAll = 1,
};

/// @enum QoSReliability
/// @brief qos reliability
/// @details qos reliability related information
enum class QoSReliability : int {
  kBestEffort = 0,
  kReliable = 1,
};

/// @enum QoSDurability
/// @brief qos durability
/// @details qos durability related information
enum class QoSDurability : int {
  kVolatile = 0,
  kTransientLocal = 1,
  kTransientLocalAll = 2,
};

/// @struct QoS
/// @brief qos
/// @details qos related information
struct QoS {
  QoSHistory history = QoSHistory::kKeepLast;
  int depth = 5;
  QoSReliability reliability = QoSReliability::kReliable;
  QoSDurability durability = QoSDurability::kTransientLocal;
};

/// @struct SubMsgInfo
/// @brief sub msg info
/// @details sub msg info related information
struct SubMsgInfo {
  uint64_t publish_ts_ns{0};      ///< timestamp(ns) of publish this message
  uint64_t recv_ts_ns{0};         ///< timestamp(ns) of receive this message
  uint32_t publish_id{0};         ///< publish id of this message
  uint64_t seq{0};                ///< sequence number of this message
  uint32_t payload_size{0};       ///< payload size of this message
  uint64_t source_ts_ns{0};       ///< timestamp(ns) of source of this message
  uint64_t user_process_time{0};  ///< user process time of this message
  uint32_t frame_id{0};           ///< frame id of this message
};

/// @struct PubMsgInfo
/// @brief pub msg info
/// @details pub msg info related information
struct PubMsgInfo {
  uint64_t source_ts_ns{0};       ///< timestamp(ns) of source of this message
  uint64_t user_process_time{0};  ///< user process time of this message
  uint32_t frame_id{0};           ///< frame id of this message
};

class PublisherImpl;
/// @class Publisher
/// @brief publisher
/// @details publisher related function
class Publisher {
 public:
  Publisher(std::unique_ptr<PublisherImpl>&& publisher_impl);
  ~Publisher();
  bool Publish(const std::shared_ptr<google::protobuf::Message>& message,
               const std::shared_ptr<PubMsgInfo>& pub_info = nullptr);

 private:
  std::unique_ptr<PublisherImpl> publisher_impl_;
};

/// @brief create publisher
/// @details use to create a dds publisher
/// @param topic_name the name of the topic, input parameter
/// @param topic_type the type of the topic, input parameter
/// @param qos the qos of the publisher, input parameter
/// @return the created publisher
std::shared_ptr<Publisher> CreatePublisher(const std::string& topic_name,
                                           const std::string& topic_type,
                                           const QoS& qos = QoS());

class SubscriberImpl;
class Subscriber {
 public:
  Subscriber(std::unique_ptr<SubscriberImpl>&& subscriber_impl);
  ~Subscriber();

 private:
  std::unique_ptr<SubscriberImpl> subscriber_impl_;
};

using SubscriberCallback =
    std::function<void(const std::shared_ptr<google::protobuf::Message>&,
                       const std::shared_ptr<SubMsgInfo>&)>;

/// @brief create subscriber
/// @details use to create a dds subscriber
/// @param topic_name the name of the topic, input parameter
/// @param topic_type the type of the topic, input parameter
/// @param callback the callback of the subscriber, input parameter
/// @param qos the qos of the subscriber, input parameter
/// @return the created subscriber
std::shared_ptr<Subscriber> CreateSubscriber(const std::string& topic_name,
                                             const std::string& topic_type,
                                             const SubscriberCallback& callback,
                                             const QoS& qos = QoS());

class ClientImpl;
class Client {
 public:
  Client(std::unique_ptr<ClientImpl>&& client_impl);
  ~Client();

  bool WaitForService(int timeout_ms = -1);
  std::shared_ptr<google::protobuf::Message> Call(
      const std::shared_ptr<google::protobuf::Message>& request,
      int timeout_ms = -1);
  std::shared_future<std::shared_ptr<google::protobuf::Message>> AsyncCall(
      const std::shared_ptr<google::protobuf::Message>& request,
      const std::function<
          void(const std::shared_ptr<google::protobuf::Message>&)>& callback =
          nullptr);

 private:
  std::unique_ptr<ClientImpl> client_impl_;
};

using ServiceCallback =
    std::function<std::shared_ptr<google::protobuf::Message>(
        const std::shared_ptr<google::protobuf::Message>&)>;
class ServiceImpl;
class Service {
 public:
  Service(std::unique_ptr<ServiceImpl>&& service_impl);
  ~Service();

 private:
  std::unique_ptr<ServiceImpl> service_impl_;
};

/// @brief create client
/// @details use to create a dds client
/// @param service_name the name of the service, input parameter
/// @param request_type the type of the request, input parameter
/// @param response_type the type of the response, input parameter
/// @param qos the qos of the client, input parameter
/// @return the created client
std::shared_ptr<Client> CreateClient(const std::string& service_name,
                                     const std::string& request_type,
                                     const std::string& response_type,
                                     const QoS& qos = QoS());

/// @brief create service
/// @details use to create a dds service
/// @param service_name the name of the service, input parameter
/// @param request_type the type of the request, input parameter
/// @param response_type the type of the response, input parameter
/// @param callback the callback of the service, input parameter
/// @param qos the qos of the service, input parameter
/// @return the created service
std::shared_ptr<Service> CreateService(const std::string& service_name,
                                       const std::string& request_type,
                                       const std::string& response_type,
                                       const ServiceCallback& callback,
                                       const QoS& qos = QoS());

void ReleaseDDS();

}  // namespace gdk
}  // namespace agibot