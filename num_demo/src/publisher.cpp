#include "rclcpp/rclcpp.hpp"
#include "my_interfaces/msg/num.hpp"
#include <chrono>

using namespace std::chrono_literals;

class NumPublisher : public rclcpp::Node
{
public:
    NumPublisher() : Node("num_publisher")//Node
    {
        publisher_ = this->create_publisher<
            my_interfaces::msg::Num>("numbers", 10);//topic

        timer_ = this->create_wall_timer(
            1s, [this]() { publish_num(); });
    }

private:
    void publish_num()
    {
        my_interfaces::msg::Num msg;//message

        msg.num1 = 10;//int32
        msg.num2 = 20;

        publisher_->publish(msg); 

        RCLCPP_INFO(this->get_logger(),
                    "Published: %d, %d",
                    msg.num1, msg.num2);
    }

    rclcpp::Publisher<
        my_interfaces::msg::Num>::SharedPtr publisher_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<NumPublisher>());
    rclcpp::shutdown();
    return 0;
}