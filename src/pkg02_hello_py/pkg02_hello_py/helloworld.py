
import rclpy

from rclpy.node import Node

class MyNode(Node):
    def __init__(self):
        super().__init__('hello_node_py')
        self.get_logger().info('Hello, world! (by inheritance)')
def main():
    # print('Hi from pkg02_hello_py.')
    rclpy.init()
    node = MyNode()

    rclpy.shutdown()
    pass

if __name__ == '__main__':
    main()
