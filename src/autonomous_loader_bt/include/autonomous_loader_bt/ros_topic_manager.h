#ifndef ROS_TOPIC_MANAGER_H
#define ROS_TOPIC_MANAGER_H

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <std_msgs/UInt8.h>
#include <geometry_msgs/Pose.h>
#include <geometry_msgs/PoseStamped.h>
#include <functional>
#include <actionlib/client/simple_action_client.h>
#include <actionlib/client/terminal_state.h>
#include <move_base_msgs/MoveBaseAction.h>
#include <cmath>
#include "autonomous_loader_msgs/spadingPose.h"

namespace autonomous_loader_bt
{

class ROSTopicManager
{
public:
    using MoveBaseClient = actionlib::SimpleActionClient<move_base_msgs::MoveBaseAction>;

    static ROSTopicManager& getInstance()
    {
        static ROSTopicManager instance;
        return instance;
    }
    
    void initialize(ros::NodeHandle& nh)
    {
        nh_ = nh;
        
        // 发布者（保留以兼容，但行为树将使用action接口）
        status_pub_ = nh.advertise<std_msgs::String>("state_machine/status", 10);
        raise_arm_pub_ = nh.advertise<std_msgs::Bool>("work_device/raise_arm", 10);
        lower_bucket_pub_ = nh.advertise<std_msgs::Bool>("work_device/lower_bucket", 10);
        start_scoop_pub_ = nh.advertise<std_msgs::Bool>("scoop/start_scoop", 10);
        navigation_goal_pub_ = nh.advertise<geometry_msgs::PoseStamped>("navigation/goal", 10);
        navigation_pause_pub_ = nh.advertise<std_msgs::Bool>("navigation/pause", 10);
        
        // Service客户端
        spading_pose_client_ = nh.serviceClient<autonomous_loader_msgs::spadingPose>("/spadingPose");
        
        // Action client to /move_base
        move_base_client_.reset(new MoveBaseClient("/move_base", true));
        ROS_INFO("Waiting for /move_base action server...");
        move_base_client_->waitForServer();
        ROS_INFO("/move_base action server connected");
        
        ROS_INFO("ROS topic manager initialized");
    }
    
    // ===== Callbacks registration for navigation feedback/result wiring =====
    void setDistanceUpdateCallback(const std::function<void(double)>& cb) { on_distance_update_ = cb; }
    void setPlanningActiveCallback(const std::function<void(bool)>& cb) { on_planning_active_ = cb; }
    void setArrivalCallback(const std::function<void(bool)>& cb) { on_arrival_ = cb; }
    
    // ===== Action-based navigation APIs =====
    void sendMoveBaseGoal(const geometry_msgs::PoseStamped& goal)
    {
        last_goal_ = goal;
        move_base_msgs::MoveBaseGoal mb_goal;
        mb_goal.target_pose = goal;
        
        // Reset planning/arrival states via callbacks if provided
        if (on_planning_active_) on_planning_active_(false);
        if (on_arrival_) on_arrival_(false);
        
        move_base_client_->sendGoal(
            mb_goal,
            boost::bind(&ROSTopicManager::onMoveBaseResult, this, _1, _2),
            boost::bind(&ROSTopicManager::onMoveBaseActive, this),
            boost::bind(&ROSTopicManager::onMoveBaseFeedback, this, _1)
        );
        ROS_INFO("[ACTION] Sent move_base goal: (%.2f, %.2f)", goal.pose.position.x, goal.pose.position.y);
    }

    void cancelMoveBaseGoal()
    {
        if (move_base_client_) {
            move_base_client_->cancelAllGoals();
            ROS_INFO("[ACTION] Cancelled move_base goals");
        }
    }

    // 兼容：发布方法（仍保留）
    void publishRaiseArmCommand()
    {
        std_msgs::Bool msg; msg.data = true;
        raise_arm_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published raise arm command to topic: %s", raise_arm_pub_.getTopic().c_str());
    }
    
    void publishLowerBucketCommand()
    {
        std_msgs::Bool msg; msg.data = true;
        lower_bucket_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published lower bucket command to topic: %s", lower_bucket_pub_.getTopic().c_str());
    }
    
