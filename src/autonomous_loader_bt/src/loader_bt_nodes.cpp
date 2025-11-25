#include "autonomous_loader_bt/loader_bt_nodes.h"
#include "autonomous_loader_bt/ros_topic_manager.h"
#include <geometry_msgs/PoseStamped.h>
#include <std_msgs/String.h>
#include <yaml-cpp/yaml.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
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

bool ConfigManager::parsePoseEntry(const YAML::Node& entry,
                                   geometry_msgs::PoseStamped& pose,
                                   const std::string& context)
{
    if (!entry) {
        return false;
    }

    pose.header.stamp = ros::Time::now();
    pose.header.frame_id = entry["frame_id"] ? entry["frame_id"].as<std::string>() : "map";

    auto fill_position = [&](const YAML::Node& node) -> bool {
        if (!node || !node["x"] || !node["y"]) {
            return false;
        }
        pose.pose.position.x = node["x"].as<double>();
        pose.pose.position.y = node["y"].as<double>();
        pose.pose.position.z = node["z"] ? node["z"].as<double>() : 0.0;
        return true;
    };

    auto fill_orientation_from_quat = [&](const YAML::Node& node) -> bool {
        if (!node || !node["x"] || !node["y"] || !node["z"] || !node["w"]) {
            return false;
        }
        pose.pose.orientation.x = node["x"].as<double>();
        pose.pose.orientation.y = node["y"].as<double>();
        pose.pose.orientation.z = node["z"].as<double>();
        pose.pose.orientation.w = node["w"].as<double>();
        return true;
    };

    auto fill_orientation_from_yaw = [&](const YAML::Node& node) -> bool {
        if (!node || !node["yaw"]) {
            return false;
        }
        double yaw = node["yaw"].as<double>();
        tf2::Quaternion q;
        q.setRPY(0.0, 0.0, yaw);
        pose.pose.orientation = tf2::toMsg(q);
        return true;
    };

    // Preferred: ROS PoseStamped layout
    const YAML::Node pose_node = entry["pose"];
    bool position_ok = false;
    bool orientation_ok = false;
    if (pose_node) {
        if (pose_node["position"] || pose_node["orientation"]) {
            position_ok = fill_position(pose_node["position"] ? pose_node["position"] : pose_node);
            orientation_ok = fill_orientation_from_quat(pose_node["orientation"])
                             || fill_orientation_from_yaw(pose_node);
        } else {
            position_ok = fill_position(pose_node);
            orientation_ok = fill_orientation_from_yaw(pose_node);
        }
    }

    // Legacy flat format fallback
    if (!position_ok) {
        position_ok = fill_position(entry);
    }
    if (!orientation_ok) {
        orientation_ok = fill_orientation_from_quat(entry)
                         || fill_orientation_from_yaw(entry);
    }

    if (!position_ok || !orientation_ok) {
        ROS_WARN("Failed to parse pose for %s (position_ok=%d, orientation_ok=%d)",
                 context.c_str(), static_cast<int>(position_ok), static_cast<int>(orientation_ok));
    }

    return position_ok && orientation_ok;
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
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
        return pose;
    }
    
    std::string cang_key = std::to_string(bin_id);
    if (config_["cang"][cang_key]) {
        if (!parsePoseEntry(config_["cang"][cang_key], pose, "cang[" + cang_key + "]")) {
            ROS_WARN("Bin %d pose parse failed, falling back to default", bin_id);
            pose.pose.position.x = 10.0;
            pose.pose.position.y = 10.0;
            tf2::Quaternion q; q.setRPY(0, 0, 0);
            pose.pose.orientation = tf2::toMsg(q);
        }
    } else {
        ROS_WARN("Bin %d config not found, using default location", bin_id);
        pose.pose.position.x = 10.0;
        pose.pose.position.y = 10.0;
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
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
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
        return pose;
    }
    
    std::string dou_key = std::to_string(hopper_id);
    if (config_["dou"][dou_key]) {
        if (!parsePoseEntry(config_["dou"][dou_key], pose, "dou[" + dou_key + "]")) {
            ROS_WARN("Hopper %d pose parse failed, falling back to default", hopper_id);
            pose.pose.position.x = 5.0;
            pose.pose.position.y = 5.0;
            tf2::Quaternion q; q.setRPY(0, 0, 0);
            pose.pose.orientation = tf2::toMsg(q);
        }
    } else {
        ROS_WARN("Hopper %d config not found, using default location", hopper_id);
        pose.pose.position.x = 5.0;
        pose.pose.position.y = 5.0;
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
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
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
        return pose;
    }
    
    if (config_["parking"][parking_name]) {
        if (!parsePoseEntry(config_["parking"][parking_name], pose, "parking[" + parking_name + "]")) {
            ROS_WARN("Parking %s pose parse failed, using default", parking_name.c_str());
            tf2::Quaternion q; q.setRPY(0, 0, 0);
            pose.pose.orientation = tf2::toMsg(q);
        }
    } else {
        ROS_WARN("Parking point %s config not found, using default location", parking_name.c_str());
        tf2::Quaternion q; q.setRPY(0, 0, 0);
        pose.pose.orientation = tf2::toMsg(q);
    }
    return pose;
}

