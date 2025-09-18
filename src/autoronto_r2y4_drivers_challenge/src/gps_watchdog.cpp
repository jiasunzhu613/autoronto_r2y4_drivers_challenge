#include "gps_common.hpp"

#include <cstdio>
#include <memory>
#include <string>
#include <iostream>

#include "lifecycle_msgs/msg/state.hpp"
#include "lifecycle_msgs/msg/transition.hpp"
#include "lifecycle_msgs/srv/change_state.hpp"
#include "lifecycle_msgs/srv/get_state.hpp"

#include "rcutils/logging_macros.h"

#include "rclcpp/rclcpp.hpp"

#include "std_msgs/msg/string.hpp"
#include "sensor_msgs/msg/nav_sat_fix.hpp"

using namespace std::chrono_literals;

// Lifecycle node service identifiers
// Every lifecycle node has services predefined to manage its state; get_state and change_state
// being two of such services. 
// The convention for defining services attached to a node is: <node name>/<service name> 
// Hence we will use "gps_driver/get_state" and "gps_driver/change_state"
static constexpr char const * node_change_state_topic = "gps_driver/change_state";

/// GPS WATCHDOG CLASS
class GpsWatchdog : public rclcpp::Node
{
public:
  /// GpsWatchdog Constructor
  explicit GpsWatchdog(const std::string & node_name) : rclcpp::Node(node_name)
  {
    RCLCPP_INFO(get_logger(), "Started GpsWatchdog");

    // Init get state and change state clients
    m_client_change_state = create_client<lifecycle_msgs::srv::ChangeState>(node_change_state_topic);

    // Subscription data callback lambda function
    auto data_callback = [this](std::unique_ptr<sensor_msgs::msg::NavSatFix> msg) -> void {
      RCLCPP_INFO(get_logger(), "Watchdog got %f *N %f *W", msg->latitude, msg->longitude);

      RCLCPP_INFO(get_logger(), "Distance from center: %f", distance_from_center(msg->latitude, msg->longitude));
      if (distance_from_center(msg->latitude, msg->longitude) > 0.0045)
      {
        RCLCPP_WARN(get_logger(), "Coordinate fell out of 0.0045 deg radius: %f *N %f *W", msg->latitude, msg->longitude);

        // Reactivate gps_driver node
        RCLCPP_INFO(get_logger(), "Reactiving gps driver node");
        change_driver_state(lifecycle_msgs::msg::Transition::TRANSITION_DEACTIVATE);
        change_driver_state(lifecycle_msgs::msg::Transition::TRANSITION_ACTIVATE);
      }
    };

    // Init subscription using "create_subscription"
    m_sub = create_subscription<sensor_msgs::msg::NavSatFix>(
      "gps_chat", // subscribes to gps_chat topic
      10, 
      data_callback);
  }

  // Change state function
  /*!
  
  */
  bool change_driver_state(std::uint8_t new_state, std::chrono::seconds timeout = 3s)
  {
    // Create a change_state request: 
    auto request = std::make_shared<lifecycle_msgs::srv::ChangeState::Request>();
    request->transition.id = new_state; // set the state we want to change to, new_states are lifecycle_msgs::msg::Transition:: enums

    // Error handling for if service is not available
    if (!m_client_change_state->wait_for_service(timeout)) 
    {
      RCLCPP_INFO(get_logger(), "Service %s is not ready", m_client_change_state->get_service_name());
      return false;
    }

    // Send the request and attach a callback to handle the response
    // This makes a blocking client request to change the state of a lifecycle node
    bool ret_status;
    m_client_change_state->async_send_request(
        request,
        [this, new_state, &ret_status](rclcpp::Client<lifecycle_msgs::srv::ChangeState>::SharedFuture future) -> void {
            // This callback runs when the response is received
            auto result = future.get();
            if (result && result->success) {
                RCLCPP_INFO(get_logger(), "Transition %d successfully triggered.", static_cast<int>(new_state));
                ret_status = true;
            } else {
                RCLCPP_WARN(get_logger(), "Failed to trigger transition %u", static_cast<unsigned int>(new_state));
                ret_status = false;
            }
        }
    );
    
    return ret_status;
  }
  
  

private:
  // Data subscriber
  std::shared_ptr<rclcpp::Subscription<sensor_msgs::msg::NavSatFix>> m_sub;

  // Change state client gps_driver node
  std::shared_ptr<rclcpp::Client<lifecycle_msgs::srv::ChangeState>> m_client_change_state;
};

int main(int argc, char ** argv)
{
  // Init ROS2 Client Library (RCL) 
  rclcpp::init(argc, argv);

  // Create single threaded executor
  rclcpp::executors::SingleThreadedExecutor exe;

  // Create instance of GpsWatchdog node as a shared pointer
  std::shared_ptr<GpsWatchdog> gps_watchdog_node = std::make_shared<GpsWatchdog>("gps_watchdog");

  // Add GpsWatchdog node to single threaded executor
  exe.add_node(gps_watchdog_node->get_node_base_interface());

  // Start single threaded executor
  exe.spin();

  // Shutdown rcl
  rclcpp::shutdown();

  return 0;
}
