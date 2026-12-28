cmake_minimum_required(VERSION 3.20)
project(num_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(my_interfaces REQUIRED)
find_package(rclcpp_action REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(publisher src/publisher.cpp)
target_link_libraries(publisher
  rclcpp::rclcpp
  my_interfaces::my_interfaces__rosidl_typesupport_cpp
)

add_executable(subscriber src/subscriber.cpp)
target_link_libraries(subscriber
  rclcpp::rclcpp
  my_interfaces::my_interfaces__rosidl_typesupport_cpp
)

add_executable(action_server src/action_server.cpp)
target_link_libraries(action_server
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  my_interfaces::my_interfaces__rosidl_typesupport_cpp
)

add_executable(action_client src/action_client.cpp)
target_link_libraries(action_client
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  my_interfaces::my_interfaces__rosidl_typesupport_cpp
)

install(TARGETS
  publisher
  subscriber
  action_server
  action_client
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
