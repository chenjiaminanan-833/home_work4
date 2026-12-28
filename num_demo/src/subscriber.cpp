#include "rclcpp/rclcpp.hpp"
#include "my_interfaces/msg/num.hpp"

class NumSubscriber : public rclcpp::Node
{
public:
    NumSubscriber() : Node("num_subscriber")
    {
        subscriber_ = this->create_subscription<my_interfaces::msg::Num>(
            "numbers", 10,
            [this](my_interfaces::msg::Num::SharedPtr msg)
            {
                this->callback(msg);
            });
    }

private:
    void callback(my_interfaces::msg::Num::SharedPtr msg)
    {
        int sum = msg->num1 + msg->num2;

        RCLCPP_INFO(this->get_logger(), "Sum: %d", sum);
    }

    rclcpp::Subscription<my_interfaces::msg::Num>::SharedPtr subscriber_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<NumSubscriber>());
    rclcpp::shutdown();

    return 0;
}