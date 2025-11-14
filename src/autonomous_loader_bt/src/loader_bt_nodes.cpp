#include "autonomous_loader_bt/loader_bt_nodes.h"
#include "autonomous_loader_bt/ros_topic_manager.h"
#include <geometry_msgs/PoseStamped.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <yaml-cpp/yaml.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.h>
#include <random>
#include <cmath>

namespace autonomous_loader_bt
{

// ========== 配置管理器实现 ==========

bool ConfigManager::loadConfig(const std::string& config_file)
{
    try {
        config_ = YAML::LoadFile(config_file);
        config_loaded_ = true;
        ROS_INFO("Successfully loaded config file: %s", config_file.c_str());
        return true;
    } catch (const YAML::Exception& e) {
        ROS_ERROR("Failed to load config file: %s", e.what());
        return false;
    }
}

geometry_msgs::PoseStamped ConfigManager::getBinCenter(int bin_id)
{
    geometry_msgs::PoseStamped pose;
    pose.header.frame_id = "map";
    pose.header.stamp = ros::Time::now();
    
    if (!config_loaded_) {
        ROS_WARN("Config file not loaded, using default bin location");
        pose.pose.position.x = 10.0;
        pose.pose.position.y = 10.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
        return pose;
    }
    
    std::string cang_key = std::to_string(bin_id);
    if (config_["cang"][cang_key]) {
        auto cang_pose = config_["cang"][cang_key];
        
        pose.pose.position.x = cang_pose["x"].as<double>();
        pose.pose.position.y = cang_pose["y"].as<double>();
        pose.pose.position.z = cang_pose["z"].as<double>();
        
        double yaw = cang_pose["yaw"].as<double>();
        tf2::Quaternion q;
        q.setRPY(0, 0, yaw);
        pose.pose.orientation = tf2::toMsg(q);
        
        ROS_INFO("Get bin %d center position: (%.2f, %.2f)", bin_id, 
                 pose.pose.position.x, pose.pose.position.y);
    } else {
        ROS_WARN("Bin %d config not found, using default location", bin_id);
        pose.pose.position.x = 10.0;
        pose.pose.position.y = 10.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
    }
    
    return pose;
}

geometry_msgs::PoseStamped ConfigManager::getHopperPose(int hopper_id)
{
    geometry_msgs::PoseStamped pose;
    pose.header.frame_id = "map";
    pose.header.stamp = ros::Time::now();
    
    if (!config_loaded_) {
        ROS_WARN("Config file not loaded, using default hopper location");
        pose.pose.position.x = 5.0;
        pose.pose.position.y = 5.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
        return pose;
    }
    
    std::string dou_key = std::to_string(hopper_id);
    if (config_["dou"][dou_key]) {
        auto dou_pose = config_["dou"][dou_key];
        
        pose.pose.position.x = dou_pose["x"].as<double>();
        pose.pose.position.y = dou_pose["y"].as<double>();
        pose.pose.position.z = dou_pose["z"].as<double>();
        
        double yaw = dou_pose["yaw"].as<double>();
        tf2::Quaternion q;
        q.setRPY(0, 0, yaw);
        pose.pose.orientation = tf2::toMsg(q);
        
        ROS_INFO("Get hopper %d position: (%.2f, %.2f)", hopper_id, 
                 pose.pose.position.x, pose.pose.position.y);
    } else {
        ROS_WARN("Hopper %d config not found, using default location", hopper_id);
        pose.pose.position.x = 5.0;
        pose.pose.position.y = 5.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
    }
    
    return pose;
}

geometry_msgs::PoseStamped ConfigManager::getParkingPose(const std::string& parking_name)
{
    geometry_msgs::PoseStamped pose;
    pose.header.frame_id = "map";
    pose.header.stamp = ros::Time::now();
    
    if (!config_loaded_) {
        ROS_WARN("Config file not loaded, using default parking location");
        pose.pose.position.x = 0.0;
        pose.pose.position.y = 0.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
        return pose;
    }
    
    if (config_["parking"][parking_name]) {
        auto parking_config = config_["parking"][parking_name];
        auto pose_config = parking_config["pose"];
        
        pose.pose.position.x = pose_config["x"].as<double>();
        pose.pose.position.y = pose_config["y"].as<double>();
        pose.pose.position.z = pose_config["z"].as<double>();
        
        double yaw = pose_config["yaw"].as<double>();
        tf2::Quaternion q;
        q.setRPY(0, 0, yaw);
        pose.pose.orientation = tf2::toMsg(q);
        
        ROS_INFO("Get parking point %s position: (%.2f, %.2f)", parking_name.c_str(), 
                 pose.pose.position.x, pose.pose.position.y);
    } else {
        ROS_WARN("Parking point %s config not found, using default location", parking_name.c_str());
        pose.pose.position.x = 0.0;
        pose.pose.position.y = 0.0;
        pose.pose.position.z = 0.0;
        pose.pose.orientation.w = 1.0;
    }
    
    return pose;
}

double ConfigManager::getDistanceThreshold(const std::string& threshold_name)
{
    if (!config_loaded_) {
        ROS_WARN("Config file not loaded, using default distance threshold");
        return 6.0;
    }
    
    if (config_["work_parameters"]["distance_thresholds"][threshold_name]) {
        double threshold = config_["work_parameters"]["distance_thresholds"][threshold_name].as<double>();
        ROS_INFO("Get distance threshold %s: %.2f meters", threshold_name.c_str(), threshold);
        return threshold;
    } else {
        ROS_WARN("Distance threshold %s config not found, using default value", threshold_name.c_str());
        return 6.0;
    }
}

double ConfigManager::getTimeout(const std::string& timeout_name)
{
    if (!config_loaded_) {
        ROS_WARN("Config file not loaded, using default timeout");
        return 60.0;
    }
    
    if (config_["work_parameters"]["timeouts"][timeout_name]) {
        double timeout = config_["work_parameters"]["timeouts"][timeout_name].as<double>();
        ROS_INFO("Get timeout %s: %.2f seconds", timeout_name.c_str(), timeout);
        return timeout;
    } else {
        ROS_WARN("Timeout %s config not found, using default value", timeout_name.c_str());
        return 60.0;
    }
}

// ========== 全局状态管理实现 ==========

void GlobalState::addTask(const Task& task)
{
    std::lock_guard<std::mutex> lock(mutex_);
    task_queue_.push(task);
    ROS_INFO("Add new task ID: %d, bin: %d, hopper: %d", 
             task.task_id, task.bin_id, task.hopper_id);
}

bool GlobalState::hasNewTask() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return !task_queue_.empty();
}

