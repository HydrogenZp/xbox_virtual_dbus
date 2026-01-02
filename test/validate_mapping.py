#!/usr/bin/env python3
"""
Simple validation script to verify the key mapping configuration.

This script validates that the xbox_mapping.yaml file contains valid
mappings and that all expected keys are present.
"""

import sys
import yaml
from pathlib import Path


def load_config(config_path):
    """Load the xbox mapping configuration."""
    with open(config_path, 'r') as f:
        return yaml.safe_load(f)


def validate_axis_mapping(axis_mapping):
    """Validate axis mapping configuration."""
    print("Validating axis mapping...")
    
    required_axes = ['ch_l_x', 'ch_l_y', 'ch_r_x', 'ch_r_y', 'wheel_lt', 'wheel_rt', 'mouse_x', 'mouse_y']
    
    for axis in required_axes:
        if axis not in axis_mapping:
            print(f"  ❌ Missing axis mapping: {axis}")
            return False
        
        value = axis_mapping[axis]
        if not isinstance(value, int):
            print(f"  ❌ Invalid axis mapping for {axis}: {value} (must be integer)")
            return False
        
        if value < 0 or value > 5:
            print(f"  ⚠️  Warning: axis mapping for {axis} is {value} (expected 0-5)")
        
        print(f"  ✅ {axis}: {value}")
    
    return True


def validate_button_mapping(button_mapping):
    """Validate button mapping configuration."""
    print("\nValidating button mapping...")
    
    required_buttons = ['p_l', 'p_r', 's_r_up', 's_r_down', 's_l_down']
    required_keys = ['key_w', 'key_s', 'key_a', 'key_d', 'key_shift', 'key_ctrl', 
                     'key_q', 'key_e', 'key_r', 'key_f', 'key_g', 'key_z', 
                     'key_x', 'key_c', 'key_v', 'key_b']
    
    # Validate simple button mappings
    for button in required_buttons:
        if button not in button_mapping:
            print(f"  ❌ Missing button mapping: {button}")
            return False
        
        value = button_mapping[button]
        if not isinstance(value, int):
            print(f"  ❌ Invalid button mapping for {button}: {value} (must be integer)")
            return False
        
        if value >= 0 and (value < 0 or value > 13):
            print(f"  ⚠️  Warning: button mapping for {button} is {value} (expected 0-13 or -1 for unmapped)")
        
        print(f"  ✅ {button}: {value}")
    
    # Validate combo button mapping
    if 's_l_up_combo' not in button_mapping:
        print(f"  ❌ Missing button mapping: s_l_up_combo")
        return False
    
    combo = button_mapping['s_l_up_combo']
    if not isinstance(combo, list):
        print(f"  ❌ Invalid combo mapping: {combo} (must be list)")
        return False
    
    print(f"  ✅ s_l_up_combo: {combo}")
    
    # Validate keyboard mappings
    for key in required_keys:
        if key not in button_mapping:
            print(f"  ❌ Missing keyboard mapping: {key}")
            return False
        
        value = button_mapping[key]
        if not isinstance(value, int):
            print(f"  ❌ Invalid keyboard mapping for {key}: {value} (must be integer)")
            return False
        
        # -1 is valid for unmapped keys
        if value >= 0 and (value < 0 or value > 13):
            print(f"  ⚠️  Warning: keyboard mapping for {key} is {value} (expected 0-13 or -1 for unmapped)")
        
        status = "✅" if value >= 0 else "⚪"
        print(f"  {status} {key}: {value}")
    
    return True


def validate_axis_inversion(axis_inversion):
    """Validate axis inversion configuration."""
    print("\nValidating axis inversion...")
    
    required_inversions = ['ch_l_y', 'ch_r_y', 'mouse_y']
    
    for axis in required_inversions:
        if axis not in axis_inversion:
            print(f"  ❌ Missing axis inversion: {axis}")
            return False
        
        value = axis_inversion[axis]
        if not isinstance(value, bool):
            print(f"  ❌ Invalid axis inversion for {axis}: {value} (must be boolean)")
            return False
        
        print(f"  ✅ {axis}: {value}")
    
    return True


def validate_scale_factors(scale_factors):
    """Validate scale factors configuration."""
    print("\nValidating scale factors...")
    
    required_scales = ['mouse', 'ch_l_x', 'ch_l_y', 'ch_r_x', 'ch_r_y']
    
    for scale in required_scales:
        if scale not in scale_factors:
            print(f"  ❌ Missing scale factor: {scale}")
            return False
        
        value = scale_factors[scale]
        if not isinstance(value, (int, float)):
            print(f"  ❌ Invalid scale factor for {scale}: {value} (must be number)")
            return False
        
        print(f"  ✅ {scale}: {value}")
    
    return True


def validate_config(config_path):
    """Validate the entire configuration."""
    print(f"Loading configuration from: {config_path}\n")
    
    try:
        config = load_config(config_path)
    except Exception as e:
        print(f"❌ Failed to load configuration: {e}")
        return False
    
    if 'xbox_virtual_dbus' not in config:
        print("❌ Missing 'xbox_virtual_dbus' root key in config")
        return False
    
    config = config['xbox_virtual_dbus']
    
    # Check basic settings
    print("Validating basic settings...")
    if 'device' in config:
        print(f"  ✅ device: {config['device']}")
    else:
        print("  ⚠️  No device specified (will use default)")
    
    if 'publish_rate' in config:
        print(f"  ✅ publish_rate: {config['publish_rate']} Hz")
    else:
        print("  ⚠️  No publish_rate specified (will use default)")
    
    print()
    
    # Validate each section
    all_valid = True
    
    if 'axis_mapping' in config:
        all_valid &= validate_axis_mapping(config['axis_mapping'])
    else:
        print("❌ Missing axis_mapping section")
        all_valid = False
    
    if 'button_mapping' in config:
        all_valid &= validate_button_mapping(config['button_mapping'])
    else:
        print("❌ Missing button_mapping section")
        all_valid = False
    
    if 'axis_inversion' in config:
        all_valid &= validate_axis_inversion(config['axis_inversion'])
    else:
        print("❌ Missing axis_inversion section")
        all_valid = False
    
    if 'scale_factors' in config:
        all_valid &= validate_scale_factors(config['scale_factors'])
    else:
        print("❌ Missing scale_factors section")
        all_valid = False
    
    return all_valid


def main():
    """Main entry point."""
    # Find the config file
    script_dir = Path(__file__).parent
    config_path = script_dir.parent / 'config' / 'xbox_mapping.yaml'
    
    if not config_path.exists():
        print(f"❌ Configuration file not found: {config_path}")
        return 1
    
    print("=" * 70)
    print("Xbox Virtual Dbus Key Mapping Validation")
    print("=" * 70)
    print()
    
    if validate_config(config_path):
        print("\n" + "=" * 70)
        print("✅ All validations passed!")
        print("=" * 70)
        return 0
    else:
        print("\n" + "=" * 70)
        print("❌ Validation failed!")
        print("=" * 70)
        return 1


if __name__ == '__main__':
    sys.exit(main())
