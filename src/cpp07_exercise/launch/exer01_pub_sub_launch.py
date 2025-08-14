
from launch import LaunchDescription
from launch_ros.actions import Node



def generate_launch_description():
    # 1. launch tow turtlesim_node , one of them should set namespace 
    t1 = Node(package = "turtlesim" , executable="turtlesim_node")
    t2 = Node(package = "turtlesim" , executable="turtlesim_node" , namespace="t2")

    # 2 . conctrol thw second turtlesim turn head 


    # 3. use yourself node , and this node have some limits (must launch after turn head done)

    return LaunchDescription([t1,t2])