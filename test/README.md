# Testing Key Mapping Functionality

## Overview

This document describes the test suite for validating the Xbox controller key mapping functionality in the `xbox_virtual_dbus` package.

## Test Structure

The test suite is located in the `test/` directory and includes:

- `test_xbox_ros_bridge.cpp`: Unit tests for the XboxRosBridge class

## What is Tested

### 1. Configuration Loading
- Verifies that the configuration is loaded correctly from ROS parameters
- Tests default values when parameters are not set

### 2. Axis Mapping Tests
- **Left Stick Mapping**: Tests that left stick X/Y axes (indices 0, 1) are correctly mapped to `ch_l_x` and `ch_l_y`
- **Right Stick Mapping**: Tests that right stick X/Y axes (indices 3, 4) are correctly mapped to `ch_r_x` and `ch_r_y`
- **Trigger to Wheel Mapping**: Tests that left trigger (index 2) and right trigger (index 5) are correctly mapped to the wheel value
- **Mouse Mapping**: Tests that right stick axes are also mapped to mouse movement (`m_x`, `m_y`)

### 3. Axis Inversion Tests
- Verifies that the Y-axis inversions work correctly:
  - `ch_l_y`: Left stick Y should be inverted
  - `ch_r_y`: Right stick Y should be inverted
  - `mouse_y`: Mouse Y should be inverted

### 4. Scale Factor Tests
- Tests that scale factors are applied correctly:
  - Mouse movement scale (default 1600.0)
  - Channel scale factors for left and right sticks
  - Zero scale factors to disable certain channels

### 5. Button Mapping Tests
- **Mouse Buttons**: 
  - `p_l` (A button, index 0)
  - `p_r` (B button, index 1)
- **Switch Mapping**:
  - `s_r_up` (D-Pad Up, index 12)
  - `s_r_down` (D-Pad Down, index 13)
  - `s_l_down` (Back button, index 6)
- **Combo Button Mapping**:
  - `s_l_up_combo` (LB + RB combo, indices [4, 5])

### 6. Keyboard Key Mapping Tests
- Tests all keyboard key mappings from Xbox buttons:
  - `key_w` → Y button (index 3)
  - `key_s` → A button (index 0)
  - `key_a` → X button (index 2)
  - `key_d` → B button (index 1)
  - `key_shift` → LB button (index 4)
  - `key_ctrl` → RB button (index 5)
  - `key_q` → Back button (index 6)
  - `key_e` → Start button (index 7)
  - `key_r` → Left Stick button (index 8)
  - `key_f` → Right Stick button (index 9)
  - `key_g` → D-Pad Left (index 10)
  - `key_z` → D-Pad Right (index 11)
  - `key_x` → D-Pad Up (index 12)
  - `key_c` → D-Pad Down (index 13)

### 7. Unmapped Keys Tests
- Verifies that keys with negative indices (-1) are handled correctly:
  - `key_v` → Not mapped
  - `key_b` → Not mapped

### 8. Complete Configuration Test
- Tests the entire configuration as specified in `xbox_mapping.yaml`
- Ensures all mappings work together correctly

## Running the Tests

### Prerequisites

1. ROS (Noetic, Melodic, or compatible version)
2. Required ROS packages:
   - `roscpp`
   - `sensor_msgs`
   - `rm_msgs`
   - `rm_common`
   - Other dependencies listed in `package.xml`

### Build with Tests Enabled

```bash
# In your catkin workspace
cd ~/catkin_ws
catkin_make -DCATKIN_ENABLE_TESTING=ON

# Or using catkin tools
catkin build xbox_virtual_dbus --make-args tests
```

### Run All Tests

```bash
# Run all tests
catkin_make run_tests

# Or run specific package tests
catkin_make run_tests_xbox_virtual_dbus

# Or using catkin tools
catkin test xbox_virtual_dbus
```

### Run Tests with Verbose Output

```bash
# Using rostest
rostest xbox_virtual_dbus test_xbox_ros_bridge.cpp

# Or directly run the test executable
./devel/lib/xbox_virtual_dbus/xbox_virtual_dbus_test
```

### View Test Results

```bash
# View test results
catkin_test_results build/xbox_virtual_dbus
```

## Test Approach

The tests focus on verifying that:

1. **Configuration is correctly loaded** from ROS parameters
2. **Mappings are correctly defined** in the data structures
3. **The bridge can be constructed** even without a physical joystick device

Note: The tests do not require a physical Xbox controller to be connected. They verify that the configuration and mapping logic is correctly implemented. For integration testing with actual hardware, you would need to:

1. Connect an Xbox controller to `/dev/input/js0`
2. Run the node with `roslaunch xbox_virtual_dbus xbox_virtual_dbus.launch`
3. Monitor the `/dbus_data` topic with `rostopic echo /dbus_data`
4. Press buttons and move sticks to verify the output

## Expected Behavior

When all tests pass, you should see output similar to:

```
[==========] Running 14 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 14 tests from XboxRosBridgeTest
[ RUN      ] XboxRosBridgeTest.TestConfigLoading
[       OK ] XboxRosBridgeTest.TestConfigLoading
[ RUN      ] XboxRosBridgeTest.TestLeftStickMapping
[       OK ] XboxRosBridgeTest.TestLeftStickMapping
...
[----------] 14 tests from XboxRosBridgeTest (XX ms total)

[==========] 14 tests from 1 test suite ran. (XX ms total)
[  PASSED  ] 14 tests.
```

## Continuous Integration

To integrate these tests into a CI pipeline:

```yaml
# Example for GitHub Actions
- name: Build and test
  run: |
    source /opt/ros/noetic/setup.bash
    cd ~/catkin_ws
    catkin_make -DCATKIN_ENABLE_TESTING=ON
    catkin_make run_tests_xbox_virtual_dbus
    catkin_test_results build/xbox_virtual_dbus
```

## Troubleshooting

### Test Failures

1. **"Could not open joystick device"** - This is expected if no device is connected. Tests should still pass.
2. **Parameter not found** - Ensure ROS parameter server is running and parameters are set correctly.
3. **Build errors** - Ensure all dependencies are installed via `rosdep install --from-paths src --ignore-src -r -y`

### Manual Verification

For manual verification of key mappings with a real controller:

```bash
# Terminal 1: Start the node
roslaunch xbox_virtual_dbus xbox_virtual_dbus.launch

# Terminal 2: Monitor output
rostopic echo /dbus_data

# Now press buttons and move sticks to verify:
# - Left stick X/Y appears in ch_l_x, ch_l_y
# - Right stick X/Y appears in ch_r_x, ch_r_y
# - Triggers affect the wheel value
# - Buttons activate keyboard keys
# etc.
```

## Test Coverage

The current test suite covers:
- ✅ Configuration loading
- ✅ Axis mapping definitions
- ✅ Button mapping definitions
- ✅ Combo button support
- ✅ Axis inversion configuration
- ✅ Scale factor configuration
- ✅ Handling of unmapped keys
- ✅ Complete end-to-end configuration

Future improvements could include:
- Mock joystick event injection for integration testing
- Validation of actual DbusData output values
- Edge case testing (out-of-range indices, invalid configurations)
