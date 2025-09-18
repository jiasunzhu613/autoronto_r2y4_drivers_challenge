cmake_minimum_required(VERSION 3.8)
project(autoronto_r2y4_drivers_challenge)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(lifecycle_msgs REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(rcutils REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)

# Create executable for nodes
# gps_driver node
add_executable(driver src/gps_driver.cpp) # add executable for publisher node
ament_target_dependencies(driver
  "lifecycle_msgs"
  "rclcpp_lifecycle"
  "std_msgs"
  "sensor_msgs"
)

# gps_watchdog node
add_executable(watchdog src/gps_watchdog.cpp) # add executable for publisher node
ament_target_dependencies(watchdog
  "lifecycle_msgs"
  "rclcpp_lifecycle"
  "std_msgs"
  "sensor_msgs"
)

# Allow ROS to find executable node
install(TARGETS 
        driver
        watchdog
        DESTINATION lib/${PROJECT_NAME})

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

ament_package()
