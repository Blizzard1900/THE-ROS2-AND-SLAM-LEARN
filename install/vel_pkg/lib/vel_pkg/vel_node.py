#!/usr/bin/env python3
# coding: utf-8
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist

def main(args=None):
    rclpy.init(args=args)
    node = Node('vel_node')

    vel_pub = node.create_publisher(Twist, '/cmd_vel', 10)

    msg = Twist()
    msg.linear.x = 0.0
    msg.linear.y = 0.0
    msg.linear.z = 0.0
    msg.angular.x = 0.5
    msg.angular.y = 0.0
    msg.angular.z = 1.0

    count = 0
    rate = node.create_rate(30)

    while rclpy.ok():
        count += 1
        print(f'Publishing velocity command: {msg.linear.x}, {msg.linear.y}, {msg.linear.z} {count}')
        vel_pub.publish(msg)
        rate.sleep()

    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
