# kai_hei.launch.py

from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ssr_pkg',
            executable='chao_node',
            name='chao_node'
        ),
        Node(
            package='ssr_pkg',
            executable='yao_node',
            name='yao_node'
        ),
        Node(
            package='atr_pkg',
            executable='ma_node',
            name='ma_node',
            output='screen',
            emulate_tty=True  # ✅ Preserves terminal colors
        )
    ])

