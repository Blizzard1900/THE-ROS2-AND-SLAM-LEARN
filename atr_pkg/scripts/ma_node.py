#!/usr/bin/env python3
# coding: utf-8

import locale
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class MaNode(Node):
    def __init__(self):
        super().__init__('ma_node')
        # 如果需要中文终端输出，尝试设置本地化（系统需支持）
        try:
            locale.setlocale(locale.LC_ALL, 'zh_CN.UTF-8')
        except locale.Error:
            pass

        self.sub_get_car = self.create_subscription(
            String,
            'get_car',
            self.chao_callback,
            10
        )
        self.sub_giegie = self.create_subscription(
            String,
            'gie_gie_dai_wo',
            self.yao_callback,
            10
        )
        self.get_logger().info('ma_node started, waiting for messages...')

    def chao_callback(self, msg: String):
        # 对应 C++ chao_callback (INFO)
        self.get_logger().info(f"Received (get_car): '{msg.data}'")

    def yao_callback(self, msg: String):
        # 对应 C++ yao_callback (WARN)
        self.get_logger().warn(f"Received (gie_gie_dai_wo): '{msg.data}'")

def main(args=None):
    rclpy.init(args=args)
    node = MaNode()
    try:
        rclpy.spin(node)     # 事件循环，内部处理两个订阅
    except KeyboardInterrupt:
        pass
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
