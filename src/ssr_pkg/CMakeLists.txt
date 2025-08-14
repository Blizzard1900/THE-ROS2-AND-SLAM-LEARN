cmake_minimum_required(VERSION 3.8)
project(ssr_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(chao_node src/chao_node.cpp)
add_executable(yao_node src/yao_node.cpp)
# it should be rclcpp, not rclpy and place std_msgs after rclcpp
ament_target_dependencies(chao_node rclcpp std_msgs)
ament_target_dependencies(yao_node rclcpp std_msgs)
# this line is used to link the include directory to the target
target_link_directories(chao_node
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
) 
target_link_directories(yao_node
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
) 


install(TARGETS
  chao_node
  yao_node
  DESTINATION lib/${PROJECT_NAME}
)

# install Python scripts
install(PROGRAMS
  scripts/chao_node.py
  scripts/yao_node.py
  DESTINATION lib/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