double ConfigManager::getDistanceThreshold(const std::string& threshold_name)
{
    if (config_loaded_ && config_["work_parameters"]["distance_thresholds"][threshold_name]) {
        return config_["work_parameters"]["distance_thresholds"][threshold_name].as<double>();
    }
    ROS_WARN("Distance threshold '%s' not found, using default 6.0m", threshold_name.c_str());
    return 6.0;
}

double ConfigManager::getTimeout(const std::string& timeout_name)
{
    if (config_loaded_ && config_["work_parameters"]["timeouts"][timeout_name]) {
        return config_["work_parameters"]["timeouts"][timeout_name].as<double>();
    }
    ROS_WARN("Timeout '%s' not found, using default 60.0s", timeout_name.c_str());
    return 60.0;
}

// ========== 全局状态管理实现 ==========

void GlobalState::addTask(const Task& task)
{
    std::lock_guard<std::mutex> lock(mutex_);
    task_queue_.push(task);
}

void GlobalState::incrementTasksStarted()
{
    std::lock_guard<std::mutex> lock(mutex_);
    tasks_started_++;
}

int GlobalState::getTasksStarted() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return tasks_started_;
}

bool GlobalState::hasNewTask() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return !task_queue_.empty();
}

Task GlobalState::getNextTask()
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (task_queue_.empty()) { return Task(); }
    Task task = task_queue_.front();
    task_queue_.pop();
    return task;
}

void GlobalState::clearTasks()
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::queue<Task> empty;
    task_queue_.swap(empty);
}

void GlobalState::setCurrentTask(const Task& task)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_task_ = task;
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
}

void GlobalState::setEndTask(bool end)
{
    std::lock_guard<std::mutex> lock(mutex_);
    end_task_ = end;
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

void GlobalState::setNavigationArrived(bool arrived)
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_arrived_ = arrived;
}

void GlobalState::setDistanceToGoal(double distance)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (distance >= 0.0) { distance_to_goal_ = distance; }
}

void GlobalState::setCurrentPose(const geometry_msgs::PoseStamped& pose)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_pose_ = pose;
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
}

geometry_msgs::PoseStamped GlobalState::getScoopPoint() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return scoop_point_;
}

bool GlobalState::isScoopPointZero() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return (std::abs(scoop_point_.pose.position.x) < 1e-3 && 
            std::abs(scoop_point_.pose.position.y) < 1e-3);
}

void GlobalState::updateTaskProgress(const std::string& phase, float progress, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    current_phase_ = phase;
    current_progress_ = progress;
    status_message_ = message;
}

void GlobalState::resetNavigationArrived()
{
    std::lock_guard<std::mutex> lock(mutex_);
    navigation_arrived_ = false;
}

