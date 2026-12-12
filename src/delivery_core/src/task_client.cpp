#include<memory>
#include<chrono>
#include "rclcpp/rclcpp.hpp"
#include "delivery_interfaces/srv/add_task.hpp"

using namespace std::chrono_literals;

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  auto node = rclcpp::Node::make_shared("task_client");
  auto client = node->create_client<delivery_interfaces::srv::AddTask>("add_task");

  while (!client->wait_for_service(1s)) {
    RCLCPP_INFO(node->get_logger(), "Waiting for task_server...");
  }

  auto request = std::make_shared<delivery_interfaces::srv::AddTask::Request>();
  request->pickup = "shelf_A";
  request->dropoff = "station_2";
  request->priority = 1;

  auto future = client->async_send_request(request);
  if (rclcpp::spin_until_future_complete(node, future) ==
      rclcpp::FutureReturnCode::SUCCESS)
  {
    auto response = future.get();
    RCLCPP_INFO(node->get_logger(), "accepted = %d, task_id = %d",
      response->accepted, response->task_id);
  }

  rclcpp::shutdown();
  return 0;
}