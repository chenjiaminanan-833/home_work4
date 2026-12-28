#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_interfaces/action/count_up.hpp"
#include <functional>
#include <thread>

using CountUp = my_interfaces::action::CountUp;
using GoalHandleCountUp = rclcpp_action::ServerGoalHandle<CountUp>;

class CountUpServer : public rclcpp::Node
{
private:
    rclcpp_action::Server<CountUp>::SharedPtr action_server_;

public:
    CountUpServer() : Node("count_up_server")
    {
        action_server_ = rclcpp_action::create_server<CountUp>(
        this,
        "count_up",
        std::bind(&CountUpServer::handle_goal, this,
              std::placeholders::_1, std::placeholders::_2),
        std::bind(&CountUpServer::handle_cancel, this,
              std::placeholders::_1),
        std::bind(&CountUpServer::handle_accepted, this,
              std::placeholders::_1)
        );
    }

    rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const CountUp::Goal> goal)
    {
        (void)uuid;
        if (goal->target <= 0)
        {
            return rclcpp_action::GoalResponse::REJECT;
        }
        return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
    }
    
    rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleCountUp> goal_handle)
    {
        (void)goal_handle;
        return rclcpp_action::CancelResponse::ACCEPT;
    }

    void handle_accepted(
    const std::shared_ptr<GoalHandleCountUp> goal_handle)
    {
        std::thread{
            std::bind(&CountUpServer::execute,
                  this,
                  std::placeholders::_1),
            goal_handle
        }.detach();
    }

    void execute(
    const std::shared_ptr<GoalHandleCountUp> goal_handle)
    {
        const auto goal = goal_handle->get_goal();
        auto feedback = std::make_shared<CountUp::Feedback>();
        auto result = std::make_shared<CountUp::Result>();
        int count = 0;
        rclcpp::Rate rate(1);
        while (rclcpp::ok() && count < goal->target)
        {
            if (goal_handle->is_canceling())
            {
                result->final_count = count;
                goal_handle->canceled(result);
                return;
            }
            count++;
            feedback->current_count = count;
            goal_handle->publish_feedback(feedback);
            rate.sleep();
        }
        if (rclcpp::ok() && !goal_handle->is_canceling())
        {
            result->final_count = count;
            goal_handle->succeed(result);
        }
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CountUpServer>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}