void GlobalState::resetDistanceToGoal()
{
    std::lock_guard<std::mutex> lock(mutex_);
    distance_to_goal_ = 1000.0;
    ROS_INFO("Reset distance_to_goal to 1000.0");
}

void GlobalState::resetDistanceReduction()
{
    std::lock_guard<std::mutex> lock(mutex_);
    segment_start_distance_ = -1.0;
    segment_max_reduction_ = 0.0;
    ROS_INFO("[DistReduce] Reset segment distance reduction trackers");
}

void GlobalState::updateDistanceReduction(double current_distance_to_goal)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (current_distance_to_goal < 0.0 || !std::isfinite(current_distance_to_goal)) {
        return;
    }
    if (segment_start_distance_ < 0.0) {
        segment_start_distance_ = current_distance_to_goal;
        segment_max_reduction_ = 0.0;
        return;
    }
    double reduction = segment_start_distance_ - current_distance_to_goal;
    if (reduction > segment_max_reduction_) {
        segment_max_reduction_ = reduction;
    }
}

double GlobalState::getMaxDistanceReduction() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return segment_max_reduction_;
}


// ========== 条件节点实现 ==========

BT::NodeStatus CheckEndTask::tick()
{
    return GlobalState::getInstance().isEndTask() ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckPauseTask::tick()
{
    return GlobalState::getInstance().isPauseTask() ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckNewTask::tick()
{
    return GlobalState::getInstance().hasNewTask() ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckNavigationArrived::tick()
{
    std::string msg;
    getInput("message", msg);
    if (GlobalState::getInstance().isNavigationArrived()) {
        ROS_INFO("[NAV] Arrival confirmed for: %s", msg.c_str());
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckDistanceThreshold::tick()
{
    std::string threshold_name;
    if (!getInput("threshold_name", threshold_name)) { return BT::NodeStatus::FAILURE; }
    
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    
    double threshold = config.getDistanceThreshold(threshold_name);
    double current_distance = state.getDistanceToGoal();
    
    return current_distance <= threshold ? BT::NodeStatus::SUCCESS : BT::NodeStatus::RUNNING;
}

BT::NodeStatus CheckScoopPointZero::tick()
{
    return GlobalState::getInstance().isScoopPointZero() ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckForNextCycle::tick()
{
    return GlobalState::getInstance().hasNewTask() ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}

BT::NodeStatus CheckDistanceFromLastHopper::tick()
{
    double distance_gt;
    if (!getInput("distance_gt", distance_gt)) { return BT::NodeStatus::FAILURE; }

    auto& state = GlobalState::getInstance();
    double reduced = state.getMaxDistanceReduction();

    if (reduced >= distance_gt) {
        ROS_INFO("[CheckDist] Reduced distance since segment start: %.2f m >= threshold %.2f m. Success.", reduced, distance_gt);
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus IsFirstTask::tick()
{
    int n = GlobalState::getInstance().getTasksStarted();
    return (n == 1) ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
}


// ========== 动作节点实现 ==========

BT::NodeStatus SetArmBucketState::tick()
{
    int code;
    if (!getInput("code", code)) { return BT::NodeStatus::FAILURE; }
    ros::NodeHandle nh("~");
    nh.setParam("ArmBucketState", code);
    ROS_INFO("[PARAM] Set ArmBucketState=%d", code);
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForArmBucketCompletion::onStart()
{
    if (!getInput("timeout_s", timeout_s_) || timeout_s_ <= 0.0) {
        timeout_s_ = ConfigManager::getInstance().getTimeout("work_device_timeout");
    }
    start_time_ = ros::Time::now();
    
    std::string msg;
    getInput("message", msg);

    ROS_INFO("[WAIT] %s. Waiting for 'ArmBucketState' to be set to 10 (by Work Device). Timeout: %.1fs", msg.c_str(), timeout_s_);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForArmBucketCompletion::onRunning()
{
    int value = 0;
    ros::NodeHandle nh("~");
    if (nh.getParam("ArmBucketState", value)) {
        if (value == 10) { return BT::NodeStatus::SUCCESS; }
        if (value < 0) { return BT::NodeStatus::FAILURE; }
    }
    if ((ros::Time::now() - start_time_).toSec() > timeout_s_) {
        ROS_ERROR("WaitForArmBucketCompletion timeout after %.1fs", timeout_s_);
        return BT::NodeStatus::FAILURE;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForArmBucketCompletion::onHalted() {}

BT::NodeStatus SetPointAccumulationStart::tick()
{
    ros::NodeHandle nh("~");
    nh.setParam("PointAccumulation", 1);
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForPointAccumulationDone::onStart()
{
    if (!getInput("timeout_s", timeout_s_) || timeout_s_ <= 0.0) {
        timeout_s_ = ConfigManager::getInstance().getTimeout("accumulation_timeout");
    }
    start_time_ = ros::Time::now();

    std::string msg;
    getInput("message", msg);

    ROS_INFO("[WAIT] %s. Waiting for 'PointAccumulation' to be set to 10 (by Calculation Module). Timeout: %.1fs", msg.c_str(), timeout_s_);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForPointAccumulationDone::onRunning()
{
    int value = 0;
    ros::NodeHandle nh("~");
    if (nh.getParam("PointAccumulation", value)) {
        if (value == 10) { return BT::NodeStatus::SUCCESS; }
        if (value < 0) { return BT::NodeStatus::FAILURE; }
    }
    if ((ros::Time::now() - start_time_).toSec() > timeout_s_) {
        ROS_ERROR("WaitForPointAccumulationDone timeout after %.1fs", timeout_s_);
        return BT::NodeStatus::FAILURE;
    }
    return BT::NodeStatus::RUNNING;
}

void WaitForPointAccumulationDone::onHalted() {}

BT::NodeStatus RequestScoopPoint::tick()
{
    auto& state = GlobalState::getInstance();
    uint8_t pileID = static_cast<uint8_t>(state.getCurrentTask().bin_id);
    
    geometry_msgs::PoseStamped scoop_point;
    auto& topic_manager = ROSTopicManager::getInstance();
    GlobalState::getInstance().resetDistanceReduction();
    GlobalState::getInstance().resetDistanceReduction();
    
    if (topic_manager.requestScoopPoint(pileID, scoop_point)) {
        if (std::abs(scoop_point.pose.position.x) > 1e-3 || std::abs(scoop_point.pose.position.y) > 1e-3) {
            scoop_point.pose.position.x -= 3.0;
        }
        state.setScoopPoint(scoop_point);
    } else {
        state.setScoopPoint(ConfigManager::getInstance().getBinCenter(pileID));
    }
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalBinCenter::tick()
{
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    auto& topic_manager = ROSTopicManager::getInstance();
    GlobalState::getInstance().resetDistanceReduction();
    topic_manager.sendMoveBaseGoal(config.getBinCenter(state.getCurrentTask().bin_id), "铲料");
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalScoopPoint::tick()
{
    auto& topic_manager = ROSTopicManager::getInstance();
    GlobalState::getInstance().resetDistanceReduction();
    topic_manager.sendMoveBaseGoal(GlobalState::getInstance().getScoopPoint(), "铲料");
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalHopper::tick()
{
    auto& state = GlobalState::getInstance();
    auto& config = ConfigManager::getInstance();
    auto& topic_manager = ROSTopicManager::getInstance();
    GlobalState::getInstance().resetDistanceReduction();
    topic_manager.sendMoveBaseGoal(config.getHopperPose(state.getCurrentTask().hopper_id), "卸料");
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus SendNavigationGoalParking::tick()
{
    auto& config = ConfigManager::getInstance();
    auto& topic_manager = ROSTopicManager::getInstance();
    GlobalState::getInstance().resetDistanceReduction();
    topic_manager.sendMoveBaseGoal(config.getParkingPose("main_parking"));
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus PauseNavigation::tick()
{
    ROSTopicManager::getInstance().cancelMoveBaseGoal();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus UpdateTaskProgress::tick()
{
    std::string phase, message;
    float progress;
    if (!getInput("phase", phase) || !getInput("progress", progress) || !getInput("message", message)) {
        return BT::NodeStatus::FAILURE;
    }
    GlobalState::getInstance().updateTaskProgress(phase, progress, message);
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus WaitForNavigationArrival::onStart()
{
    std::string msg;
    getInput("message", msg);
    ROS_INFO("[WAIT] %s. Waiting for navigation arrival.", msg.c_str());
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForNavigationArrival::onRunning()
{
    if (GlobalState::getInstance().isNavigationArrived()) { return BT::NodeStatus::SUCCESS; }
    if (GlobalState::getInstance().hasNewTask()) { return BT::NodeStatus::FAILURE; } // Allow interruption
    return BT::NodeStatus::RUNNING;
}

void WaitForNavigationArrival::onHalted() {}

BT::NodeStatus GetAndSetCurrentTask::tick()
{
    auto& state = GlobalState::getInstance();
    if (state.hasNewTask()) {
        state.setCurrentTask(state.getNextTask());
        state.incrementTasksStarted();
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::FAILURE;
}

BT::NodeStatus ResetNavigationArrived::tick()
{
    GlobalState::getInstance().resetNavigationArrived();
    return BT::NodeStatus::SUCCESS;
}

BT::NodeStatus ResetDistanceToGoal::tick()
{
    GlobalState::getInstance().resetDistanceToGoal();
    return BT::NodeStatus::SUCCESS;
}


// ========== 注册函数实现 ==========

void RegisterNodes(BT::BehaviorTreeFactory& factory, ros::NodeHandle& nh)
{
    // Conditions
    factory.registerNodeType<CheckEndTask>("CheckEndTask");
    factory.registerNodeType<CheckPauseTask>("CheckPauseTask");
    factory.registerNodeType<CheckNewTask>("CheckNewTask");
    factory.registerNodeType<CheckNavigationArrived>("CheckNavigationArrived");
    factory.registerNodeType<CheckDistanceThreshold>("CheckDistanceThreshold");
    factory.registerNodeType<CheckScoopPointZero>("CheckScoopPointZero");
    factory.registerNodeType<CheckForNextCycle>("CheckForNextCycle");
    factory.registerNodeType<CheckDistanceFromLastHopper>("CheckDistanceFromLastHopper");
    factory.registerNodeType<IsFirstTask>("IsFirstTask");
    
    // Actions
    factory.registerNodeType<SetArmBucketState>("SetArmBucketState");
    factory.registerNodeType<WaitForArmBucketCompletion>("WaitForArmBucketCompletion");
    factory.registerNodeType<SetPointAccumulationStart>("SetPointAccumulationStart");
    factory.registerNodeType<WaitForPointAccumulationDone>("WaitForPointAccumulationDone");
    factory.registerNodeType<RequestScoopPoint>("RequestScoopPoint");
    factory.registerNodeType<SendNavigationGoalBinCenter>("SendNavigationGoalBinCenter");
    factory.registerNodeType<SendNavigationGoalScoopPoint>("SendNavigationGoalScoopPoint");
    factory.registerNodeType<SendNavigationGoalHopper>("SendNavigationGoalHopper");
    factory.registerNodeType<SendNavigationGoalParking>("SendNavigationGoalParking");
    factory.registerNodeType<PauseNavigation>("PauseNavigation");
    factory.registerNodeType<UpdateTaskProgress>("UpdateTaskProgress");
    factory.registerNodeType<WaitForNavigationArrival>("WaitForNavigationArrival");
    factory.registerNodeType<GetAndSetCurrentTask>("GetAndSetCurrentTask");
    factory.registerNodeType<ResetNavigationArrived>("ResetNavigationArrived");
    factory.registerNodeType<ResetDistanceToGoal>("ResetDistanceToGoal");

    ROS_INFO("Registered all autonomous loader robot behavior tree nodes");
}

} // namespace autonomous_loader_bt
