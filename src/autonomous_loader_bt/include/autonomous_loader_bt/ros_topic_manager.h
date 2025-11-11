#ifndef ROS_TOPIC_MANAGER_H
#define ROS_TOPIC_MANAGER_H

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <std_msgs/UInt8.h>
#include <geometry_msgs/Pose.h>
#include <geometry_msgs/PoseStamped.h>
#include "autonomous_loader_msgs/spadingPose.h"

namespace autonomous_loader_bt
{

class ROSTopicManager
{
public:
    static ROSTopicManager& getInstance()
    {
        static ROSTopicManager instance;
        return instance;
    }
    
    void initialize(ros::NodeHandle& nh)
    {
        nh_ = nh;
        
        // 发布者
        status_pub_ = nh.advertise<std_msgs::String>("state_machine/status", 10);
        raise_arm_pub_ = nh.advertise<std_msgs::Bool>("work_device/raise_arm", 10);
        lower_bucket_pub_ = nh.advertise<std_msgs::Bool>("work_device/lower_bucket", 10);
        start_scoop_pub_ = nh.advertise<std_msgs::Bool>("scoop/start_scoop", 10);
        navigation_goal_pub_ = nh.advertise<geometry_msgs::PoseStamped>("navigation/goal", 10);
        navigation_pause_pub_ = nh.advertise<std_msgs::Bool>("navigation/pause", 10);
        
        // Service客户端
        spading_pose_client_ = nh.serviceClient<autonomous_loader_msgs::spadingPose>("/spadingPose");
        
        ROS_INFO("ROS topic manager initialized");
    }
    
    // 发布方法
    void publishRaiseArmCommand()
    {
        std_msgs::Bool msg;
        msg.data = true;
        raise_arm_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published raise arm command to topic: %s", raise_arm_pub_.getTopic().c_str());
    }
    
    void publishLowerBucketCommand()
    {
        std_msgs::Bool msg;
        msg.data = true;
        lower_bucket_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published lower bucket command to topic: %s", lower_bucket_pub_.getTopic().c_str());
    }
    
    void publishStartScoopCommand()
    {
        std_msgs::Bool msg;
        msg.data = true;
        start_scoop_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published start scoop command to topic: %s", start_scoop_pub_.getTopic().c_str());
    }
    
    void publishNavigationGoal(const geometry_msgs::PoseStamped& goal)
    {
        navigation_goal_pub_.publish(goal);
        ROS_INFO("[COMMAND] Published navigation goal to topic: %s, position: (%.2f, %.2f)", 
                 navigation_goal_pub_.getTopic().c_str(),
                 goal.pose.position.x, goal.pose.position.y);
    }
    
    void publishPauseNavigation()
    {
        std_msgs::Bool msg;
        msg.data = true;
        navigation_pause_pub_.publish(msg);
        ROS_INFO("[COMMAND] Published pause navigation command to topic: %s", navigation_pause_pub_.getTopic().c_str());
    }
    
    void publishStatus(const std::string& status)
    {
        std_msgs::String msg;
        msg.data = status;
        status_pub_.publish(msg);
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
};

} // namespace autonomous_loader_bt

#endif // ROS_TOPIC_MANAGER_H


