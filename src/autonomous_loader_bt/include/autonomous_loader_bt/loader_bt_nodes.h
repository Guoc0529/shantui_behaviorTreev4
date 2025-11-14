#ifndef AUTONOMOUS_LOADER_BT_NODES_H
#define AUTONOMOUS_LOADER_BT_NODES_H

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/action_node.h>
#include <behaviortree_cpp/condition_node.h>
#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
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
    geometry_msgs::PoseStamped bin_center;
    geometry_msgs::PoseStamped hopper_pose;
    std::chrono::system_clock::time_point created_time;
    
    Task() : task_id(0), bin_id(0), hopper_id(0) {}
    Task(int id, int bin, int hopper, const std::string& type)
        : task_id(id), bin_id(bin), hopper_id(hopper), task_type(type)
    {
        created_time = std::chrono::system_clock::now();
    }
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
    
    // 获取料仓中心位置
    geometry_msgs::PoseStamped getBinCenter(int bin_id);
    
    // 获取料斗位置
    geometry_msgs::PoseStamped getHopperPose(int hopper_id);
    
    // 获取停车点位置
    geometry_msgs::PoseStamped getParkingPose(const std::string& parking_name = "main_parking");
    
    // 获取工作参数
    double getDistanceThreshold(const std::string& threshold_name);
    double getTimeout(const std::string& timeout_name);
    
private:
    ConfigManager() = default;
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
    
    // 任务管理
    void addTask(const Task& task);
    bool hasNewTask() const;
    Task getNextTask();
    void clearTasks();
    void setCurrentTask(const Task& task);
    Task getCurrentTask() const;
    
    // 调度状态
    void setPauseTask(bool pause);
    void setEndTask(bool end);
    bool isPauseTask() const;
    bool isEndTask() const;
    
    // 工作装置状态
    void setWorkDeviceCompleted(bool completed);
    bool isWorkDeviceCompleted() const;
    
    // 铲料模块状态
    void setScoopCompleted(bool completed);
    bool isScoopCompleted() const;
    
    // 导航状态
    void setNavigationPlanningSuccess(bool success);
    void setNavigationArrived(bool arrived);
    void setDistanceToGoal(double distance);
    void setCurrentPose(const geometry_msgs::PoseStamped& pose);
    
    bool isNavigationPlanningSuccess() const;
    bool isNavigationArrived() const;
    double getDistanceToGoal() const;
    geometry_msgs::PoseStamped getCurrentPose() const;
    
    // 铲料点状态
    void setScoopPoint(const geometry_msgs::PoseStamped& point);
    geometry_msgs::PoseStamped getScoopPoint() const;
    bool isScoopPointZero() const;
    
    // 任务进度
    void updateTaskProgress(const std::string& phase, float progress, const std::string& message);
    
    // 重置状态标志
    void resetWorkDeviceCompleted();
    void resetScoopCompleted();
    void resetNavigationArrived();
    void resetNavigationPlanningSuccess();
    void resetDistanceToGoal();
    
    // 获取和设置循环次数
    int getCycleCount() const;
    void incrementCycleCount();
    void resetCycleCount();
    
    // 标志位（用于持续监控）
    void setArmRaisedAck(bool ack);
    bool isArmRaisedAck() const;
    void resetArmRaisedAck();
    
    void setBucketLoweredAck(bool ack);
    bool isBucketLoweredAck() const;
    void resetBucketLoweredAck();

    void setScoopCommandActive(bool active);
    bool isScoopCommandActive() const;
    void setDumpCommandActive(bool active);
    bool isDumpCommandActive() const;
    
