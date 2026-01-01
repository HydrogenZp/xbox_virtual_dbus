#include "xbox_ros_bridge.hpp"
#include <ros/ros.h>
#include <sstream>
#include <unistd.h>

namespace XboxRosBridge {

void XboxRosBridge::loadConfig() {
  // Load device
  pnh_.param<std::string>("device", config_.device, "/dev/input/js0");
  device_route_ = config_.device;
  
  // Load publish rate
  pnh_.param<int>("publish_rate", config_.publish_rate, 100);
  
  // Load axis mapping
  pnh_.param<int>("axis_mapping/ch_l_x", config_.axis_mapping.ch_l_x, 0);
  pnh_.param<int>("axis_mapping/ch_l_y", config_.axis_mapping.ch_l_y, 1);
  pnh_.param<int>("axis_mapping/ch_r_x", config_.axis_mapping.ch_r_x, 3);
  pnh_.param<int>("axis_mapping/ch_r_y", config_.axis_mapping.ch_r_y, 4);
  pnh_.param<int>("axis_mapping/wheel_lt", config_.axis_mapping.wheel_lt, 2);
  pnh_.param<int>("axis_mapping/wheel_rt", config_.axis_mapping.wheel_rt, 5);
  pnh_.param<int>("axis_mapping/mouse_x", config_.axis_mapping.mouse_x, 3);
  pnh_.param<int>("axis_mapping/mouse_y", config_.axis_mapping.mouse_y, 4);
  
  // Load button mapping
  pnh_.param<int>("button_mapping/p_l", config_.button_mapping.p_l, 0);
  pnh_.param<int>("button_mapping/p_r", config_.button_mapping.p_r, 1);
  pnh_.param<int>("button_mapping/s_r_up", config_.button_mapping.s_r_up, 12);
  pnh_.param<int>("button_mapping/s_r_down", config_.button_mapping.s_r_down, 13);
  
  // Load combo button for s_l_up
  XmlRpc::XmlRpcValue s_l_up_combo;
  if (pnh_.getParam("button_mapping/s_l_up_combo", s_l_up_combo)) {
    if (s_l_up_combo.getType() == XmlRpc::XmlRpcValue::TypeArray) {
      for (int i = 0; i < s_l_up_combo.size(); ++i) {
        config_.button_mapping.s_l_up_combo.push_back(static_cast<int>(s_l_up_combo[i]));
      }
    }
  } else {
    // Default: LB + RB
    config_.button_mapping.s_l_up_combo.push_back(4);
    config_.button_mapping.s_l_up_combo.push_back(5);
  }
  pnh_.param<int>("button_mapping/s_l_down", config_.button_mapping.s_l_down, 6);
  
  // Load keyboard mapping
  pnh_.param<int>("button_mapping/key_w", config_.button_mapping.key_w, 3);
  pnh_.param<int>("button_mapping/key_s", config_.button_mapping.key_s, 0);
  pnh_.param<int>("button_mapping/key_a", config_.button_mapping.key_a, 2);
  pnh_.param<int>("button_mapping/key_d", config_.button_mapping.key_d, 1);
  pnh_.param<int>("button_mapping/key_shift", config_.button_mapping.key_shift, 4);
  pnh_.param<int>("button_mapping/key_ctrl", config_.button_mapping.key_ctrl, 5);
  pnh_.param<int>("button_mapping/key_q", config_.button_mapping.key_q, 6);
  pnh_.param<int>("button_mapping/key_e", config_.button_mapping.key_e, 7);
  pnh_.param<int>("button_mapping/key_r", config_.button_mapping.key_r, 8);
  pnh_.param<int>("button_mapping/key_f", config_.button_mapping.key_f, 9);
  pnh_.param<int>("button_mapping/key_g", config_.button_mapping.key_g, 10);
  pnh_.param<int>("button_mapping/key_z", config_.button_mapping.key_z, 11);
  pnh_.param<int>("button_mapping/key_x", config_.button_mapping.key_x, 12);
  pnh_.param<int>("button_mapping/key_c", config_.button_mapping.key_c, 13);
  pnh_.param<int>("button_mapping/key_v", config_.button_mapping.key_v, -1);
  pnh_.param<int>("button_mapping/key_b", config_.button_mapping.key_b, -1);
  
  // Load axis inversion
  pnh_.param<bool>("axis_inversion/ch_l_y", config_.axis_inversion.ch_l_y, true);
  pnh_.param<bool>("axis_inversion/ch_r_y", config_.axis_inversion.ch_r_y, true);
  pnh_.param<bool>("axis_inversion/mouse_y", config_.axis_inversion.mouse_y, true);
  
  // Load scale factors
  pnh_.param<double>("scale_factors/mouse", config_.scale_factors.mouse, 1600.0);
  pnh_.param<double>("scale_factors/ch_l_x", config_.scale_factors.ch_l_x, 1.0);
  pnh_.param<double>("scale_factors/ch_l_y", config_.scale_factors.ch_l_y, 1.0);
  pnh_.param<double>("scale_factors/ch_r_x", config_.scale_factors.ch_r_x, 1.0);
  pnh_.param<double>("scale_factors/ch_r_y", config_.scale_factors.ch_r_y, 1.0);
  
  ROS_INFO("Config loaded successfully");
}

XboxRosBridge::XboxRosBridge()
    : device_route_("/dev/input/js0"), js_fd_(-1),
      axis_values_(6, 0.0), button_values_(14, false) {

  ROS_INFO("XboxRosBridge constructor started");

  loadConfig();
  ROS_INFO("Device route: %s", device_route_.c_str());

  if (!initXboxJoystick()) {
    ROS_ERROR("Failed to initialize Xbox joystick on %s", device_route_.c_str());
    js_fd_ = -1;
  } else {
    ROS_INFO("Xbox Ros Bridge initialized on device: %s", device_route_.c_str());
  }

  dbus_pub_ = nh_.advertise<rm_msgs::DbusData>("/dbus_data", 1);
}

XboxRosBridge::~XboxRosBridge() {
  if (js_fd_ >= 0) {
    close(js_fd_);
  }
}

bool XboxRosBridge::initXboxJoystick() {
  js_fd_ = open(device_route_.c_str(), O_RDONLY | O_NONBLOCK);
  if (js_fd_ < 0) {
    ROS_ERROR("Could not open joystick device: %s", device_route_.c_str());
    return false;
  }
  return true;
}

double XboxRosBridge::normalizeAxis(__s16 axisValue) const {
  return axisValue / 32767.0;
}

void XboxRosBridge::readJoystickEvent() {
  ssize_t bytes = read(js_fd_, &js_, sizeof(struct js_event));
  if (bytes == -1) {
    if (errno != EAGAIN && errno != EWOULDBLOCK) {
      ROS_WARN_THROTTLE(1.0, "Failed to read joystick event");
    }
    return;
  }

  if (js_.type & JS_EVENT_BUTTON) {
    if (js_.number < button_values_.size()) {
      button_values_[js_.number] = js_.value;
    }
  } else if (js_.type & JS_EVENT_AXIS) {
    if (js_.number < axis_values_.size()) {
      axis_values_[js_.number] = normalizeAxis(js_.value);
    }
  }
}

void XboxRosBridge::updateDbusData() {
  // Clear previous data
  dbus_data_ = rm_msgs::DbusData();

  // Left stick (ch_l_x, ch_l_y)
  dbus_data_.ch_l_x = axis_values_[config_.axis_mapping.ch_l_x] * config_.scale_factors.ch_l_x;
  dbus_data_.ch_l_y = config_.axis_inversion.ch_l_y ?
                      -axis_values_[config_.axis_mapping.ch_l_y] * config_.scale_factors.ch_l_y :
                       axis_values_[config_.axis_mapping.ch_l_y] * config_.scale_factors.ch_l_y;

  // Right stick (ch_r_x, ch_r_y)
  dbus_data_.ch_r_x = axis_values_[config_.axis_mapping.ch_r_x] * config_.scale_factors.ch_r_x;
  dbus_data_.ch_r_y = config_.axis_inversion.ch_r_y ?
                      -axis_values_[config_.axis_mapping.ch_r_y] * config_.scale_factors.ch_r_y :
                       axis_values_[config_.axis_mapping.ch_r_y] * config_.scale_factors.ch_r_y;

  // Mouse mapping
  dbus_data_.m_x = axis_values_[config_.axis_mapping.mouse_x] * config_.scale_factors.mouse;
  dbus_data_.m_y = (config_.axis_inversion.mouse_y ?
                    -axis_values_[config_.axis_mapping.mouse_y] :
                     axis_values_[config_.axis_mapping.mouse_y]) * config_.scale_factors.mouse;
  dbus_data_.m_z = 0;

  // Wheel using triggers
  double wheel_lt = axis_values_[config_.axis_mapping.wheel_lt];
  double wheel_rt = axis_values_[config_.axis_mapping.wheel_rt];
  dbus_data_.wheel = wheel_rt - wheel_lt;

  // Right switch (s_r)
  if (config_.button_mapping.s_r_up >= 0 && button_values_[config_.button_mapping.s_r_up]) {
    dbus_data_.s_r = rm_msgs::DbusData::UP;
  } else if (config_.button_mapping.s_r_down >= 0 && button_values_[config_.button_mapping.s_r_down]) {
    dbus_data_.s_r = rm_msgs::DbusData::DOWN;
  } else {
    dbus_data_.s_r = rm_msgs::DbusData::MID;
  }

  // Left switch (s_l) - check combo or single button
  dbus_data_.s_l = rm_msgs::DbusData::MID;
  
  // Check combo buttons for UP
  bool combo_pressed = true;
  for (int btn : config_.button_mapping.s_l_up_combo) {
    if (btn < 0 || !button_values_[btn]) {
      combo_pressed = false;
      break;
    }
  }
  if (combo_pressed) {
    dbus_data_.s_l = rm_msgs::DbusData::UP;
  } else if (config_.button_mapping.s_l_down >= 0 && button_values_[config_.button_mapping.s_l_down]) {
    dbus_data_.s_l = rm_msgs::DbusData::DOWN;
  }

  // Mouse buttons
  dbus_data_.p_l = (config_.button_mapping.p_l >= 0) ? button_values_[config_.button_mapping.p_l] : false;
  dbus_data_.p_r = (config_.button_mapping.p_r >= 0) ? button_values_[config_.button_mapping.p_r] : false;

  // Keyboard mapping
  dbus_data_.key_w = (config_.button_mapping.key_w >= 0) ? button_values_[config_.button_mapping.key_w] : false;
  dbus_data_.key_s = (config_.button_mapping.key_s >= 0) ? button_values_[config_.button_mapping.key_s] : false;
  dbus_data_.key_a = (config_.button_mapping.key_a >= 0) ? button_values_[config_.button_mapping.key_a] : false;
  dbus_data_.key_d = (config_.button_mapping.key_d >= 0) ? button_values_[config_.button_mapping.key_d] : false;
  dbus_data_.key_shift = (config_.button_mapping.key_shift >= 0) ? button_values_[config_.button_mapping.key_shift] : false;
  dbus_data_.key_ctrl = (config_.button_mapping.key_ctrl >= 0) ? button_values_[config_.button_mapping.key_ctrl] : false;
  dbus_data_.key_q = (config_.button_mapping.key_q >= 0) ? button_values_[config_.button_mapping.key_q] : false;
  dbus_data_.key_e = (config_.button_mapping.key_e >= 0) ? button_values_[config_.button_mapping.key_e] : false;
  dbus_data_.key_r = (config_.button_mapping.key_r >= 0) ? button_values_[config_.button_mapping.key_r] : false;
  dbus_data_.key_f = (config_.button_mapping.key_f >= 0) ? button_values_[config_.button_mapping.key_f] : false;
  dbus_data_.key_g = (config_.button_mapping.key_g >= 0) ? button_values_[config_.button_mapping.key_g] : false;
  dbus_data_.key_z = (config_.button_mapping.key_z >= 0) ? button_values_[config_.button_mapping.key_z] : false;
  dbus_data_.key_x = (config_.button_mapping.key_x >= 0) ? button_values_[config_.button_mapping.key_x] : false;
  dbus_data_.key_c = (config_.button_mapping.key_c >= 0) ? button_values_[config_.button_mapping.key_c] : false;
  dbus_data_.key_v = (config_.button_mapping.key_v >= 0) ? button_values_[config_.button_mapping.key_v] : false;
  dbus_data_.key_b = (config_.button_mapping.key_b >= 0) ? button_values_[config_.button_mapping.key_b] : false;

  dbus_data_.stamp = ros::Time::now();
}

void XboxRosBridge::spin() {
  ROS_INFO("XboxRosBridge spin() started");

  int sleep_time = 1000000 / config_.publish_rate; // microseconds

  while (ros::ok()) {
    if (js_fd_ >= 0) {
      readJoystickEvent();
    } else {
      ROS_WARN_THROTTLE(5.0, "Joystick device not available, publishing default data");
    }
    updateDbusData();
    dbus_pub_.publish(dbus_data_);
    
    usleep(sleep_time);
  }
  
  ROS_INFO("XboxRosBridge spin() ended");
}

} // namespace XboxRosBridge
