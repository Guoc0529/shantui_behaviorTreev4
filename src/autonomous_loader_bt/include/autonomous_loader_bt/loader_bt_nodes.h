#ifndef AUTONOMOUS_LOADER_BT_NODES_H
#define AUTONOMOUS_LOADER_BT_NODES_H

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/action_node.h>
#include <behaviortree_cpp/condition_node.h>
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <std_msgs/String.h>
#include <yaml-cpp/yaml.h>
#include <chrono>
#include <queue>
#include <mutex>
#include <map>

namespace autonomous_loader_bt
{

// 任务结构体
struct Task
{
    int task_id;
    int bin_id;
    int hopper_id;
    std::string task_type;
    
    Task() : task_id(0), bin_id(0), hopper_id(0) {}
    Task(int id, int bin, int hopper, const std::string& type)
        : task_id(id), bin_id(bin), hopper_id(hopper), task_type(type) {}
};

// 配置管理器
class ConfigManager
{
public:
    static ConfigManager& getInstance()
    {
        static ConfigManager instance;
        return instance;
    }
    
    bool loadConfig(const std::string& config_file);
    
    geometry_msgs::PoseStamped getBinCenter(int bin_id);
    geometry_msgs::PoseStamped getHopperPose(int hopper_id);
    geometry_msgs::PoseStamped getParkingPose(const std::string& parking_name = "main_parking");
    double getDistanceThreshold(const std::string& threshold_name);
    double getTimeout(const std::string& timeout_name);
    
private:
    ConfigManager() = default;
    bool parsePoseEntry(const YAML::Node& entry,
                        geometry_msgs::PoseStamped& pose,
                        const std::string& context);

    YAML::Node config_;
    bool config_loaded_ = false;
};

// 全局状态管理
class GlobalState
{
public:
    static GlobalState& getInstance()
    {
        static GlobalState instance;
        return instance;
    }
    
    void addTask(const Task& task);
    bool hasNewTask() const;
    Task getNextTask();
    void clearTasks();
    void setCurrentTask(const Task& task);
    Task getCurrentTask() const;

    // Task start counter
    void incrementTasksStarted();
    int getTasksStarted() const;
    
    void setPauseTask(bool pause);
    void setEndTask(bool end);
    bool isPauseTask() const;
    bool isEndTask() const;
    
    void setNavigationArrived(bool arrived);
    void setDistanceToGoal(double distance);
    void setCurrentPose(const geometry_msgs::PoseStamped& pose);

    bool isNavigationArrived() const;
    double getDistanceToGoal() const;
    geometry_msgs::PoseStamped getCurrentPose() const;
    
    // Distance reduction (segment-based) APIs
    void resetDistanceReduction();
    void updateDistanceReduction(double current_distance_to_goal);
    double getMaxDistanceReduction() const;
    
    void setScoopPoint(const geometry_msgs::PoseStamped& point);
    geometry_msgs::PoseStamped getScoopPoint() const;
    bool isScoopPointZero() const;
    
    void updateTaskProgress(const std::string& phase, float progress, const std::string& message);
    
    void resetNavigationArrived();
    void resetDistanceToGoal();
    
private:
    GlobalState() = default;
    mutable std::mutex mutex_;
    
    std::queue<Task> task_queue_;
    Task current_task_;
    int tasks_started_ = 0;
    bool pause_task_ = false;
    bool end_task_ = false;
    
    bool navigation_arrived_ = false;
    double distance_to_goal_ = 1000.0;
    geometry_msgs::PoseStamped current_pose_;

    // Distance reduction tracking for current navigation segment
    double segment_start_distance_ = -1.0; // D0, <0 means uninitialized
    double segment_max_reduction_ = 0.0;   // max(D0 - D)
    
    geometry_msgs::PoseStamped scoop_point_;
    
