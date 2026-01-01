#pragma once

#include <fcntl.h>
#include <linux/joystick.h>
#include <rm_msgs/DbusData.h>
#include <ros/ros.h>
#include <string>
#include <unistd.h>
#include <vector>

namespace XboxRosBridge {

struct AxisMapping {
  int ch_l_x;
  int ch_l_y;
  int ch_r_x;
  int ch_r_y;
  int wheel_lt;
  int wheel_rt;
  int mouse_x;
  int mouse_y;
};

struct ButtonMapping {
  // Mouse buttons
  int p_l;
  int p_r;
  
  // Switch s_r
  int s_r_up;
  int s_r_down;
  
  // Switch s_l
  std::vector<int> s_l_up_combo;
  int s_l_down;
  
  // Keyboard
  int key_w;
  int key_s;
  int key_a;
  int key_d;
  int key_shift;
  int key_ctrl;
  int key_q;
  int key_e;
  int key_r;
  int key_f;
  int key_g;
  int key_z;
  int key_x;
  int key_c;
  int key_v;
  int key_b;
};

struct AxisInversion {
  bool ch_l_y;
  bool ch_r_y;
  bool mouse_y;
};

struct ScaleFactors {
  double mouse;
  double ch_l_x;
  double ch_l_y;
  double ch_r_x;
  double ch_r_y;
};

struct Config {
  std::string device;
  int publish_rate;
  AxisMapping axis_mapping;
  ButtonMapping button_mapping;
  AxisInversion axis_inversion;
  ScaleFactors scale_factors;
};

class XboxRosBridge {
public:
  XboxRosBridge();
  ~XboxRosBridge();

  void spin();
  rm_msgs::DbusData getDbusData() const { return dbus_data_; }

private:
  std::string device_route_;
  int js_fd_;
  struct js_event js_;
  rm_msgs::DbusData dbus_data_;
  std::vector<double> axis_values_;
  std::vector<bool> button_values_;
  ros::NodeHandle nh_;
  ros::NodeHandle pnh_;
  ros::Publisher dbus_pub_;
  Config config_;

  bool initXboxJoystick();
  void loadConfig();
  void readJoystickEvent();
  void updateDbusData();
  double normalizeAxis(__s16 axisValue) const;
};

} // namespace XboxRosBridge