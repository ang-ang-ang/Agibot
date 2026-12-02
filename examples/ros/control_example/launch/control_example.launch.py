from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='gdk_example',
            executable='control_example',
            name='example_node',
            output='screen'
        )
    ])