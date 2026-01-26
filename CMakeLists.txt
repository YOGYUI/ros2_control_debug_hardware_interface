cmake_minimum_required(VERSION 3.12)
project(ros2_control_debug_test)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall)
    add_compile_options(-Wextra)
    add_compile_options(-Wno-unused-parameter)
endif()
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    message("${PROJECT_NAME}: You did not request a specific build type: selecting 'Release'.")
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(ament_cmake REQUIRED)
find_package(controller_manager REQUIRED)
find_package(controller_manager_msgs REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)

include_directories(include)

###
add_library(my_hardware_interface SHARED 
   src/my_hardware_interface.cpp)
target_link_libraries(my_hardware_interface PUBLIC 
    ${controller_manager_msgs_TARGETS}
    controller_manager::controller_manager
    hardware_interface::hardware_interface
    pluginlib::pluginlib
    rclcpp::rclcpp
    rclcpp_lifecycle::rclcpp_lifecycle
)
target_include_directories(my_hardware_interface PRIVATE include)

pluginlib_export_plugin_description_file(hardware_interface hardware_interface_plugin.xml)

###
add_executable(my_ros2_control_node 
    src/my_ros2_control_node.cpp)
ament_target_dependencies(my_ros2_control_node
    controller_manager
    rclcpp
)

### INSTALL
install(TARGETS my_hardware_interface
    EXPORT export_${PROJECT_NAME}
    DESTINATION lib
)
install(TARGETS my_ros2_control_node
    DESTINATION lib/${PROJECT_NAME}
)
install(DIRECTORY
    config
    description
    launch
    DESTINATION share/${PROJECT_NAME}
)

### EXPORTS
ament_export_libraries(my_ros2_control_node)

# Export modern CMake targets
ament_export_targets(export_${PROJECT_NAME})

ament_export_dependencies(
    hardware_interface
    pluginlib
    rclcpp
    rclcpp_lifecycle
    controller_manager
    controller_manager_msgs
    hardware_interface
    pluginlib
    rclcpp
    rclcpp_lifecycle
)

ament_package()

if(BUILD_TESTING)
endif()