#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "delivery_interfaces/srv/add_task.hpp"

class TaskServer : public rclcpp::Node
{
public:
  TaskServer() : Node("task_server"), next_id_(1)
  {
    service_ = this->create_service<delivery_interfaces::srv::AddTask>(
      "add_task",
      std::bind(&TaskServer::on_request, this, std::placeholders::_1, std::placeholders::_2));
  }

private:
  void on_request(
    const std::shared_ptr<delivery_interfaces::srv::AddTask::Request> request,
    std::shared_ptr<delivery_interfaces::srv::AddTask::Response> response)
  {
    RCLCPP_INFO(this->get_logger(), "Request: %s -> %s",
      request->pickup.c_str(), request->dropoff.c_str());

    if (request->pickup.empty()) {
      response->accepted = false;
      response->task_id = 0;
    } else {
      response->accepted = true;
      response->task_id = next_id_++;
    }
  }

  int next_id_;
  rclcpp::Service<delivery_interfaces::srv::AddTask>::SharedPtr service_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TaskServer>());
  rclcpp::shutdown();
  return 0;
}