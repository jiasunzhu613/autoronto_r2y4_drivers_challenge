#include "gps_common.hpp"

#include <cstdio>

#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <stdlib.h> // for rand()

#include "lifecycle_msgs/msg/transition.hpp"

#include "rclcpp/rclcpp.hpp"
#include "rclcpp/publisher.hpp"

#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"

#include "rcutils/logging_macros.h" // include RCLCPP_INFO and other logging macros

#include "std_msgs/msg/string.hpp"
#include "sensor_msgs/msg/nav_sat_fix.hpp"

using namespace std::chrono_literals;

/// GPS DRIVER CLASS
class GpsDriver : public rclcpp_lifecycle::LifecycleNode 
{
public:
  /// Lifecycle constructor
  /// Only allow explicit member construction with "explicit"
  explicit GpsDriver(const std::string & node_name, bool intra_process_comms = false)
      : rclcpp_lifecycle::LifecycleNode(node_name, rclcpp::NodeOptions().use_intra_process_comms(intra_process_comms))
      {
        RCLCPP_INFO(get_logger(), "Created GpsDriver instance");
      }

  // Callback function for publisher 
  void publish()
  {
    // Create message to send
    auto msg = std::make_unique<sensor_msgs::msg::NavSatFix>();

    // Generate random degree offset and radius factor offset
    double theta = ((double)rand()/(double)RAND_MAX) * 2 * M_PI;
    double radius_factor = ((double)rand()/(double)RAND_MAX) * m_radius;

    // Calculate latitude and longitude offset from generated random degree offset and radius factor offset
    double lat_offset = sin(theta) * radius_factor;
    double long_offset = cos(theta) * radius_factor;
    RCLCPP_INFO(
        get_logger(), "lat offset: %f, long offset: %f", lat_offset, long_offset);
        
    // Set client request contents
    msg->latitude = NORTH + lat_offset; 
    msg->longitude = WEST + long_offset;

    // Print the current state for demo purposes
    if (!m_pub->is_activated()) {
      RCLCPP_INFO(
        get_logger(), "Lifecycle publisher is currently inactive. Messages are not published.");
    } else {
      RCLCPP_INFO(
        get_logger(), "Lifecycle publisher is active. Publishing: [%f *N %f *W]", msg->latitude, msg->longitude);
    }

    // publish message through publisher 
    m_pub->publish(std::move(msg));
  
  }
  
  //========== LIFECYCLE STATE TRANSITION CALLBACK FUNCTIONS ==========
  
  // State transition callback for state configuring
  /**
  on_configure lifecycle callback is being called when the "configuring" state. 
  Depending on the callback response, the state machine can either go into the "unconfigured"
  or "inactive" state. 
  
  The response codes are as follows:
  => TRANSITION_CALLBACK_SUCCESS transitions to "inactive"
  => TRANSITION_CALLBACK_FAILURE transitions to "unconfigured"
  => TRANSITION_CALLBACK_ERROR or any uncaught exceptions to "errorprocessing"
  */
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_configure(const rclcpp_lifecycle::State &) 
  {
    /*
    This function is for initialization and configuration so we will create our publisher
    and timer here.
    */
    
    m_radius = 0.005;
    m_pub = this->create_publisher<sensor_msgs::msg::NavSatFix>("gps_chat", 10); // Give publisher a topic name and assign its message queue size
    m_timer = this->create_wall_timer(1s, std::bind(&GpsDriver::publish, this));

    // Log on_configuring call
    RCLCPP_INFO(get_logger(), "on_configure() is called.");

    // Return Lifecycle node callback response
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
  }

  // State transition callback for state activating 
  /**
  on_activate lifecycle callback is being called when the "activating" state. 
  Depending on the callback response, the state machine can either go into the "active"
  or "inactive" state. 
  
  The response codes are as follows:
  => TRANSITION_CALLBACK_SUCCESS transitions to "active"
  => TRANSITION_CALLBACK_FAILURE transitions to "inactive"
  => TRANSITION_CALLBACK_ERROR or any uncaught exceptions to "errorprocessing"
  */
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_activate(const rclcpp_lifecycle::State & state)
  {
    // Counter for tracking how many times the node has been reactivated
    static size_t counter = 0;

    // Change radius of circle of coordinates being generated
    if (counter > 0)
    {
      m_radius = 0.0045;
      RCLCPP_INFO(get_logger(), "Changed m_radius to %f", m_radius);
    }

    LifecycleNode::on_activate(state);

    RCUTILS_LOG_INFO_NAMED(get_name(), "on_activate() is called. Times called: %ld", counter);

    counter++;

    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
  }

  // State transition callback for state deactivate 
  /**
  on_deactivate lifecycle callback is being called when the "deactivating" state. 
  Depending on the callback response, the state machine can either go into the "inactive"
  or "active" state. 
  
  The response codes are as follows:
  => TRANSITION_CALLBACK_SUCCESS transitions to "inactive"
  => TRANSITION_CALLBACK_FAILURE transitions to "active"
  => TRANSITION_CALLBACK_ERROR or any uncaught exceptions to "errorprocessing"
  */
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_deactivate(const rclcpp_lifecycle::State &)
  {
    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
  }

  // State transition callback for state cleanup 
  /**
  on_cleanup lifecycle callback is being called when the "cleanup" state. 
  Depending on the callback response, the state machine can either go into the "unconfigured"
  or "inactive" state. 
  
  The response codes are as follows:
  => TRANSITION_CALLBACK_SUCCESS transitions to "unconfigured"
  => TRANSITION_CALLBACK_FAILURE transitions to "inactive"
  => TRANSITION_CALLBACK_ERROR or any uncaught exceptions to "errorprocessing"
  */
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_cleanup(const rclcpp_lifecycle::State &) 
  {

    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
  }

  // State transition callback for state shutdown
  /**
  on_shutdown lifecycle callback is being called when the "shutdown" state. 
  Depending on the callback response, the state machine can either go into the "finalized" 
  state or maintains its current state. 
  
  The response codes are as follows:
  => TRANSITION_CALLBACK_SUCCESS transitions to "finalized"
  => TRANSITION_CALLBACK_FAILURE transitions to maintain current state
  => TRANSITION_CALLBACK_ERROR or any uncaught exceptions to "errorprocessing"
  */ 
  rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn
  on_shutdown(const rclcpp_lifecycle::State &)
  {

    return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
  }

private:
  // lifecycle publisher
  std::shared_ptr<rclcpp_lifecycle::LifecyclePublisher<sensor_msgs::msg::NavSatFix>> m_pub;

  // lifecycle wall timer for publisher
  std::shared_ptr<rclcpp::TimerBase> m_timer;

  // define radius of circle to generate coordinates around
  double m_radius;
};

int main(int argc, char ** argv)
{
  // Set pseudo-random seed
  srand(time(NULL));

  // Init ROS Client Library (RCL)
  rclcpp::init(argc, argv);

  // Create ROS2 executors 
  rclcpp::executors::SingleThreadedExecutor exe;

  // Create instance of GpsDriver node as a shared pointer
  std::shared_ptr<GpsDriver> gps_driver_node = std::make_shared<GpsDriver>("gps_driver");

  // Add GpsDriver node to single threaded executor
  exe.add_node(gps_driver_node->get_node_base_interface());

  // Start single threaded executor
  exe.spin();

  // Shutdown rcl
  rclcpp::shutdown();

  return 0;
}
