import os
import sys
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import Command
from ament_index_python.packages import get_package_share_directory
from launch_ros.parameter_descriptions import ParameterFile

PACKAGE_NAME = "ros2_control_debug_test"

def generate_launch_description() -> LaunchDescription:
    ld = LaunchDescription()

    pkg_share_dir = get_package_share_directory(PACKAGE_NAME)
    urdf_file_path = os.path.join(pkg_share_dir, "description", "robot.urdf.xacro") 
    cfg_file_path = os.path.join(pkg_share_dir, "config", "ros2_controllers.yaml")

    robot_description = {
        "robot_description": Command([
            "xacro ", urdf_file_path,
        ])
    }

    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        output="screen",
        parameters=[
            robot_description
        ]
    )
    ld.add_action(robot_state_publisher_node)

    ros2_control_node = Node(
        package="ros2_control_debug_test",
        executable="my_ros2_control_node",
        output="screen",
        parameters=[
            robot_description,
            ParameterFile(cfg_file_path, allow_substs=True),
        ],
        # prefix=['gdbserver localhost:1234'],
        emulate_tty=True
    )
    ld.add_action(ros2_control_node)

    return ld
