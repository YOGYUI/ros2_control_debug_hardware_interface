#include <rclcpp/logging.hpp>
#include "ros2_control_debug_test/my_hardware_interface.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"

namespace my_hardware_interface
{
auto logger = rclcpp::get_logger("myHardwareInterface");

myHardwareInterface::myHardwareInterface()
{

}

myHardwareInterface::~myHardwareInterface()
{

}

hardware_interface::CallbackReturn 
myHardwareInterface::on_init(const hardware_interface::HardwareInfo& system_info)
{
    if (hardware_interface::SystemInterface::on_init(system_info) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_init");
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_configure(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_configure(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_configure");
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_cleanup(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_cleanup(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_cleanup");
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_shutdown(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_shutdown(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_shutdown");
    return hardware_interface::CallbackReturn::SUCCESS; 
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_activate(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_activate(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_activate");
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_deactivate(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_deactivate(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_deactivate");
    return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn 
myHardwareInterface::on_error(const rclcpp_lifecycle::State& previous_state)
{
    if (hardware_interface::SystemInterface::on_error(previous_state) != hardware_interface::CallbackReturn::SUCCESS) {
        return hardware_interface::CallbackReturn::ERROR;
    }
    RCLCPP_INFO(logger, "on_error");
    return hardware_interface::CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> 
myHardwareInterface::export_state_interfaces()
{
    std::vector<hardware_interface::StateInterface> state_interfaces;

    state_interfaces.emplace_back(hardware_interface::StateInterface(
        "joint_1", hardware_interface::HW_IF_POSITION, &state_joint_positions_[0]));
    state_interfaces.emplace_back(hardware_interface::StateInterface(
        "joint_1", hardware_interface::HW_IF_VELOCITY, &state_joint_velocities_[0]));
    
    return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> 
myHardwareInterface::export_command_interfaces()
{
    std::vector<hardware_interface::CommandInterface> command_interfaces;

    command_interfaces.emplace_back(hardware_interface::CommandInterface(
        "joint_1", hardware_interface::HW_IF_POSITION, &command_joint_positions_[0]));

    return command_interfaces;
}

hardware_interface::return_type 
myHardwareInterface::prepare_command_mode_switch(const std::vector<std::string>& start_interfaces, 
                                                 const std::vector<std::string>& stop_interfaces)
{
    return hardware_interface::return_type::OK;
}

hardware_interface::return_type 
myHardwareInterface::perform_command_mode_switch(const std::vector<std::string>& start_interfaces, 
                                                 const std::vector<std::string>& stop_interfaces)
{
    return hardware_interface::return_type::OK;
}

hardware_interface::return_type 
myHardwareInterface::read(const rclcpp::Time& time, const rclcpp::Duration& period)
{
    return hardware_interface::return_type::OK;
}

hardware_interface::return_type 
myHardwareInterface::write(const rclcpp::Time& time, const rclcpp::Duration& period)
{
    return hardware_interface::return_type::OK;
}

}  // namepsace

#include "pluginlib/class_list_macros.hpp"

PLUGINLIB_EXPORT_CLASS(my_hardware_interface::myHardwareInterface, hardware_interface::SystemInterface)