    std::string current_phase_;
    float current_progress_ = 0.0;
    std::string status_message_;
};

// ========== 条件节点 ==========
class CheckEndTask : public BT::ConditionNode
{
public:
    CheckEndTask(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class CheckPauseTask : public BT::ConditionNode
{
public:
    CheckPauseTask(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class CheckNewTask : public BT::ConditionNode
{
public:
    CheckNewTask(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class CheckNavigationArrived : public BT::ConditionNode
{
public:
    CheckNavigationArrived(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return { BT::InputPort<std::string>("message", "", "Context message for logging") }; }
    BT::NodeStatus tick() override;
};

class CheckDistanceThreshold : public BT::ConditionNode
{
public:
    CheckDistanceThreshold(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {BT::InputPort<std::string>("threshold_name")}; }
    BT::NodeStatus tick() override;
};

class CheckScoopPointZero : public BT::ConditionNode
{
public:
    CheckScoopPointZero(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class CheckForNextCycle : public BT::ConditionNode
{
public:
    CheckForNextCycle(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class CheckDistanceFromLastHopper : public BT::ConditionNode
{
public:
    CheckDistanceFromLastHopper(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {BT::InputPort<double>("distance_gt")}; }
    BT::NodeStatus tick() override;
};

class IsFirstTask : public BT::ConditionNode
{
public:
    IsFirstTask(const std::string& name, const BT::NodeConfiguration& config) : BT::ConditionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};


// ========== 动作节点 ==========
class SetArmBucketState : public BT::SyncActionNode
{
public:
    SetArmBucketState(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return { BT::InputPort<int>("code") }; }
    BT::NodeStatus tick() override;
};

class WaitForArmBucketCompletion : public BT::StatefulActionNode
{
public:
    WaitForArmBucketCompletion(const std::string& name, const BT::NodeConfiguration& config) : BT::StatefulActionNode(name, config) {}
    static BT::PortsList providedPorts() { 
        return { 
            BT::InputPort<double>("timeout_s", 0.0, "Timeout in seconds"),
            BT::InputPort<std::string>("message", "", "Context message for logging")
        }; 
    }
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
private:
    ros::Time start_time_;
    double timeout_s_ = 0.0;
};

class SetPointAccumulationStart : public BT::SyncActionNode
{
public:
    SetPointAccumulationStart(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class WaitForPointAccumulationDone : public BT::StatefulActionNode
{
public:
    WaitForPointAccumulationDone(const std::string& name, const BT::NodeConfiguration& config) : BT::StatefulActionNode(name, config) {}
    static BT::PortsList providedPorts() { 
        return { 
            BT::InputPort<double>("timeout_s", 0.0, "Timeout in seconds"),
            BT::InputPort<std::string>("message", "", "Context message for logging")
        }; 
    }
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
private:
    ros::Time start_time_;
    double timeout_s_ = 0.0;
};

class RequestScoopPoint : public BT::SyncActionNode
{
public:
    RequestScoopPoint(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class SendNavigationGoalBinCenter : public BT::SyncActionNode
{
public:
    SendNavigationGoalBinCenter(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class SendNavigationGoalScoopPoint : public BT::SyncActionNode
{
public:
    SendNavigationGoalScoopPoint(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class SendNavigationGoalHopper : public BT::SyncActionNode
{
public:
    SendNavigationGoalHopper(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class SendNavigationGoalParking : public BT::SyncActionNode
{
public:
    SendNavigationGoalParking(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class PauseNavigation : public BT::SyncActionNode
{
public:
    PauseNavigation(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class UpdateTaskProgress : public BT::SyncActionNode
{
public:
    UpdateTaskProgress(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {BT::InputPort<std::string>("phase"), BT::InputPort<float>("progress"), BT::InputPort<std::string>("message")}; }
    BT::NodeStatus tick() override;
};

class WaitForNavigationArrival : public BT::StatefulActionNode
{
public:
    WaitForNavigationArrival(const std::string& name, const BT::NodeConfiguration& config) : BT::StatefulActionNode(name, config) {}
    static BT::PortsList providedPorts() { 
        return { BT::InputPort<std::string>("message", "", "Context message for logging") }; 
    }
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
};

class GetAndSetCurrentTask : public BT::SyncActionNode
{
public:
    GetAndSetCurrentTask(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class ResetNavigationArrived : public BT::SyncActionNode
{
public:
    ResetNavigationArrived(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};

class ResetDistanceToGoal : public BT::SyncActionNode
{
public:
    ResetDistanceToGoal(const std::string& name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}
    static BT::PortsList providedPorts() { return {}; }
    BT::NodeStatus tick() override;
};


// ========== 注册函数 ==========
void RegisterNodes(BT::BehaviorTreeFactory& factory, ros::NodeHandle& nh);

} // namespace autonomous_loader_bt

#endif // AUTONOMOUS_LOADER_BT_NODES_H
