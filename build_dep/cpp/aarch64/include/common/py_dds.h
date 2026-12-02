#ifndef AGIBOTDDS_PYTHON_INTERNAL_PY_AGIBOTDDS_H_
#define AGIBOTDDS_PYTHON_INTERNAL_PY_AGIBOTDDS_H_

#include <tuple>
#include <regex>

#include "common/dds.h"


namespace agibot{
namespace gdk{

void RegisterPythonMessage(const std::string& proto_str);

const google::protobuf::Descriptor* FindDescriptor(const std::string& type);

google::protobuf::Message* GenerateMessage(const std::string& type);

class PyPublisherImpl;
class PyPublisher
{
public:
    PyPublisher(const std::string& topic, const std::string& message_type, const QoS& setting);
    ~PyPublisher();
    bool publish(const std::shared_ptr<google::protobuf::Message>& message, const PubMsgInfo& pub_info);

private:
    std::unique_ptr<PyPublisherImpl> publisher_impl_;
};

class PySubscriberImpl;
class PySubscriber {
public:
    PySubscriber(const std::string& topic, const std::string& message_type, const QoS& setting);
    ~PySubscriber();
    
    void register_func(int (*func)(const char*));
    void register_python_callback(const std::function<int(const char*)>& callback);
    std::tuple<std::shared_ptr<google::protobuf::Message>, SubMsgInfo> subscribe(bool wait = false);
    std::shared_ptr<google::protobuf::Message> read_frame_nearest(uint64_t timestamp_ns);
    std::string get_message_type() const;

private:
    std::unique_ptr<PySubscriberImpl> subscriber_impl_;
};

class PyClientImpl;
class PyClient
{
public:
    PyClient(const std::string& service_name, const std::string& request_type, const std::string& response_type, const QoS& setting);
    ~PyClient();
    
    bool wait_for_service(int timeout_ms);
    std::shared_ptr<google::protobuf::Message> call(const std::shared_ptr<google::protobuf::Message>& request, int timeout_ms);

private:
    std::unique_ptr<PyClientImpl> client_impl_;
};

class PyServiceImpl;
class PyService
{
public:
    PyService(const std::string& service_name, const std::string& request_type, const std::string& response_type, const QoS& setting);
    ~PyService();
    
    void register_python_callback(const std::function<int(const char*)>& callback);
    std::shared_ptr<google::protobuf::Message> read();
    int write(const std::shared_ptr<google::protobuf::Message>& message);

private:
    std::unique_ptr<PyServiceImpl> service_impl_;
};

}  // namespace gdk
}  // namespace agibot
#endif // AGIBOTDDS_PYTHON_INTERNAL_PY_AGIBOTDDS_H_
