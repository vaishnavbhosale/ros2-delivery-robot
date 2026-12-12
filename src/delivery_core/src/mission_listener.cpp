#include<memory>
#include "rclcpp/rclcpp.hpp"
#include "delivery_interfaces/msg/delivery_task.hpp"

using std::placeholders::_1;

class MissionListener : public rclcpp::Node
{
    public:
    MissionListener() : Node("mission_listener")
    {
        subscription_ = this->create_subscription<delivery_interfaces::msg::DeliveryTask>(
            "tasks", 10, std::bind(&MissionListener::on_message, this, _1));
    }

private:
    void on_message(const delivery_interfaces::msg::DeliveryTask::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "Received task: %s -> %s (priority %d)",
  msg->pickup.c_str(), msg->dropoff.c_str(), msg->priority);
    }

   rclcpp::Subscription<delivery_interfaces::msg::DeliveryTask>::SharedPtr subscription_;
};
int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MissionListener>());
    rclcpp::shutdown();
    return 0;
}