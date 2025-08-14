// more recommand  // 更推荐的写法（说明性注释） // More recommended style (explanatory comment)
#include <rclcpp/rclcpp.hpp>  // 引入ROS 2 C++客户端库 // Include ROS 2 C++ client library

// create class by yourself  // 自定义一个类 // Create a class yourself

class MyNode : public rclcpp::Node // MyNode class inherits from rclcpp::Node  // MyNode 类继承自 rclcpp::Node
{
    public:  // 公有成员 // Public members
        MyNode() : Node("hello_node_cpp")  // 构造函数，设置节点名为 hello_node_cpp // Constructor, set node name to hello_node_cpp
        {
                RCLCPP_INFO(this->get_logger(),"hello world!(by inheritance)");  // 使用节点日志器打印问候语 // Use the node’s logger to print greeting
        }  // 构造函数结束 // End constructor
};  // 类定义结束 // End class definition

int main(int argc , char **argv)  // 程序入口 main 函数 // Program entry: main function
{
    // init  // 初始化 rclcpp // Initialize rclcpp
    rclcpp::init(argc, argv);  // 初始化 ROS 2 通信环境 // Initialize ROS 2 communication environment
    auto node = std::make_shared<MyNode>();  // 创建 MyNode 的共享指针实例 // Create a shared_ptr instance of MyNode

    // spin  // 这里不 spin，因此程序将很快退出 // No spin here, so the program will exit quickly
    
    rclcpp::shutdown();  // 清理并关闭 ROS 2 环境 // Cleanup and shut down ROS 2

    // free memory  // 释放内存（shared_ptr 会自动释放） // Free memory (shared_ptr auto releases)

}  // main 结束 // End of main





/* // to print "Hello, world!" in the terminal
// 在终端打印 “Hello, world!” 的示例 // Example to print "Hello, world!" in the terminal

#include <rclcpp/rclcpp.hpp>
// auto node = rclcpp::Node::make_shared("helloworld_node");   // error
// auto node = std::shared_ptr<rclcpp::Node>(new rclcpp::Node("helloworld_node")); // AC

int main(int argc , char ** argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("helloworld_node");   // std::shared_ptr<rclcpp::Node> helloworld_node is ok too

    RCLCPP_INFO(node->get_logger(), "Hello, world!");  // Use the node's logger to print the message
    rclcpp::shutdown();
    
    return 0;
}
*/