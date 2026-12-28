#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_interfaces/action/count_up.hpp"

#include <memory>
#include <functional>
#include <string>

using CountUp = my_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ClientGoalHandle<CountUp>;

class CountUpClient : public rclcpp::Node
{
private:
    rclcpp_action::Client<CountUp>::SharedPtr action_client_;

public:
    CountUpClient() : Node("count_up_client")
    {
        action_client_ = rclcpp_action::create_client<CountUp>(
            this, "count_up");
    }

    void send_goal(int target)
    {
        if (!action_client_->wait_for_action_server(
                std::chrono::seconds(10)))
        {
            RCLCPP_ERROR(get_logger(), "Action server not available");
            rclcpp::shutdown();
            return;
        }

        auto goal = CountUp::Goal();
        goal.target = target;

        RCLCPP_INFO(get_logger(), "Sending target: %d", target);

        auto options =
            rclcpp_action::Client<CountUp>::SendGoalOptions();

        options.goal_response_callback = std::bind(
            &CountUpClient::goal_response_callback,
            this,
            std::placeholders::_1);

        options.feedback_callback = std::bind(
            &CountUpClient::feedback_callback,
            this,
            std::placeholders::_1,
            std::placeholders::_2);

        options.result_callback = std::bind(
            &CountUpClient::result_callback,
            this,
            std::placeholders::_1);

        action_client_->async_send_goal(goal, options);
    }

    void goal_response_callback(
        const GoalHandleCountUp::SharedPtr & goal_handle)
    {
        if (!goal_handle)
        {
            RCLCPP_ERROR(get_logger(), "Goal rejected");
            rclcpp::shutdown();
            return;
        }

        RCLCPP_INFO(get_logger(), "Goal accepted");
    }

    void feedback_callback(
        GoalHandleCountUp::SharedPtr goal_handle,
        const std::shared_ptr<const CountUp::Feedback> feedback)
    {
        RCLCPP_INFO(
            get_logger(),
            "Current count: %d",
            feedback->current_count);

        if (feedback->current_count == 3)
        {
            RCLCPP_INFO(get_logger(), "Requesting cancellation");

            action_client_->async_cancel_goal(goal_handle);
        }
    }

    void result_callback(
        const GoalHandleCountUp::WrappedResult & result)
    {
        switch (result.code)
        {
            case rclcpp_action::ResultCode::SUCCEEDED:
                RCLCPP_INFO(get_logger(), "Task succeeded");
                break;

            case rclcpp_action::ResultCode::CANCELED:
                RCLCPP_INFO(get_logger(), "Task canceled");
                break;

            case rclcpp_action::ResultCode::ABORTED:
                RCLCPP_ERROR(get_logger(), "Task aborted");
                break;

            default:
                RCLCPP_ERROR(get_logger(), "Unknown result");
                break;
        }

        if (result.result)
        {
            RCLCPP_INFO(
                get_logger(),
                "Final count: %d",
                result.result->final_count);
        }

        rclcpp::shutdown();
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<CountUpClient>();

    node->send_goal(10);

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}