private:
    GlobalState() = default;
    mutable std::mutex mutex_;
    
    std::queue<Task> task_queue_;
    Task current_task_;
    bool pause_task_ = false;
    bool end_task_ = false;
    
    bool work_device_completed_ = false;
    bool scoop_completed_ = false;
    bool scoop_command_active_ = false;
    bool dump_command_active_ = false;
    
    bool navigation_planning_success_ = false;
    bool navigation_arrived_ = false;
    double distance_to_goal_ = 1000.0;  // 初始化为大值，避免距离检查误触发
    geometry_msgs::PoseStamped current_pose_;
    
    geometry_msgs::PoseStamped scoop_point_;
    
    std::string current_phase_;
    float current_progress_ = 0.0;
    std::string status_message_;
    
    int cycle_count_ = 0;
    bool arm_raised_ack_ = false;
    bool bucket_lowered_ack_ = false;
};

// ========== 条件节点 ==========

// 检查是否收到结束任务指令
class CheckEndTask : public BT::ConditionNode
{
public:
    CheckEndTask(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查是否收到暂停任务指令
class CheckPauseTask : public BT::ConditionNode
{
public:
    CheckPauseTask(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查是否有新任务
class CheckNewTask : public BT::ConditionNode
{
public:
    CheckNewTask(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查工作装置是否完成任务
class CheckWorkDeviceCompleted : public BT::ConditionNode
{
public:
    CheckWorkDeviceCompleted(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查铲料是否完成
class CheckScoopCompleted : public BT::ConditionNode
{
public:
    CheckScoopCompleted(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查导航是否规划成功
class CheckNavigationPlanningSuccess : public BT::ConditionNode
{
public:
    CheckNavigationPlanningSuccess(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查导航是否到位
class CheckNavigationArrived : public BT::ConditionNode
{
public:
    CheckNavigationArrived(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查距离是否满足条件
class CheckDistanceThreshold : public BT::ConditionNode
{
public:
    CheckDistanceThreshold(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<std::string>("threshold_name")};
    }
    
    BT::NodeStatus tick() override;
};

// 检查铲料点是否为(0,0)
class CheckScoopPointZero : public BT::ConditionNode
{
public:
    CheckScoopPointZero(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查是否需要下一循环
class CheckForNextCycle : public BT::ConditionNode
{
public:
    CheckForNextCycle(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查距离是否大于阈值（用于防止重复触发）
class CheckDistanceGreaterThan : public BT::ConditionNode
{
public:
    CheckDistanceGreaterThan(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<std::string>("threshold_name")};
    }
    
    BT::NodeStatus tick() override;
};

// 检查抬大臂回令
class CheckArmRaisedAck : public BT::ConditionNode
{
public:
    CheckArmRaisedAck(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 检查放平铲斗回令
class CheckBucketLoweredAck : public BT::ConditionNode
{
public:
    CheckBucketLoweredAck(const std::string& name, const BT::NodeConfiguration& config)
        : BT::ConditionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// ========== 动作节点 ==========

// 设置 ArmBucketState 参数
class SetArmBucketState : public BT::SyncActionNode
{
public:
    SetArmBucketState(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<int>("code", "ArmBucketState code") };
    }

    BT::NodeStatus tick() override;
};

// 等待 ArmBucketState 完成 (==10) 或失败(<0)
class WaitForArmBucketCompletion : public BT::StatefulActionNode
{
public:
    WaitForArmBucketCompletion(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<double>("timeout_s", 0.0, "timeout seconds, 0=use config") };
    }

    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
private:
    ros::Time start_time_;
    double timeout_s_ = 0.0;
};

// 设置 PointAccumulation=1
class SetPointAccumulationStart : public BT::SyncActionNode
{
public:
    SetPointAccumulationStart(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override;
};

// 等待 PointAccumulation==10 或 ==-1
class WaitForPointAccumulationDone : public BT::StatefulActionNode
{
public:
    WaitForPointAccumulationDone(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}

    static BT::PortsList providedPorts()
    {
        return { BT::InputPort<double>("timeout_s", 0.0, "timeout seconds, 0=use config") };
    }

    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
private:
    ros::Time start_time_;
    double timeout_s_ = 0.0;
};

// 发送抬大臂指令
class SendRaiseArmCommand : public BT::SyncActionNode
{
public:
    SendRaiseArmCommand(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送放平铲斗指令
class SendLowerBucketCommand : public BT::SyncActionNode
{
public:
    SendLowerBucketCommand(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送铲料指令
class SendScoopCommand : public BT::SyncActionNode
{
public:
    SendScoopCommand(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 请求铲料点位置
class RequestScoopPoint : public BT::SyncActionNode
{
public:
    RequestScoopPoint(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送导航目标（料仓中心）
class SendNavigationGoalBinCenter : public BT::SyncActionNode
{
public:
    SendNavigationGoalBinCenter(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送导航目标（铲料点）
class SendNavigationGoalScoopPoint : public BT::SyncActionNode
{
public:
    SendNavigationGoalScoopPoint(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送导航目标（料斗）
class SendNavigationGoalHopper : public BT::SyncActionNode
{
public:
    SendNavigationGoalHopper(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 发送导航目标（停车点）
class SendNavigationGoalParking : public BT::SyncActionNode
{
public:
    SendNavigationGoalParking(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 暂停导航
class PauseNavigation : public BT::SyncActionNode
{
public:
    PauseNavigation(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 更新任务进度
class UpdateTaskProgress : public BT::SyncActionNode
{
public:
    UpdateTaskProgress(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {BT::InputPort<std::string>("phase"),
                BT::InputPort<float>("progress"),
                BT::InputPort<std::string>("message")};
    }
    
    BT::NodeStatus tick() override;
};

// 等待工作装置完成
class WaitForWorkDeviceCompletion : public BT::StatefulActionNode
{
public:
    WaitForWorkDeviceCompletion(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
};

// 等待铲料完成
class WaitForScoopCompletion : public BT::StatefulActionNode
{
public:
    WaitForScoopCompletion(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
};

// 等待导航到达
class WaitForNavigationArrival : public BT::StatefulActionNode
{
public:
    WaitForNavigationArrival(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
};

// 等待导航规划成功
class WaitForNavigationPlanningSuccess : public BT::StatefulActionNode
{
public:
    WaitForNavigationPlanningSuccess(const std::string& name, const BT::NodeConfiguration& config)
        : BT::StatefulActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
};

// 获取新任务并设置为当前任务
class GetAndSetCurrentTask : public BT::SyncActionNode
{
public:
    GetAndSetCurrentTask(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置工作装置完成标志
class ResetWorkDeviceCompleted : public BT::SyncActionNode
{
public:
    ResetWorkDeviceCompleted(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置铲料完成标志
class ResetScoopCompleted : public BT::SyncActionNode
{
public:
    ResetScoopCompleted(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置导航到达标志
class ResetNavigationArrived : public BT::SyncActionNode
{
public:
    ResetNavigationArrived(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置导航规划成功标志
class ResetNavigationPlanningSuccess : public BT::SyncActionNode
{
public:
    ResetNavigationPlanningSuccess(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置抬大臂回令
class ResetArmRaisedAck : public BT::SyncActionNode
{
public:
    ResetArmRaisedAck(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// 重置放平铲斗回令
class ResetBucketLoweredAck : public BT::SyncActionNode
{
public:
    ResetBucketLoweredAck(const std::string& name, const BT::NodeConfiguration& config)
        : BT::SyncActionNode(name, config) {}
    
    static BT::PortsList providedPorts()
    {
        return {};
    }
    
    BT::NodeStatus tick() override;
};

// ========== 注册函数 ==========

// 注册所有节点到工厂
void RegisterNodes(BT::BehaviorTreeFactory& factory, ros::NodeHandle& nh);

void startTaskCallback(const std_msgs::String::ConstPtr& msg);

} // namespace autonomous_loader_bt

#endif // AUTONOMOUS_LOADER_BT_NODES_H