Task GlobalState::getNextTask()
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (task_queue_.empty()) {
        return Task();
    }
    Task task = task_queue_.front();
    task_queue_.pop();
    ROS_INFO("Get task ID: %d", task.task_id);
    return task;
}

void GlobalState::clearTasks()
{
    std::lock_guard<std::mutex> lock(mutex_);
    while (!task_queue_.empty()) {
        task_queue_.pop();
    }
    ROS_INFO("Clear all tasks");
}

void GlobalState::setCurrentTask(const Task& task)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_task_ = task;
    ROS_INFO("Set current task ID: %d", task.task_id);
}

Task GlobalState::getCurrentTask() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return current_task_;
}

void GlobalState::setPauseTask(bool pause)
{
    std::lock_guard<std::mutex> lock(mutex_);
    pause_task_ = pause;
    if (pause) {
        ROS_WARN("Received pause task command");
    }
}

void GlobalState::setEndTask(bool end)
{
    std::lock_guard<std::mutex> lock(mutex_);
    end_task_ = end;
    if (end) {
        ROS_WARN("Received end task command");
    }
}

bool GlobalState::isPauseTask() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return pause_task_;
}

bool GlobalState::isEndTask() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return end_task_;
}

void GlobalState::setWorkDeviceCompleted(bool completed)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (work_device_completed_ == completed) {
        return;
    }

    work_device_completed_ = completed;
    if (completed) {
        ROS_INFO("Work device task completed");
    }
}

bool GlobalState::isWorkDeviceCompleted() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return work_device_completed_;
}

void GlobalState::setScoopCompleted(bool completed)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (scoop_completed_ == completed) {
        return;
    }

    scoop_completed_ = completed;
    if (completed) {
        ROS_INFO("Scoop task completed");
    }
}

bool GlobalState::isScoopCompleted() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return scoop_completed_;
}

void GlobalState::setNavigationPlanningSuccess(bool success)
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_planning_success_ = success;
    if (success) {
        ROS_INFO("Navigation path planning successful");
    }
}

void GlobalState::setNavigationArrived(bool arrived)
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_arrived_ = arrived;
    if (arrived) {
        ROS_INFO("Navigation arrived at target position");
    }
}

void GlobalState::setDistanceToGoal(double distance)
{
    std::lock_guard<std::mutex> lock(mutex_);
    // Only update if distance is valid (>= 0)
    // This prevents accidental reset to invalid values
    if (distance >= 0.0) {
        distance_to_goal_ = distance;
    }
}

void GlobalState::setCurrentPose(const geometry_msgs::PoseStamped& pose)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_pose_ = pose;
}

bool GlobalState::isNavigationPlanningSuccess() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return navigation_planning_success_;
}

bool GlobalState::isNavigationArrived() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return navigation_arrived_;
}

