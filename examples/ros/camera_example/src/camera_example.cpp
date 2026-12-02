#include <memory>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class CameraExampleNode : public rclcpp::Node
{
public:
  CameraExampleNode()
  : Node("camera_example")
  {
    subscription_ = create_subscription<sensor_msgs::msg::Image>(
      "camera/head_left_fisheye", 10,
      std::bind(&CameraExampleNode::imageCallback, this, std::placeholders::_1));
  }

  ~CameraExampleNode() { cv::destroyWindow("ROS2 Image"); }

private:
  void imageCallback(const sensor_msgs::msg::Image::SharedPtr msg)
  {
    try {
      cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image;
      if (!img.empty()) cv::imshow("ROS2 Image", img);
    } catch (const cv_bridge::Exception &e) {
      RCLCPP_ERROR(get_logger(), "cv_bridge exception: %s", e.what());
    }
    cv::waitKey(1);
  }

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CameraExampleNode>());
  rclcpp::shutdown();
  return 0;
}