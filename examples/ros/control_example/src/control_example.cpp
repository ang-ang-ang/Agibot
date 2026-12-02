#include <rclcpp/rclcpp.hpp>
#include "genie_msgs/msg/motion_control_status.hpp"
#include "genie_msgs/msg/joint_position_requst.hpp"
#include "genie_msgs/msg/common_response.hpp"
#include "genie_msgs/msg/joint_state.hpp"
#include "std_msgs/msg/string.hpp"
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <fstream>
#include <nlohmann/json.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <filesystem>

namespace fs = std::filesystem;
inline std::string generate_uuid_boost()
{
    boost::uuids::random_generator gen;
    return boost::uuids::to_string(gen());
}
struct RecordedCommand
{
    int index;
    std::vector<std::string> joint_names;
    std::vector<double> joint_positions;
};
class ControlExampleNode : public rclcpp::Node
{
public:
    ControlExampleNode() : Node("joint_state_subscriber")
    {
        std::string path = ament_index_cpp::get_package_share_directory("gdk_example")+"/saved_commands";
        json_files_ = scan_json_files(path);
        if(json_files_.empty())
        {
            RCLCPP_WARN(this->get_logger(),"No json files found");
        }
        else
            load_commands_from_file(json_files_[0]);
        sub_joint_ = this->create_subscription<genie_msgs::msg::JointState>(
            "/hal/joint_state",  
            10,              
            std::bind(&ControlExampleNode::joint_state_callback, this, std::placeholders::_1)
        );
        sub_key_ = this->create_subscription<std_msgs::msg::String>(
            "/keyboard",  
            10,              
            std::bind(&ControlExampleNode::keyboard_callback, this, std::placeholders::_1)
        );
        sub_response_ = this->create_subscription<genie_msgs::msg::CommonResponse>(
            "/MotionControlService/JointPosition/response", 
            10,              
            std::bind(&ControlExampleNode::response_callback, this, std::placeholders::_1)
        );
        pub_joint_position_ = create_publisher<genie_msgs::msg::JointPositionRequst>("/MotionControlService/JointPosition/request", 10);
        RCLCPP_INFO(this->get_logger(), "control_example_node start");
    }

private:
    std::vector<fs::path> scan_json_files(const std::string& dir)
    {
        std::vector<fs::path> files;
        if (!fs::exists(dir)) return files;
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (entry.is_regular_file() && entry.path().extension() == ".json")
                files.emplace_back(entry.path());
        }
        std::sort(files.begin(), files.end());   // 按文件名排序，方便索引
        return files;
    }
    void load_commands_from_file(const fs::path& file)
    {
        
        std::ifstream f(file);
        if (!f) {
            RCLCPP_ERROR(get_logger(), "Cannot open %s", file.c_str());
            return;
        }
        nlohmann::json j;
        try {
            f >> j;
        } catch (const std::exception& ex) {
            RCLCPP_ERROR(get_logger(), "JSON parse error: %s", ex.what());
            return;
        }
        std::vector<RecordedCommand> tmp;
        for (const auto& rec : j["recorded_commands"]) {
            tmp.emplace_back(RecordedCommand{
                rec["index"].get<int>(),
                rec["joint_names"].get<std::vector<std::string>>(),
                rec["joint_positions"].get<std::vector<double>>()
            });
        }
        RCLCPP_INFO(get_logger(), "switch commands to %s",file.filename().c_str());
        cmds_.swap(tmp);      
    }
    void joint_state_callback(const genie_msgs::msg::JointState::SharedPtr msg)
    {
        joint_names_ = msg->name;
        joint_positions_ = msg->motor_position;
    }
    
    void adjust_joint_position(const double delta) // 调整单一关节位置
    {
        std::vector<double> target_positions = joint_positions_;
        target_positions[joint_index_]+=delta;
        RCLCPP_INFO(this->get_logger(),"joint: %s from position %f move to %f",joint_names_[joint_index_].c_str(),joint_positions_[joint_index_],target_positions[joint_index_]);
        publish_position(target_positions);
    }
    void publish_position(const std::vector<double> target_positions)
    {
        genie_msgs::msg::JointPositionRequst request;
        request.lifetime = 1.0;
        request.joint_names = joint_names_;
        request.joint_positions = target_positions;
        request.joint_velocities = {velocity_};
        request.uuid = generate_uuid_boost();
        pub_joint_position_->publish(request);        
    }
    void play_record()
    {
        std::vector<double> joint_positions = cmds_[action_index_].joint_positions;
        publish_position(joint_positions);
        RCLCPP_INFO(this->get_logger(),"play_record_sequence: %d",action_index_);
        action_index_++;
        if(action_index_ >= cmds_.size())
            action_index_ = 0;
    }
    void switch_file()
    {
        action_index_ = 0;
        load_commands_from_file(json_files_[current_index_]);
        current_index_++;
        if(current_index_ >= json_files_.size())
            current_index_ = 0;
    }
    void keyboard_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        if(msg->data=="w"||msg->data=="W")
        {
            adjust_joint_position(step_);
        }
        else if(msg->data=="s"||msg->data=="S")
        {
            adjust_joint_position(-step_);
        }
        else if(msg->data=="d"||msg->data=="D")
        {
            joint_index_++;
            RCLCPP_INFO(this->get_logger(),"switch to %s",joint_names_[joint_index_].c_str());
        }
        else if(msg->data=="a"||msg->data=="A")
        {
            joint_index_--;
            RCLCPP_INFO(this->get_logger(),"switch to %s",joint_names_[joint_index_].c_str());
        }
        else if(msg->data=="p"||msg->data=="P")
        {
            play_record();
        }
        else if(msg->data=="m"||msg->data=="M")
        {
            switch_file();
        }
        else 
        {
            RCLCPP_INFO(this->get_logger(),"press 'w/s' to control the joint\npress 'a/d' to switch the joint\npress 'p' to play the record actions\npress 'm' to switch actions");
        }
    }

    void response_callback(const genie_msgs::msg::CommonResponse::SharedPtr msg)
    {

    }
    int joint_index_ = 0;
    std::vector<double>joint_positions_;
    std::vector<std::string>joint_names_;
    std::vector<double>init_joint_velocities_;
    std::vector<fs::path> json_files_;   
    int current_index_ = 0;         
    int action_index_ = 0;
    std::vector<RecordedCommand> cmds_;  
    bool enable_play_ = true;
    const double step_ = 0.1;
    const double velocity_ = 0.3;
    rclcpp::Subscription<genie_msgs::msg::JointState>::SharedPtr sub_joint_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub_key_;
    rclcpp::Subscription<genie_msgs::msg::CommonResponse>::SharedPtr sub_response_;
    rclcpp::Publisher<genie_msgs::msg::JointPositionRequst>::SharedPtr pub_joint_position_;
};

int main(int argc, char * argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);
    
    // 创建节点并旋转
    auto node = std::make_shared<ControlExampleNode>();
    
    RCLCPP_INFO(node->get_logger(), "press ctrl+c to exit");
    
    rclcpp::spin(node);
    
    // 关闭ROS2
    rclcpp::shutdown();
    
    return 0;
}