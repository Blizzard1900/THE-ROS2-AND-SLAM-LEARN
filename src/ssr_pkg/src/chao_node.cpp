#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

int main(int argc , char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("chao_node");
    auto pub = node->create_publisher<std_msgs::msg::String>("get_car", 10);
    
    std_msgs::msg::String msg;
    msg.data = "Get_car,_I_am_chao";
    rclcpp::Rate loop_rate(10); // 10 Hz

    while(rclcpp::ok())
    {
        std::cout << "I will fresh!!!" << std::endl;
        pub->publish(msg);
        loop_rate.sleep();
    }



    return 0;
}