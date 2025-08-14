#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>

std::shared_ptr<rclcpp::Node> node;

void radar_callback(sensor_msgs::msg::LaserScan msg)
{
    // std::cout << msg.ranges[180] << std::endl;
    // std::cout << "some Blocked in front of the sensor " <<
    // "distance : " << msg.ranges[180] << std::endl;
    int nNum = msg.ranges.size();

    int nMid = nNum / 2;
    float fMidDist = msg.ranges[nMid];
    RCLCPP_INFO(node->get_logger(), "ranges[%d] = %f m", nMid, fMidDist);

}

int main(int argc , char **argv)
{
    rclcpp::init(argc,argv);

    // Create a node with the name "radar_node"
    node = std::make_shared<rclcpp::Node>("radar_node");

    // rclcpp::Subscription<sensor_msgs::msg::LaserScan::SharedPtr> suber =
    auto suber = node->create_subscription<sensor_msgs::msg::LaserScan>("/scan" , 10 , &radar_callback);
    rclcpp::Rate loop_rate(10); // 10 Hz
    // why is uncessary to use while_loop?
    // answer: Because the rclcpp::spin(node) will block the thread until shutdown is called.
        rclcpp::spin(node);

    return 0;
}
// colcon build --symlink-install --package-select radar_pkg

 
