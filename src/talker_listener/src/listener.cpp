// ===== BLOCK 1: INCLUDES =====
#include <memory>                    // For std::shared_ptr and std::make_shared
#include "rclcpp/rclcpp.hpp"         // Main ROS 2 C++ library
#include "std_msgs/msg/string.hpp"   // The String message type (must match the talker)

using std::placeholders::_1;         // Placeholder meaning "the first argument", used in std::bind below

// ===== BLOCK 2: THE CLASS =====
class Listener : public rclcpp::Node // Our class is a ROS node
{
public:
  Listener() : Node("listener")      // Node name in ROS is "listener"
  {
    // Subscribe to topic "chatter", message type String, queue size 10.
    // Every time a message arrives, ROS calls on_message and hands it the message.
    subscription_ = this->create_subscription<std_msgs::msg::String>(
      "chatter", 10, std::bind(&Listener::on_message, this, _1));
  }

private:
  // The callback: ROS calls this automatically for each received message.
  void on_message(const std_msgs::msg::String::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str()); // Print what we received
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_; // Store the subscription so it stays alive
};

// ===== BLOCK 3: MAIN =====
int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);                    // Start ROS
  rclcpp::spin(std::make_shared<Listener>());  // Create the node and keep it alive, waiting for messages
  rclcpp::shutdown();                          // Clean shutdown
  return 0;
}
