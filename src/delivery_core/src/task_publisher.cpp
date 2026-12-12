#include <chrono>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "delivery_interfaces/msg/delivery_task.hpp"

using namespace std::chrono_literals;

class TaskPublisher : public rclcpp::Node
{
public:
  TaskPublisher() : Node("task_publisher"), index_(0)
  {
    publisher_ = this->create_publisher<delivery_interfaces::msg::DeliveryTask>("tasks", 10);
    timer_ = this->create_wall_timer(2s, std::bind(&TaskPublisher::on_timer, this));
  }

private:
  void on_timer()
  {
    delivery_interfaces::msg::DeliveryTask task;  
    task.pickup = "shelf_A";                       
    task.dropoff = "station_2";
    task.priority = 1;

    RCLCPP_INFO(this->get_logger(), "Sending task: %s -> %s (priority %d)",
      task.pickup.c_str(), task.dropoff.c_str(), task.priority);

    publisher_->publish(task);                    
  }

  size_t index_;
  rclcpp::Publisher<delivery_interfaces::msg::DeliveryTask>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TaskPublisher>());
  rclcpp::shutdown();
  return 0;
}