cmake_minimum_required(VERSION 3.8)
project(delivery_core)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(delivery_interfaces REQUIRED)

add_executable(task_publisher src/task_publisher.cpp)
ament_target_dependencies(task_publisher rclcpp delivery_interfaces)

add_executable(mission_listener src/mission_listener.cpp)
ament_target_dependencies(mission_listener rclcpp delivery_interfaces)

add_executable(task_server src/task_server.cpp)
ament_target_dependencies(task_server rclcpp delivery_interfaces)

add_executable(task_client src/task_client.cpp)
ament_target_dependencies(task_client rclcpp delivery_interfaces)

install(TARGETS
  task_publisher
  mission_listener
  task_server
  task_client
  DESTINATION lib/${PROJECT_NAME})

ament_package()