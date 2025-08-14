#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>
#include <geometry_msgs/msg/twist.hpp>

std::shared_ptr<rclcpp::Node> node;
geometry_msgs::msg::Twist twist_msg;

void radar_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
    int nNum = msg->ranges.size();
    int nMid = nNum / 2;
    float fMidDist = msg->ranges[nMid];
    RCLCPP_INFO(node->get_logger(), "ranges[%d] = %f m", nMid, fMidDist);

    // Example logic to adjust twist message based on distance
    if (fMidDist < 1.0) {
        twist_msg.linear.x = 0.0; // Stop if too close
        twist_msg.angular.z = 0.5; // Turn right
    } else {
        twist_msg.linear.x = 0.5; // Move forward
        twist_msg.angular.z = 0.0; // No turn
    }
}
int main(int argc , char **argv)
{
    rclcpp::init(argc , argv);
    // Create a node with the name "radar_behavior"
    node = std::make_shared<rclcpp::Node>("radar_behavior");

    auto pub = node->create_publisher<geometry_msgs::msg::Twist>(
        "/cmd_vel", 10
    );

    auto sub = node->create_subscription<sensor_msgs::msg::LaserScan>(
        "/scan", 10 , &radar_callback
    );
    twist_msg.linear.x = 0.5;
    twist_msg.angular.z = 0.5;
    twist_msg.angular.y = 0.0;
    twist_msg.angular.x = 0.0;
    twist_msg.linear.y = 0.0;
    twist_msg.linear.z = 0.0;
    
    pub->publish(twist_msg);

    // spin the node to keep it alive and process callbacks
    rclcpp::spin(node);

    rclcpp::shutdown();


    return 0;
}