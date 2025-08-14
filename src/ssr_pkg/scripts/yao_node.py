#!/usr/bin/env python3
# coding: utf-8

import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class YaoNode(Node):
    def __init__(self):
        super().__init__('yao_node')
        self.pub = self.create_publisher(String, 'gie_gie_dai_wo', 10)
        self.get_logger().warning('dddddddddddd') # show yellow warning
        self.timer = self.create_timer(0.1, self.timer_cb)  # 10 Hz

    def timer_cb(self):
        #self.get_logger().info(f'I will refresh screen~~~! running from: {__file__}')
        self.get_logger().info('i am a cute girl')
        msg = String()
        msg.data = 'giegie_dai_wo'
        self.pub.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = YaoNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
