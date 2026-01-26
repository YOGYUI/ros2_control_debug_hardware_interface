#ifndef ROS2_CONTROL_DEBUG_TEST__MY_HARDWARE_INTERFACE_HPP_
#define ROS2_CONTROL_DEBUG_TEST__MY_HARDWARE_INTERFACE_HPP_

#include <hardware_interface/hardware_info.hpp>
#include <hardware_interface/system_interface.hpp>
#include <hardware_interface/types/hardware_interface_return_values.hpp>
#include <rclcpp/macros.hpp>
#include <rclcpp_lifecycle/node_interfaces/lifecycle_node_interface.hpp>
#include <rclcpp_lifecycle/state.hpp>

namespace my_hardware_interface
{
class myHardwareInterface : public hardware_interface::SystemInterface
{
public:
    RCLCPP_SHARED_PTR_DEFINITIONS(myHardwareInterface);
    myHardwareInterface();
    virtual ~myHardwareInterface();

    hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo& system_info) final;
    hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State& previous_state) final;
    hardware_interface::CallbackReturn on_cleanup(const rclcpp_lifecycle::State& previous_state) final;
    hardware_interface::CallbackReturn on_shutdown(const rclcpp_lifecycle::State& previous_state) final;
    hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State& previous_state) final;
    hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State& previous_state) final;
    hardware_interface::CallbackReturn on_error(const rclcpp_lifecycle::State& previous_state) final;

    std::vector<hardware_interface::StateInterface> export_state_interfaces() final;
    std::vector<hardware_interface::CommandInterface> export_command_interfaces() final;
    hardware_interface::return_type prepare_command_mode_switch(const std::vector<std::string>& start_interfaces, const std::vector<std::string>& stop_interfaces) final;
    hardware_interface::return_type perform_command_mode_switch(const std::vector<std::string>& start_interfaces, const std::vector<std::string>& stop_interfaces) final;
    hardware_interface::return_type read(const rclcpp::Time& time, const rclcpp::Duration& period) final;
    hardware_interface::return_type write(const rclcpp::Time& time, const rclcpp::Duration& period) final;

private:
    std::array<double, 1> command_joint_positions_ = {0};
    std::array<double, 1> state_joint_positions_ = {0};
    std::array<double, 1> state_joint_velocities_ = {0};

};
}  // namespace

#endif  // ROS2_CONTROL_DEBUG_TEST__MY_HARDWARE_INTERFACE_HPP_