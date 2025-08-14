#!/usr/bin/env python3
# coding: utf-8

import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class ChaoNode(Node):
    def __init__(self):
        super().__init__('chao_node')
        self.pub = self.create_publisher(String, 'get_car', 10)
        self.get_logger().warning('you are die ~~~')
        self.timer = self.create_timer(0.1, self.timer_cb)  # 10 Hz

    def timer_cb(self):
        self.get_logger().info(f'I will refresh screen~~~! running from: {__file__}')
        msg = String()
        msg.data = 'guo_fu_ma_chao,dai_fei'
        self.pub.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = ChaoNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
