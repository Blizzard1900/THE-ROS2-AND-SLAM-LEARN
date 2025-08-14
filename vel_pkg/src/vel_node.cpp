#include <rclcpp/rclcpp.hpp>
// #include <geometry_msgs.hpp> // It's include too many headers, so we will include only the necessary ones
#include <geometry_msgs/msg/twist.hpp>
#include <iostream>
int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto n = rclcpp::Node::make_shared("vel_node");

    // Create a publisher for the velocity command
    // Note: The QoS profile is set to 10, which means it will keep the last 10 messages.
    //       This is a common setting for velocity commands to ensure smooth operation.
    //       You can adjust the QoS settings as needed;
    auto vel_pub = n->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel" , 10);
    // std::shared_ptr<rclcpp::Publisher<geometry_msgs::msg::Twist>> velub = n->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    geometry_msgs::msg::Twist msg;

    msg.linear.x = 0.0;
    msg.linear.y = 0.0;
    msg.linear.z = 0.0;
    msg.angular.x = 0.5;
    msg.angular.y = 0.0;
    msg.angular.z = 1.0;

    rclcpp::Rate r(30);

    while(rclcpp::ok())
    {
        static long long count = 0;
        std::cout << "Publishing velocity command: " << msg.linear.x << ", " << msg.linear.y << ", " << msg.linear.z  << ++count<< std::endl;
        // Publish the message
        vel_pub->publish(msg);
        r.sleep();
    }

    return 0;
}


