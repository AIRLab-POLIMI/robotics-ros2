#include <chrono>
#include <functional>
#include <memory>
#include <cmath>

#include "rclcpp/rclcpp.hpp"
#include "bunker_msgs/msg/bunker_status.hpp"
#include "nav_msgs/msg/odometry.hpp"

using std::placeholders::_1;

class Odometer : public rclcpp::Node
{
public:
  Odometer() : Node("odometer"),
                  x_(0.0),
                  y_(0.0),
                  z_(0.0),
                  theta_(0.0),
                  initialized_(false)
  {
    subscription_ = this->create_subscription<bunker_msgs::msg::BunkerStatus>(
      "/bunker_status", 10, std::bind(&Odometer::odometry_callback, this, _1));

    publisher_ = this->create_publisher<nav_msgs::msg::Odometry>("/project_odom", 10);

    RCLCPP_INFO(this->get_logger(), "Odometer Node started.");
  }

private:
  // ── State
  float x_;
  float y_;
  float z_;
  float theta_;
  bool initialized_;
  rclcpp::Time last_time_;

  // ── ROS interfaces
  rclcpp::Subscription<bunker_msgs::msg::BunkerStatus>::SharedPtr subscription_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr publisher_;

  void odometry_callback(const bunker_msgs::msg::BunkerStatus & msg)
  {
    rclcpp::Time current_time = this->now();

    if (!initialized_) {
      last_time_ = current_time;
      initialized_ = true;
      return;
    }

    double dt = (current_time - last_time_).seconds();
    if (dt <= 0.0 || dt > 1.0)
    {
      last_time_ = current_time;
      return;
    }

    float rpm_front_right = msg.actuator_states[0].rpm;  // MOTOR_ID_FRONT_RIGHT = 0
    float rpm_front_left  = msg.actuator_states[1].rpm;  // MOTOR_ID_FRONT_LEFT  = 1
    //float rpm_rear_right  = msg.actuator_states[2].rpm;  // uguale a 0
    //float rpm_rear_left   = msg.actuator_states[3].rpm;  // uguale a 0

    //RCLCPP_INFO(this->get_logger(), "rpm_front_left=%.3f rpm_front_right=%.3f", rpm_front_left, rpm_front_right);

    float wheel_radius = 127.0f/1000.0f;
    float y0 = 317.5f/1000.0f;
    float omega;
    float vx;
    float vr;
    float vl;
    float true_v = msg.linear_velocity;  // m/s
    float true_omega = msg.angular_velocity;  // rad/s

    float omega_front_left  = (rpm_front_left  * 2 * M_PI) / 60.0;  // rad/s
    float omega_front_right = (rpm_front_right * 2 * M_PI) / 60.0;  // rad/s

    //RCLCPP_INFO(this->get_logger(), "omega_front_left=%.3f omega_front_right=%.3f", omega_front_left, omega_front_right);

    vl = (wheel_radius * omega_front_left)/7.5;
    vr = (wheel_radius * omega_front_right)/7.5;

    //RCLCPP_INFO(this->get_logger(), "vl=%.3f vr=%.3f", vl, vr);

    vx = (vr + vl) / 2.0;
    omega = (vr - vl) / (2 * y0);

    //RCLCPP_INFO(this->get_logger(), "vx=%.3f omega=%.3f", vx, omega);

    // Midpoint integration Runge Kutta 2nd order
    double theta_mid = theta_ + (omega * dt) / 2.0;
    x_     += vx * std::cos(theta_mid) * dt;
    y_     += vx * std::sin(theta_mid) * dt;
    theta_ += omega * dt;

    // Quaternion (planar)
    double qz = std::sin(theta_ / 2.0);
    double qw = std::cos(theta_ / 2.0);

    nav_msgs::msg::Odometry odom;
    odom.pose.pose.position.x = x_;
    odom.pose.pose.position.y = y_;
    odom.pose.pose.position.z = 0.0;

    odom.pose.pose.orientation.x = 0.0;
    odom.pose.pose.orientation.y = 0.0;
    odom.pose.pose.orientation.z = qz;
    odom.pose.pose.orientation.w = qw;

    odom.twist.twist.linear.x = vx;
    odom.twist.twist.linear.y = 0;
    odom.twist.twist.angular.z = omega;

    publisher_->publish(odom);

  RCLCPP_INFO(this->get_logger(), "x=%.3f y=%.3f theta=%.3f vx=%.3f omega=%.3f dt=%.3f", x_, y_, theta_, vx, omega, dt);
  RCLCPP_INFO(this->get_logger(), "real_v=%.3f real_omega=%.3f", true_v, true_omega);
  }
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Odometer>());
  rclcpp::shutdown();
  return 0;
}