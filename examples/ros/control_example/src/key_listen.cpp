#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include <memory>
#include <iostream>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class KeyListener : public rclcpp::Node
{
public:
  KeyListener()
  : Node("key_listener")
  {
    pub_ = create_publisher<std_msgs::msg::String>("keyboard", 10);

    // 把标准输入设为非阻塞、不回显
    set_terminal_raw();

    timer_ = create_wall_timer(
      std::chrono::milliseconds(50),
      [this]() { poll_key(); });

    RCLCPP_INFO(get_logger(), "键盘监听已启动。按 q 退出。");
  }

  ~KeyListener()
  {
    restore_terminal();
  }

private:
  void set_terminal_raw()
  {
    tcgetattr(STDIN_FILENO, &orig_termios_);
    termios new_termios = orig_termios_;
    new_termios.c_lflag &= ~(ICANON | ECHO);  // 关闭行缓冲 + 回显
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

    // 非阻塞
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
  }

  void restore_terminal()
  {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios_);
  }

  void poll_key()
  {
    char ch;
    if (read(STDIN_FILENO, &ch, 1) == 1)
    {
      if (ch == 'q' || ch == 'Q')
      {
        rclcpp::shutdown();
        return;
      }

      std_msgs::msg::String out;
      out.data = std::string(1, ch);
      pub_->publish(out);
      RCLCPP_INFO(get_logger(), "Pressed: %c", ch);
    }
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
  termios orig_termios_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<KeyListener>());
  rclcpp::shutdown();
  return 0;
}