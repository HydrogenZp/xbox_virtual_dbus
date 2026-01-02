#!/usr/bin/env python3
"""
Manual testing helper for Xbox key mapping.

This script helps test the key mapping by showing a reference guide
of all the button/axis mappings while you test with a real controller.

Run this alongside:
  roslaunch xbox_virtual_dbus xbox_virtual_dbus.launch
  rostopic echo /dbus_data
"""

import sys


def print_header():
    """Print the header."""
    print("=" * 80)
    print("Xbox Virtual Dbus - Key Mapping Reference")
    print("=" * 80)
    print()


def print_axis_mappings():
    """Print axis mapping reference."""
    print("AXIS MAPPINGS:")
    print("-" * 80)
    print("Xbox Controller           → Output Field      → Config Index")
    print("-" * 80)
    print("Left Stick X              → ch_l_x            → axis 0")
    print("Left Stick Y (inverted)   → ch_l_y            → axis 1")
    print("Right Stick X             → ch_r_x            → axis 3")
    print("Right Stick Y (inverted)  → ch_r_y            → axis 4")
    print("Left Trigger              → wheel (negative)  → axis 2")
    print("Right Trigger             → wheel (positive)  → axis 5")
    print("Right Stick X             → m_x (mouse)       → axis 3")
    print("Right Stick Y (inverted)  → m_y (mouse)       → axis 4")
    print()
    print("Scale Factors:")
    print("  - ch_l_x: 0.0 (disabled)")
    print("  - ch_l_y: 0.0 (disabled)")
    print("  - ch_r_x: 2.0")
    print("  - ch_r_y: 2.0")
    print("  - mouse: 1600.0")
    print()


def print_button_mappings():
    """Print button mapping reference."""
    print("BUTTON MAPPINGS:")
    print("-" * 80)
    print("Xbox Controller           → Output Field      → Config Index")
    print("-" * 80)
    
    print("\nMouse Buttons:")
    print("  A Button (Green)        → p_l               → button 0")
    print("  B Button (Red)          → p_r               → button 1")
    
    print("\nRight Switch (s_r):")
    print("  D-Pad Up                → s_r = UP          → button 12")
    print("  D-Pad Down              → s_r = DOWN        → button 13")
    print("  (none)                  → s_r = MID         → (default)")
    
    print("\nLeft Switch (s_l):")
    print("  LB + RB (combo)         → s_l = UP          → buttons [4, 5]")
    print("  Back Button             → s_l = DOWN        → button 6")
    print("  (none)                  → s_l = MID         → (default)")
    
    print("\nKeyboard Mappings:")
    print("  Y Button (Yellow)       → key_w             → button 3")
    print("  A Button (Green)        → key_s             → button 0")
    print("  X Button (Blue)         → key_a             → button 2")
    print("  B Button (Red)          → key_d             → button 1")
    print("  LB (Left Bumper)        → key_shift         → button 4")
    print("  RB (Right Bumper)       → key_ctrl          → button 5")
    print("  Back Button             → key_q             → button 6")
    print("  Start Button            → key_e             → button 7")
    print("  Left Stick Press        → key_r             → button 8")
    print("  Right Stick Press       → key_f             → button 9")
    print("  D-Pad Left              → key_g             → button 10")
    print("  D-Pad Right             → key_z             → button 11")
    print("  D-Pad Up                → key_x             → button 12")
    print("  D-Pad Down              → key_c             → button 13")
    print("  (not mapped)            → key_v             → -1")
    print("  (not mapped)            → key_b             → -1")
    print()


def print_testing_instructions():
    """Print testing instructions."""
    print("TESTING INSTRUCTIONS:")
    print("-" * 80)
    print("1. Connect your Xbox controller to /dev/input/js0")
    print("2. Open three terminals:")
    print()
    print("   Terminal 1 - Run the node:")
    print("     roslaunch xbox_virtual_dbus xbox_virtual_dbus.launch")
    print()
    print("   Terminal 2 - Monitor the output:")
    print("     rostopic echo /dbus_data")
    print()
    print("   Terminal 3 - Keep this reference open:")
    print("     python3 test/manual_test_guide.py")
    print()
    print("3. Test each mapping:")
    print("   - Move the left stick and verify ch_l_x, ch_l_y values (should be 0 due to scale)")
    print("   - Move the right stick and verify ch_r_x, ch_r_y values (scaled by 2.0)")
    print("   - Move the right stick and verify m_x, m_y values (scaled by 1600)")
    print("   - Press triggers and verify wheel value changes")
    print("   - Press buttons and verify corresponding key_* fields become true")
    print("   - Press D-Pad Up/Down and verify s_r changes (UP/MID/DOWN)")
    print("   - Press LB+RB together and verify s_l becomes UP")
    print("   - Press Back and verify s_l becomes DOWN")
    print()


def print_troubleshooting():
    """Print troubleshooting tips."""
    print("TROUBLESHOOTING:")
    print("-" * 80)
    print("❌ No controller detected:")
    print("   - Check if controller is connected: ls -l /dev/input/js*")
    print("   - Verify device permissions: sudo chmod 666 /dev/input/js0")
    print()
    print("❌ Values not changing:")
    print("   - Check if node is running: rosnode list | grep xbox")
    print("   - Check topic: rostopic list | grep dbus")
    print("   - Check for errors: rosnode info /xbox_virtual_dbus")
    print()
    print("❌ Wrong values:")
    print("   - Verify configuration: cat config/xbox_mapping.yaml")
    print("   - Check if custom config is loaded")
    print("   - Review node logs for parameter loading")
    print()


def print_expected_behavior():
    """Print expected behavior examples."""
    print("EXPECTED BEHAVIOR EXAMPLES:")
    print("-" * 80)
    print("When you press A button:")
    print("  - p_l: true")
    print("  - key_s: true")
    print()
    print("When you move right stick right:")
    print("  - ch_r_x: positive value (scaled by 2.0)")
    print("  - m_x: positive value (scaled by 1600.0)")
    print()
    print("When you press both LB + RB:")
    print("  - key_shift: true")
    print("  - key_ctrl: true")
    print("  - s_l: 1 (UP)")
    print()
    print("When you press D-Pad Up:")
    print("  - key_x: true")
    print("  - s_r: 1 (UP)")
    print()


def main():
    """Main entry point."""
    print_header()
    print_axis_mappings()
    print_button_mappings()
    print_testing_instructions()
    print_expected_behavior()
    print_troubleshooting()
    
    print("=" * 80)
    print("Keep this guide open while testing with your controller!")
    print("=" * 80)
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
