#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

int main(int argc , char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("yao_node");
    auto pub = node->create_publisher<std_msgs::msg::String>("gie_gie_dai_wo", 10);

    rclcpp::Rate loop_rate(10); // 10 Hz
    std_msgs::msg::String msg;
    msg.data = "dddddd_I_am_a_cute_gril";

    while (rclcpp::ok())
    {
        pub->publish(msg);
        std::cout << "+++++++" << std::endl;
        loop_rate.sleep();
    }

    return 0;
}