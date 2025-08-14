#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

//-------------------------------------
void chao_callback(std_msgs::msg::String::SharedPtr msg)
{
    RCLCPP_INFO(rclcpp::get_logger("ma_node"), "Received: '%s'", msg->data.c_str());
    // RCLCPP_INFO(msgs.data.c_str()); // this will not work, because msgs is not a string


    // if cout Chinese characters, it will not work should setlocale(LC_ALL, "zh_CN.UTF-8");


    // it can show time
    // and tolower (RCLCPP_INFO) will error (different to ROS1)
    // rclcpp_info(rclcpp::get_logger("ma_node"), "Received: '%s'", msg->data.c_str());
    // std::cout << msg->data << std::endl;
}
//-------------------------------------

// use to receive messages from another topic and show it
// this is a callback function for another topic
// it will be called when a message is received on the "gie_gie_dai_wo" topic
void yao_callback(const std_msgs::msg::String::SharedPtr msg)
{
    RCLCPP_WARN(rclcpp::get_logger("ma_node"), "Received: '%s'", msg->data.c_str());
    // std::cout << msg->data << std::endl;
}
//-------------------------------------

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    // auto node = rclcpp::Node::make_shared("ma_node");
    // auto sub = node->create_subscription<std_msgs::msg::String>("get_car", 10, chao_callback);
    std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("ma_node");
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub = node->create_subscription<std_msgs::msg::String>(
        "get_car", 10, chao_callback);

    std::shared_ptr<rclcpp::Node> nh= rclcpp::Node::make_shared("ma_node");
    
    auto suber = nh->create_subscription<std_msgs::msg::String>(
        "gie_gie_dai_wo", 10, yao_callback);
    

    while(rclcpp::ok())
    {
        rclcpp::spin_some(node); 
        rclcpp::spin_some(nh);
    }

    return 0;
}