double GlobalState::getDistanceToGoal() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return distance_to_goal_;
}

geometry_msgs::PoseStamped GlobalState::getCurrentPose() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return current_pose_;
}

void GlobalState::setScoopPoint(const geometry_msgs::PoseStamped& point)
{
    std::lock_guard<std::mutex> lock(mutex_);
    scoop_point_ = point;
    ROS_INFO("Set scoop point: (%.2f, %.2f)", 
             point.pose.position.x, point.pose.position.y);
}

geometry_msgs::PoseStamped GlobalState::getScoopPoint() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return scoop_point_;
}

bool GlobalState::isScoopPointZero() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return (std::abs(scoop_point_.pose.position.x) < 0.1 && 
            std::abs(scoop_point_.pose.position.y) < 0.1);
}

void GlobalState::updateTaskProgress(const std::string& phase, float progress, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_phase_ = phase;
    current_progress_ = progress;
    status_message_ = message;
    // ROS_INFO("Task progress update: %s - %.1f%% - %s", 
    //          phase.c_str(), progress, message.c_str());
}

void GlobalState::resetWorkDeviceCompleted()
{
    std::lock_guard<std::mutex> lock(mutex_);
    work_device_completed_ = false;
    ROS_INFO("Reset work device completed flag");
}

void GlobalState::resetScoopCompleted()
{
    std::lock_guard<std::mutex> lock(mutex_);
    scoop_completed_ = false;
    scoop_command_active_ = false;
    dump_command_active_ = false;
    ROS_INFO("Reset scoop completed flag");
}

void GlobalState::resetNavigationArrived()
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_arrived_ = false;
    ROS_INFO("Reset navigation arrived flag");
}

void GlobalState::resetNavigationPlanningSuccess()
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_planning_success_ = false;
    ROS_INFO("Reset navigation planning success flag");
}

void GlobalState::resetDistanceToGoal()
{
    std::lock_guard<std::mutex> lock(mutex_);
    distance_to_goal_ = 1000.0; // 设置为很大的值，确保距离检查不会误触发
}

int GlobalState::getCycleCount() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return cycle_count_;
}

void GlobalState::incrementCycleCount()
{
    std::lock_guard<std::mutex> lock(mutex_);
    cycle_count_++;
}

void GlobalState::resetCycleCount()
{
    std::lock_guard<std::mutex> lock(mutex_);
    cycle_count_ = 0;
}

void GlobalState::setArmRaisedAck(bool ack)
{
    std::lock_guard<std::mutex> lock(mutex_);
    arm_raised_ack_ = ack;
}

bool GlobalState::isArmRaisedAck() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return arm_raised_ack_;
}

void GlobalState::resetArmRaisedAck()
{
    std::lock_guard<std::mutex> lock(mutex_);
    arm_raised_ack_ = false;
}

void GlobalState::setBucketLoweredAck(bool ack)
{
    std::lock_guard<std::mutex> lock(mutex_);
    bucket_lowered_ack_ = ack;
}

bool GlobalState::isBucketLoweredAck() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return bucket_lowered_ack_;
}

void GlobalState::resetBucketLoweredAck()
{
    std::lock_guard<std::mutex> lock(mutex_);
    bucket_lowered_ack_ = false;
}

void GlobalState::setScoopCommandActive(bool active)
{
    std::lock_guard<std::mutex> lock(mutex_);
    scoop_command_active_ = active;
}

bool GlobalState::isScoopCommandActive() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return scoop_command_active_;
}

void GlobalState::setDumpCommandActive(bool active)
{
    std::lock_guard<std::mutex> lock(mutex_);
    dump_command_active_ = active;
}

bool GlobalState::isDumpCommandActive() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return dump_command_active_;
}

// ========== 条件节点实现 ==========