    void publishStartScoopCommand()
    {
        std_msgs::Bool msg; msg.data = true;
        start_scoop_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published start scoop command to topic: %s", start_scoop_pub_.getTopic().c_str());
    }
    
    void publishNavigationGoal(const geometry_msgs::PoseStamped& goal)
    {
        navigation_goal_pub_.publish(goal);
        ROS_INFO("[COMMAND] Published navigation goal to topic: %s, position: (%.2f, %.2f)", 
                 navigation_goal_pub_.getTopic().c_str(), goal.pose.position.x, goal.pose.position.y);
    }
    
    void publishPauseNavigation()
    {
        std_msgs::Bool msg; msg.data = true;
        navigation_pause_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published pause navigation command to topic: %s", navigation_pause_pub_.getTopic().c_str());
    }
    
    void publishStatus(const std::string& status)
    {
        std_msgs::String msg; msg.data = status;
        status_pub_.publish(msg);
    }

    // ===== Parameter helpers (private namespace) =====
    template<typename T>
    void setParam(const std::string& key, const T& value)
    {
        nh_.setParam(key, value);
    }
    template<typename T>
    bool getParam(const std::string& key, T& out)
    {
        return nh_.getParam(key, out);
    }
    
    // 请求铲料点位置
    bool requestScoopPoint(uint8_t pileID, geometry_msgs::PoseStamped& result)
    {
        autonomous_loader_msgs::spadingPose srv;
        srv.request.pileID = pileID;
        
        if (spading_pose_client_.call(srv))
        {
            result.header.frame_id = "map";
            result.header.stamp = ros::Time::now();
            result.pose = srv.response.pose_output;
            ROS_INFO("[SERVICE] Successfully obtained scoop point: pileID=%d, position(%.2f, %.2f, %.2f)", 
                     pileID, result.pose.position.x, result.pose.position.y, result.pose.position.z);
            return true;
        }
        else
        {
            ROS_ERROR("[SERVICE] Failed to get scoop point: pileID=%d", pileID);
            return false;
        }
    }

private:
    ROSTopicManager() = default;

    // move_base callbacks
    void onMoveBaseActive()
    {
        ROS_INFO("[ACTION] move_base goal is now ACTIVE");
        if (on_planning_active_) on_planning_active_(true);
    }

    void onMoveBaseFeedback(const move_base_msgs::MoveBaseFeedbackConstPtr& fb)
    {
        // Compute distance to goal in 2D
        const double dx = last_goal_.pose.position.x - fb->base_position.pose.position.x;
        const double dy = last_goal_.pose.position.y - fb->base_position.pose.position.y;
        const double dist = std::sqrt(dx*dx + dy*dy);
        if (on_distance_update_) on_distance_update_(dist);
    }

    void onMoveBaseResult(const actionlib::SimpleClientGoalState& state,
                          const move_base_msgs::MoveBaseResultConstPtr&)
    {
        const bool success = (state == actionlib::SimpleClientGoalState::SUCCEEDED);
        ROS_INFO("[ACTION] move_base result: %s", state.toString().c_str());
        if (on_arrival_) on_arrival_(success);
    }

    ros::NodeHandle nh_;
    
    // 发布者
    ros::Publisher status_pub_;
    ros::Publisher raise_arm_pub_;
    ros::Publisher lower_bucket_pub_;
    ros::Publisher start_scoop_pub_;
    ros::Publisher navigation_goal_pub_;
    ros::Publisher navigation_pause_pub_;
    
    // Service客户端
    ros::ServiceClient spading_pose_client_;

    // Action client and state
    std::unique_ptr<MoveBaseClient> move_base_client_;
    geometry_msgs::PoseStamped last_goal_;

    // External wiring callbacks
    std::function<void(double)> on_distance_update_;
    std::function<void(bool)> on_planning_active_;
    std::function<void(bool)> on_arrival_;
};

} // namespace autonomous_loader_bt

#endif // ROS_TOPIC_MANAGER_H
