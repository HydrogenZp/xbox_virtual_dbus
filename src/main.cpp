#include <ros/ros.h>
#include <xbox_ros_bridge.hpp>

int main(int argc, char** argv) {
  ROS_INFO("main() started, argc=%d", argc);
  ros::init(argc, argv, "xbox_virtual_dbus");
  ROS_INFO("ros::init completed");

  XboxRosBridge::XboxRosBridge bridge;
  ROS_INFO("XboxRosBridge created, calling spin()");

  bridge.spin();

  ROS_INFO("main() returning");
  return 0;
}