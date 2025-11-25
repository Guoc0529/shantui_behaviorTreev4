#ifndef ROS_TOPIC_MANAGER_H
#define ROS_TOPIC_MANAGER_H

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <geometry_msgs/PoseStamped.h>
#include <functional>
#include <actionlib/client/simple_action_client.h>
#include <autonomous_loader_msgs/NavigateAction.h>
#include <cmath>
#include "autonomous_loader_msgs/spadingPose.h"

namespace autonomous_loader_bt
{

class ROSTopicManager
{
public:
    using NavigateClient = actionlib::SimpleActionClient<autonomous_loader_msgs::NavigateAction>;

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
        
        // Action client for custom navigation
        std::string action_name;
        nh_.param<std::string>("navigate_action_name", action_name, std::string("/navigate"));
        nav_client_.reset(new NavigateClient(action_name, true));
        ROS_INFO("Waiting for %s action server...", action_name.c_str());
        nav_client_->waitForServer();
        ROS_INFO("%s action server connected.", action_name.c_str());
        
        ROS_INFO("ROS Topic Manager initialized.");
    }

    // Callbacks for wiring feedback to GlobalState
    void setDistanceUpdateCallback(const std::function<void(double)>& cb) { on_distance_update_ = cb; }
    void setArrivalCallback(const std::function<void(bool)>& cb) { on_arrival_ = cb; }
    // Pose updates not required in distance-reduction mode; keeping API for compatibility
    void setPoseUpdateCallback(const std::function<void(const geometry_msgs::PoseStamped&)>& cb) { on_pose_update_ = cb; }
    
    // Navigation APIs (using custom Navigate.action)
    void sendMoveBaseGoal(const geometry_msgs::PoseStamped& goal, const std::string& status = "其他")
    {
        last_goal_ = goal;

        autonomous_loader_msgs::NavigateGoal nav_goal;
        nav_goal.end_pose = goal;
        nav_goal.status = status;
        
        if (on_arrival_) on_arrival_(false);
        
        nav_client_->sendGoal(
            nav_goal,
            // doneCb
            [this](const actionlib::SimpleClientGoalState& state,
                   const autonomous_loader_msgs::NavigateResultConstPtr& res)
            {
                bool ok = (res && res->reached_goal && state == actionlib::SimpleClientGoalState::SUCCEEDED);
                if (on_arrival_) on_arrival_(ok);
            },
            // activeCb
            NavigateClient::SimpleActiveCallback(),
            // feedbackCb
            [this](const autonomous_loader_msgs::NavigateFeedbackConstPtr& fb)
            {
                if (fb && on_distance_update_) on_distance_update_(fb->distance_to_goal);
            }
        );
    }

    void cancelMoveBaseGoal()
    {
        if (nav_client_ && nav_client_->isServerConnected()) {
            nav_client_->cancelAllGoals();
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

    ros::NodeHandle nh_;
    ros::ServiceClient spading_pose_client_;
    std::unique_ptr<NavigateClient> nav_client_;
    geometry_msgs::PoseStamped last_goal_;

    std::function<void(double)> on_distance_update_;
    std::function<void(bool)> on_arrival_;
    std::function<void(const geometry_msgs::PoseStamped&)> on_pose_update_;
};

} // namespace autonomous_loader_bt

#endif // ROS_TOPIC_MANAGER_H