BT::NodeStatus CheckEndTask::tick()
{
    auto& state = GlobalState::getInstance();
    bool end_task = state.isEndTask();
    
    // ROS_INFO("Check end task command: %s", end_task ? "yes" : "no");
    return end_task ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckPauseTask::tick()
{
    auto& state = GlobalState::getInstance();
    bool pause_task = state.isPauseTask();
    
    // ROS_INFO("Check pause task command: %s", pause_task ? "yes" : "no");
    return pause_task ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckNewTask::tick()
{
    auto& state = GlobalState::getInstance();
    bool has_task = state.hasNewTask();
    
    // ROS_INFO("Check new task: %s", has_task ? "yes" : "no");
    return has_task ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckWorkDeviceCompleted::tick()
{
    auto& state = GlobalState::getInstance();
    bool completed = state.isWorkDeviceCompleted();
    
    ROS_INFO("Check work device completion status: %s", completed ? "completed" : "not completed");
    return completed ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckScoopCompleted::tick()
{
    auto& state = GlobalState::getInstance();
    bool completed = state.isScoopCompleted();
    
    ROS_INFO("[BT] CheckScoopCompleted: status=%s, result=%s", 
             completed ? "completed" : "not completed",
             completed ? "SUCCESS" : "FAILURE");
    return completed ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckNavigationPlanningSuccess::tick()
{
    auto& state = GlobalState::getInstance();
    bool success = state.isNavigationPlanningSuccess();
    
    ROS_INFO("Check navigation planning success status: %s", success ? "success" : "failed");
    return success ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckNavigationArrived::tick()
{
    auto& state = GlobalState::getInstance();
    bool arrived = state.isNavigationArrived();
    
    ROS_INFO("Check navigation arrival status: %s", arrived ? "arrived" : "not arrived");
    return arrived ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckDistanceThreshold::tick()
{
    std::string threshold_name;
    if (!getInput("threshold_name", threshold_name)) {
        ROS_ERROR("CheckDistanceThreshold: Missing threshold_name parameter");
        return BT::NodeStatus::FAILURE;
    }
    
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    
    double threshold = config.getDistanceThreshold(threshold_name);
    double current_distance = state.getDistanceToGoal();
    
    bool satisfied = current_distance <= threshold;

    if (satisfied) {
        ROS_INFO("[BT] CheckDistanceThreshold[%s]: distance=%.2f m, threshold=%.2f m, result=SUCCESS", 
                 threshold_name.c_str(), current_distance, threshold);
        return BT::NodeStatus::SUCCESS;
    }

    // 返回RUNNING而不是FAILURE，避免上层控制节点提前判定失败，从而持续等待距离进入阈值。
    ROS_INFO("[BT] CheckDistanceThreshold[%s]: distance=%.2f m, threshold=%.2f m, result=RUNNING", 
             threshold_name.c_str(), current_distance, threshold);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus CheckScoopPointZero::tick()
{
    auto& state = GlobalState::getInstance();
    bool is_zero = state.isScoopPointZero();
    
    ROS_INFO("Check if scoop point is (0,0): %s", is_zero ? "yes" : "no");
    return is_zero ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckForNextCycle::tick()
{
    auto& state = GlobalState::getInstance();
    bool has_more_tasks = state.hasNewTask();
    
    ROS_INFO("Check if next cycle needed: %s", has_more_tasks ? "yes" : "no");
    return has_more_tasks ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

// ========== 动作节点实现 ==========

BT::NodeStatus SetArmBucketState::tick()
{
    int code;
    if (!getInput("code", code)) {
        ROS_ERROR("SetArmBucketState: missing input 'code'");
        return BT::NodeStatus::FAILURE;
    }
    auto& tm = ROSTopicManager::getInstance();
    tm.setParam<int>("ArmBucketState", code);
    ROS_INFO("[PARAM] Set ArmBucketState=%d", code);
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForArmBucketCompletion::onStart()
{
    // read timeout from port, fallback to config
    if (!getInput("timeout_s", timeout_s_) || timeout_s_ <= 0.0) {
        auto& cfg = ConfigManager::getInstance();
        timeout_s_ = cfg.getTimeout("work_device_timeout");
    }
    start_time_ = ros::Time::now();
    ROS_INFO("Waiting ArmBucketState completion (timeout=%.1fs)", timeout_s_);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForArmBucketCompletion::onRunning()
{
    int value = 0;
    ros::NodeHandle nh("~");
    if (nh.getParam("ArmBucketState", value)) {
        if (value == 10) {
            ROS_INFO("ArmBucketState completion detected (=10)");
            return BT::NodeStatus::SUCCESS;
        }
        if (value < 0) {
            ROS_ERROR("ArmBucketState failure detected (%d)", value);
            return BT::NodeStatus::FAILURE;
        }
    }
    if ((ros::Time::now() - start_time_).toSec() > timeout_s_) {
        ROS_ERROR("WaitForArmBucketCompletion timeout after %.1fs", timeout_s_);
        return BT::NodeStatus::FAILURE;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForArmBucketCompletion::onHalted()
{
    ROS_INFO("WaitForArmBucketCompletion halted");
}

BT::NodeStatus SetPointAccumulationStart::tick()
{
    ros::NodeHandle nh("~");
    nh.setParam("PointAccumulation", 1);
    ROS_INFO("[PARAM] Set PointAccumulation=1 (start accumulation)");
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForPointAccumulationDone::onStart()
{
    if (!getInput("timeout_s", timeout_s_) || timeout_s_ <= 0.0) {
        auto& cfg = ConfigManager::getInstance();
        timeout_s_ = cfg.getTimeout("accumulation_timeout");
    }
    start_time_ = ros::Time::now();
    ROS_INFO("Waiting PointAccumulation done (timeout=%.1fs)", timeout_s_);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForPointAccumulationDone::onRunning()
{
    int value = 0;
    ros::NodeHandle nh("~");
    if (nh.getParam("PointAccumulation", value)) {
        if (value == 10) {
            ROS_INFO("PointAccumulation completion detected (=10)");
            return BT::NodeStatus::SUCCESS;
        }
        if (value < 0) {
            ROS_ERROR("PointAccumulation failure detected (%d)", value);
            return BT::NodeStatus::FAILURE;
        }
    }
    if ((ros::Time::now() - start_time_).toSec() > timeout_s_) {
        ROS_ERROR("WaitForPointAccumulationDone timeout after %.1fs", timeout_s_);
        return BT::NodeStatus::FAILURE;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForPointAccumulationDone::onHalted()
{
    ROS_INFO("WaitForPointAccumulationDone halted");
}

BT::NodeStatus SendRaiseArmCommand::tick()
{
    ROS_INFO("[STEP 1] Raise Arm - Sending raise arm command to work device module");
    
    // 发布抬大臂指令
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.publishRaiseArmCommand();
    
    // Simulate work device completion (in real application, should wait for callback)
    auto& state = GlobalState::getInstance();
    // state.setWorkDeviceCompleted(true);
    
    ROS_INFO("[STEP 1] Raise Arm - Command sent, waiting for completion");
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendLowerBucketCommand::tick()
{
    ROS_INFO("[BT] SendLowerBucketCommand: Sending lower bucket command");
    
    // 发布放平铲斗指令
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.publishLowerBucketCommand();
    
    // Simulate work device completion (in real application, should wait for callback)
    auto& state = GlobalState::getInstance();
    // state.setWorkDeviceCompleted(true);
    
    ROS_INFO("[BT] SendLowerBucketCommand: Command sent, result=SUCCESS");
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendScoopCommand::tick()
{
    // 检查是否是卸料操作（通过检查当前任务阶段或上下文）
    // 这里通过检查距离和目标位置来判断是铲料还是卸料
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    Task current_task = state.getCurrentTask();
    
    // 获取当前距离和铲料点、料斗位置来判断
    double distance = state.getDistanceToGoal();
    geometry_msgs::PoseStamped scoop_point = state.getScoopPoint();
    geometry_msgs::PoseStamped hopper_pose = config.getHopperPose(current_task.hopper_id);
    
    // 如果距离很近且接近料斗位置，则认为是卸料操作
    double dump_threshold = config.getDistanceThreshold("start_dump_distance");
    bool is_dump = (distance <= dump_threshold + 0.5);  // 允许0.5米误差
    
    bool already_sent = is_dump ? state.isDumpCommandActive() : state.isScoopCommandActive();

    if (already_sent) {
        if (is_dump) {
            ROS_INFO("[STEP 7] Dump - Command already active, waiting for completion");
        } else {
            ROS_INFO("[STEP 5] Scoop - Command already active, waiting for completion");
        }
        return BT::NodeStatus::SUCCESS;
    }

    if (is_dump) {
        ROS_INFO("[STEP 7] Dump - Sending dump command to scoop module");
    } else {
        ROS_INFO("[STEP 5] Scoop - Sending scoop command to scoop module");
    }

    // 发布铲料指令（物理上铲料和卸料可能使用同一个topic）
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.publishStartScoopCommand();

    if (is_dump) {
        state.setDumpCommandActive(true);
        ROS_INFO("[STEP 7] Dump - Command sent, waiting for completion");
    } else {
        state.setScoopCommandActive(true);
        ROS_INFO("[STEP 5] Scoop - Command sent, waiting for completion");
    }
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus RequestScoopPoint::tick()
{
    ROS_INFO("Request scoop point location");
    
    auto& state = GlobalState::getInstance();
    Task current_task = state.getCurrentTask();
    
    // 获取当前任务的料仓ID作为pileID
    uint8_t pileID = static_cast<uint8_t>(current_task.bin_id);
    
    // 通过ROS Service调用获取铲料点
    geometry_msgs::PoseStamped scoop_point;
    auto& topic_manager = ROSTopicManager::getInstance();
    auto& config = ConfigManager::getInstance();
    
    if (topic_manager.requestScoopPoint(pileID, scoop_point))
    {
        // 判断是否为(0,0)
        const double x = scoop_point.pose.position.x;
        const double y = scoop_point.pose.position.y;
        if (std::abs(x) < 1e-3 && std::abs(y) < 1e-3)
        {
            // (0,0) → 使用料仓中心（后续到达中心后再触发点云积累+再次请求）
            geometry_msgs::PoseStamped bin_center = config.getBinCenter(current_task.bin_id);
            state.setScoopPoint(bin_center);
            ROS_INFO("Scoop point is (0,0). Use bin center: (%.2f, %.2f)", 
                     bin_center.pose.position.x, bin_center.pose.position.y);
        }
        else
        {
            // 有效点：按规则x-3m，y不变
            scoop_point.pose.position.x -= 3.0;
            state.setScoopPoint(scoop_point);
            ROS_INFO("Scoop point adjusted to (x-3m): (%.2f, %.2f)", 
                     scoop_point.pose.position.x, scoop_point.pose.position.y);
        }
        return BT::NodeStatus::SUCCESS;
    }
    else
    {
        // Service call failed, use default location based on bin_id
        ROS_WARN("Service call failed, using default scoop point location");
        
        geometry_msgs::PoseStamped bin_center = config.getBinCenter(current_task.bin_id);
        state.setScoopPoint(bin_center);
        
        ROS_INFO("Using bin center as fallback scoop point: (%.2f, %.2f) for bin %d", 
                 bin_center.pose.position.x, bin_center.pose.position.y, current_task.bin_id);
        
        return BT::NodeStatus::SUCCESS;  // Continue workflow even if service failed
    }
}

BT::NodeStatus SendNavigationGoalBinCenter::tick()
{
    ROS_INFO("[STEP 2] Navigation to Bin Center - Preparing navigation goal");
    
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    Task current_task = state.getCurrentTask();
    
    geometry_msgs::PoseStamped bin_center = config.getBinCenter(current_task.bin_id);
    state.setCurrentTask(current_task);
    
    ROS_INFO("[STEP 2] Navigation to Bin Center - Task ID: %d, Bin ID: %d", 
             current_task.task_id, current_task.bin_id);
    
    // 发布导航目标
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.sendMoveBaseGoal(bin_center);
    
    // 注意：距离重置由导航模块负责，在发送导航目标时设置初始距离
    // 不要在这里重置距离，避免与导航模块的距离更新产生竞争
    
    // Simulate navigation planning success
    // state.setNavigationPlanningSuccess(true);
    
    ROS_INFO("[STEP 2] Navigation to Bin Center - Goal sent: (%.2f, %.2f), waiting for arrival", 
             bin_center.pose.position.x, bin_center.pose.position.y);
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalScoopPoint::tick()
{
    ROS_INFO("[STEP 3] Navigation to Scoop Point - Preparing navigation goal");
    
    auto& state = GlobalState::getInstance();
    geometry_msgs::PoseStamped scoop_point = state.getScoopPoint();
    
    // 发布导航目标
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.sendMoveBaseGoal(scoop_point);
    
    // 注意：距离重置由导航模块负责，在发送导航目标时设置初始距离
    // 不要在这里重置距离，避免与导航模块的距离更新产生竞争
    
    // Simulate navigation planning success
    // state.setNavigationPlanningSuccess(true);
    
    ROS_INFO("[STEP 3] Navigation to Scoop Point - Goal sent: (%.2f, %.2f), waiting for arrival", 
             scoop_point.pose.position.x, scoop_point.pose.position.y);
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalHopper::tick()
{
    ROS_INFO("[STEP 6] Navigation to Hopper - Preparing navigation goal");
    
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    Task current_task = state.getCurrentTask();
    
    geometry_msgs::PoseStamped hopper_pose = config.getHopperPose(current_task.hopper_id);
    
    ROS_INFO("[STEP 6] Navigation to Hopper - Task ID: %d, Hopper ID: %d", 
             current_task.task_id, current_task.hopper_id);
    
    // 发布导航目标
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.sendMoveBaseGoal(hopper_pose);
    
    // 注意：距离重置由导航模块负责，在发送导航目标时设置初始距离
    // 不要在这里重置距离，避免与导航模块的距离更新产生竞争
    
    // Simulate navigation planning success
    // state.setNavigationPlanningSuccess(true);
    
    ROS_INFO("[STEP 6] Navigation to Hopper - Goal sent: (%.2f, %.2f), waiting for arrival", 
             hopper_pose.pose.position.x, hopper_pose.pose.position.y);
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalParking::tick()
{
    ROS_INFO("Send navigation goal: parking point");
    
    auto& config = ConfigManager::getInstance();
    geometry_msgs::PoseStamped parking_pose = config.getParkingPose("main_parking");
    
    // 发布导航目标
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.sendMoveBaseGoal(parking_pose);
    
    // Simulate navigation planning success
    auto& state = GlobalState::getInstance();
    // state.setNavigationPlanningSuccess(true);
    
    ROS_INFO("Sent parking point navigation goal: (%.2f, %.2f)", 
             parking_pose.pose.position.x, parking_pose.pose.position.y);
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus PauseNavigation::tick()
{
    ROS_INFO("Send pause navigation command");
    
    // 发布暂停导航指令
    auto& topic_manager = ROSTopicManager::getInstance();
    topic_manager.publishPauseNavigation();
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus UpdateTaskProgress::tick()
{
    std::string phase, message;
    float progress;
    
    if (!getInput("phase", phase) || 
        !getInput("progress", progress) || 
        !getInput("message", message)) {
        ROS_ERROR("UpdateTaskProgress: Missing necessary input parameters");
        return BT::NodeStatus::FAILURE;
    }
    
    auto& state = GlobalState::getInstance();
    state.updateTaskProgress(phase, progress, message);
    
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForWorkDeviceCompletion::onStart()
{
    ROS_INFO("Waiting for work device completion");
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForWorkDeviceCompletion::onRunning()
{
    auto& state = GlobalState::getInstance();
    if (state.isWorkDeviceCompleted()) {
        ROS_INFO("Work device task completed");
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForWorkDeviceCompletion::onHalted()
{
    ROS_INFO("WaitForWorkDeviceCompletion halted");
}

BT::NodeStatus WaitForScoopCompletion::onStart()
{
    ROS_INFO("Waiting for scoop completion");
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForScoopCompletion::onRunning()
{
    auto& state = GlobalState::getInstance();
    if (state.isScoopCompleted()) {
        ROS_INFO("Scoop task completed");
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForScoopCompletion::onHalted()
{
    ROS_INFO("WaitForScoopCompletion halted");
}

BT::NodeStatus WaitForNavigationArrival::onStart()
{
    ROS_INFO("Waiting for navigation arrival");
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForNavigationArrival::onRunning()
{
    auto& state = GlobalState::getInstance();
    
    // Check if new task arrived while waiting for navigation (only in idle branch)
    // If new task arrives, interrupt navigation wait to process task immediately
    // This allows ReactiveFallback to check work branch even when idle branch is waiting
    bool is_ending = state.isEndTask();
    if (!is_ending && state.hasNewTask()) {
        ROS_INFO("New task arrived while waiting for navigation, interrupting navigation wait to process task");
        return BT::NodeStatus::FAILURE;  // Return FAILURE to allow ReactiveFallback to check work branch
    }
    
    if (state.isNavigationArrived()) {
        ROS_INFO("Navigation arrived at target position");
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForNavigationArrival::onHalted()
{
    ROS_INFO("WaitForNavigationArrival halted");
}

BT::NodeStatus WaitForNavigationPlanningSuccess::onStart()
{
    ROS_INFO("Waiting for navigation planning success");
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForNavigationPlanningSuccess::onRunning()
{
    auto& state = GlobalState::getInstance();
    if (state.isNavigationPlanningSuccess()) {
        ROS_INFO("Navigation planning successful");
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForNavigationPlanningSuccess::onHalted()
{
    ROS_INFO("WaitForNavigationPlanningSuccess halted");
}

BT::NodeStatus GetAndSetCurrentTask::tick()
{
    ROS_INFO("Get and set current task");
    
    auto& state = GlobalState::getInstance();
    if (state.hasNewTask()) {
        Task task = state.getNextTask();
        state.setCurrentTask(task);
        ROS_INFO("Set current task ID: %d, bin: %d, hopper: %d", 
                 task.task_id, task.bin_id, task.hopper_id);
        return BT::NodeStatus::SUCCESS;
    }
    
    ROS_WARN("No available tasks");
    return BT::NodeStatus::FAILURE;
}

BT::NodeStatus ResetWorkDeviceCompleted::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetWorkDeviceCompleted();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetScoopCompleted::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetScoopCompleted();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetNavigationArrived::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetNavigationArrived();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetNavigationPlanningSuccess::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetNavigationPlanningSuccess();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetArmRaisedAck::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetArmRaisedAck();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetBucketLoweredAck::tick()
{
    auto& state = GlobalState::getInstance();
    state.resetBucketLoweredAck();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus CheckDistanceGreaterThan::tick()
{
    std::string threshold_name;
    if (!getInput("threshold_name", threshold_name)) {
        ROS_ERROR("CheckDistanceGreaterThan: Missing threshold_name parameter");
        return BT::NodeStatus::FAILURE;
    }
    
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    
    double threshold = config.getDistanceThreshold(threshold_name);
    double current_distance = state.getDistanceToGoal();
    
    bool satisfied = current_distance > threshold;
    
    ROS_INFO("Check distance greater than threshold %s: current distance %.2f meters, threshold %.2f meters, condition met: %s", 
             threshold_name.c_str(), current_distance, threshold, 
             satisfied ? "yes" : "no");
    
    return satisfied ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckArmRaisedAck::tick()
{
    auto& state = GlobalState::getInstance();
    bool ack = state.isArmRaisedAck();
    
    ROS_INFO("Check arm raised ack: %s", ack ? "received" : "not received");
    return ack ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckBucketLoweredAck::tick()
{
    auto& state = GlobalState::getInstance();
    bool ack = state.isBucketLoweredAck();
    
    ROS_INFO("[BT] CheckBucketLoweredAck: ack=%s, result=%s", 
             ack ? "received" : "not received",
             ack ? "SUCCESS" : "FAILURE");
    return ack ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

// ========== 注册函数实现 ==========

void RegisterNodes(BT::BehaviorTreeFactory& factory, ros::NodeHandle& nh)
{
    // 注册条件节点
    factory.registerNodeType<CheckEndTask>("CheckEndTask");
    factory.registerNodeType<CheckPauseTask>("CheckPauseTask");
    factory.registerNodeType<CheckNewTask>("CheckNewTask");
    factory.registerNodeType<CheckWorkDeviceCompleted>("CheckWorkDeviceCompleted");
    factory.registerNodeType<CheckScoopCompleted>("CheckScoopCompleted");
    factory.registerNodeType<CheckNavigationPlanningSuccess>("CheckNavigationPlanningSuccess");
    factory.registerNodeType<CheckNavigationArrived>("CheckNavigationArrived");
    factory.registerNodeType<CheckDistanceThreshold>("CheckDistanceThreshold");
    factory.registerNodeType<CheckDistanceGreaterThan>("CheckDistanceGreaterThan");
    factory.registerNodeType<CheckScoopPointZero>("CheckScoopPointZero");
    factory.registerNodeType<CheckForNextCycle>("CheckForNextCycle");
    factory.registerNodeType<CheckArmRaisedAck>("CheckArmRaisedAck");
    factory.registerNodeType<CheckBucketLoweredAck>("CheckBucketLoweredAck");
    
    // 注册动作节点（新增参数协议节点）
    factory.registerNodeType<SetArmBucketState>("SetArmBucketState");
    factory.registerNodeType<WaitForArmBucketCompletion>("WaitForArmBucketCompletion");
    factory.registerNodeType<SetPointAccumulationStart>("SetPointAccumulationStart");
    factory.registerNodeType<WaitForPointAccumulationDone>("WaitForPointAccumulationDone");

    // 兼容旧节点（BT中将不再使用，但保留注册不影响）
    factory.registerNodeType<SendRaiseArmCommand>("SendRaiseArmCommand");
    factory.registerNodeType<SendLowerBucketCommand>("SendLowerBucketCommand");
    factory.registerNodeType<SendScoopCommand>("SendScoopCommand");
    
    factory.registerNodeType<RequestScoopPoint>("RequestScoopPoint");
    factory.registerNodeType<SendNavigationGoalBinCenter>("SendNavigationGoalBinCenter");
    factory.registerNodeType<SendNavigationGoalScoopPoint>("SendNavigationGoalScoopPoint");
    factory.registerNodeType<SendNavigationGoalHopper>("SendNavigationGoalHopper");
    factory.registerNodeType<SendNavigationGoalParking>("SendNavigationGoalParking");
    factory.registerNodeType<PauseNavigation>("PauseNavigation");
    factory.registerNodeType<UpdateTaskProgress>("UpdateTaskProgress");
    factory.registerNodeType<WaitForWorkDeviceCompletion>("WaitForWorkDeviceCompletion");
    factory.registerNodeType<WaitForScoopCompletion>("WaitForScoopCompletion");
    factory.registerNodeType<WaitForNavigationArrival>("WaitForNavigationArrival");
    factory.registerNodeType<WaitForNavigationPlanningSuccess>("WaitForNavigationPlanningSuccess");
    factory.registerNodeType<GetAndSetCurrentTask>("GetAndSetCurrentTask");
    factory.registerNodeType<ResetWorkDeviceCompleted>("ResetWorkDeviceCompleted");
    factory.registerNodeType<ResetScoopCompleted>("ResetScoopCompleted");
    factory.registerNodeType<ResetNavigationArrived>("ResetNavigationArrived");
    factory.registerNodeType<ResetNavigationPlanningSuccess>("ResetNavigationPlanningSuccess");
    factory.registerNodeType<ResetArmRaisedAck>("ResetArmRaisedAck");
    factory.registerNodeType<ResetBucketLoweredAck>("ResetBucketLoweredAck");
    
    ROS_INFO("Registered all optimized autonomous loader robot behavior tree nodes");
}

} // namespace autonomous_loader_bt
