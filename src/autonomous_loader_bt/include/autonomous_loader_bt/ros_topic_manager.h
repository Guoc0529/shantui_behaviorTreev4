#ifndef ROS_TOPIC_MANAGER_H
#define ROS_TOPIC_MANAGER_H

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <geometry_msgs/PoseStamped.h>
#include <functional>
#include <actionlib/client/simple_action_client.h>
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
        
        // Service client for scoop point
        spading_pose_client_ = nh.serviceClient<autonomous_loader_msgs::spadingPose>("/spadingPose");
        
        // Action client for navigation
        move_base_client_.reset(new MoveBaseClient("/move_base", true));
        ROS_INFO("Waiting for /move_base action server...");
        move_base_client_->waitForServer();
        ROS_INFO("/move_base action server connected.");
        
        ROS_INFO("ROS Topic Manager initialized.");
    }

    // Callbacks for wiring feedback to GlobalState
    void setDistanceUpdateCallback(const std::function<void(double)>& cb) { on_distance_update_ = cb; }
    void setArrivalCallback(const std::function<void(bool)>& cb) { on_arrival_ = cb; }
    void setPoseUpdateCallback(const std::function<void(const geometry_msgs::PoseStamped&)>& cb) { on_pose_update_ = cb; }
    
    // Navigation APIs
    void sendMoveBaseGoal(const geometry_msgs::PoseStamped& goal)
    {
        last_goal_ = goal;
        move_base_msgs::MoveBaseGoal mb_goal;
        mb_goal.target_pose = goal;
        
        if (on_arrival_) on_arrival_(false);
        
        move_base_client_->sendGoal(
            mb_goal,
            boost::bind(&ROSTopicManager::onMoveBaseResult, this, _1, _2),
            MoveBaseClient::SimpleActiveCallback(), // Use an empty, valid callback
            boost::bind(&ROSTopicManager::onMoveBaseFeedback, this, _1)
        );
    }

    void cancelMoveBaseGoal()
    {
        if (move_base_client_ && move_base_client_->isServerConnected()) {
            move_base_client_->cancelAllGoals();
        }
    }
    
    // Service call for scoop point
    bool requestScoopPoint(uint8_t pileID, geometry_msgs::PoseStamped& result)
    {
        autonomous_loader_msgs::spadingPose srv;
        srv.request.pileID = pileID;
        
        if (spading_pose_client_.call(srv))
        {
            result.header.frame_id = "map";
            result.header.stamp = ros::Time::now();
            result.pose = srv.response.pose_output;
            return true;
        }
        return false;
    }

private:
    ROSTopicManager() = default;

    void onMoveBaseFeedback(const move_base_msgs::MoveBaseFeedbackConstPtr& fb)
    {
        // Update current pose
        if (on_pose_update_) {
            on_pose_update_(fb->base_position);
        }

        // Update distance to goal
        const double dx = last_goal_.pose.position.x - fb->base_position.pose.position.x;
        const double dy = last_goal_.pose.position.y - fb->base_position.pose.position.y;
        if (on_distance_update_) {
            on_distance_update_(std::sqrt(dx*dx + dy*dy));
        }
    }

    void onMoveBaseResult(const actionlib::SimpleClientGoalState& state, const move_base_msgs::MoveBaseResultConstPtr&)
    {
        if (on_arrival_) on_arrival_(state == actionlib::SimpleClientGoalState::SUCCEEDED);
    }

    ros::NodeHandle nh_;
    ros::ServiceClient spading_pose_client_;
    std::unique_ptr<MoveBaseClient> move_base_client_;
    geometry_msgs::PoseStamped last_goal_;

    std::function<void(double)> on_distance_update_;
    std::function<void(bool)> on_arrival_;
    std::function<void(const geometry_msgs::PoseStamped&)> on_pose_update_;
};

} // namespace autonomous_loader_bt

#endif // ROS_TOPIC_MANAGER_H
