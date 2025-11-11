#include <ros/ros.h>
#include <ros/package.h>
#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/loggers/bt_cout_logger.h>
#include <behaviortree_cpp/loggers/bt_file_logger_v2.h>
#include <std_msgs/String.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <std_msgs/Int8.h>
#include <geometry_msgs/PoseStamped.h>
#include <cstdlib>
#include <unistd.h>
#include <cmath>
#include "autonomous_loader_msgs/TaskCommand.h"
#include "autonomous_loader_bt/loader_bt_nodes.h"
#include "autonomous_loader_bt/ros_topic_manager.h"
#include "shuju/cangdou.h"
#include <stdexcept> // 用于 std::runtime_error

// ---------------------------------------------------------------
//  用于将 CMake 注入的宏转换为 C++ 字符串的辅助宏
// ---------------------------------------------------------------
#define XSTR(s) STR(s)
#define STR(s) #s

class AutonomousLoaderBTNode
{
public:
    AutonomousLoaderBTNode(ros::NodeHandle& nh) : nh_(nh)
    {
        // 获取参数
        std::string tree_file;
        std::string config_file;
        double loop_rate;
        bool enable_logging;
        bool enable_console_logging;
        std::string log_file;
        
        nh_.param<std::string>("tree_file", tree_file, "autonomous_loader_tree.xml");
        nh_.param<std::string>("config_file", config_file, "loader_config.yaml");
        nh_.param<double>("tree_loop_rate", loop_rate, 10.0);
        nh_.param<bool>("enable_logging", enable_logging, true);
        nh_.param<bool>("enable_console_logging", enable_console_logging, false);  // Disable console logging by default
        nh_.param<std::string>("log_file", log_file, "autonomous_loader_logs.btlog");

        ROS_INFO("Starting autonomous loader robot behavior tree node");
        ROS_INFO("Tree file: %s", tree_file.c_str());
        ROS_INFO("Config file: %s", config_file.c_str());
        ROS_INFO("Loop rate: %.1f Hz", loop_rate);

        // 加载配置文件
        loadConfigFile(config_file);

        // 创建ROS发布者和订阅者
        setupROSTopics();
        
        // 初始化ROS话题管理器
        auto& topic_manager = autonomous_loader_bt::ROSTopicManager::getInstance();
        topic_manager.initialize(nh_);

        // 创建BehaviorTree工厂
        BT::BehaviorTreeFactory factory;

        // 注册自定义节点
        autonomous_loader_bt::RegisterNodes(factory, nh_);

        try {
            // Build tree file path
            std::string tree_path = getPackagePath() + "/trees/" + tree_file;
            
            // 创建行为树
            tree_ = factory.createTreeFromFile(tree_path);
            ROS_INFO("Successfully loaded behavior tree: %s", tree_path.c_str());

            // 设置日志记录器
            if (enable_logging) {
                setupLoggers(log_file, enable_console_logging);
            }

            // 创建定时器
            timer_ = nh_.createTimer(ros::Duration(1.0 / loop_rate),
                                   &AutonomousLoaderBTNode::executeTree, this);

            ROS_INFO("Waiting for tasks from scheduler (service /liaodou or topic /scheduler/start_task)");

        } catch (const std::exception& e) {
            ROS_ERROR("Failed to create behavior tree: %s", e.what());
            ros::shutdown();
        }
    }

private:
    /**
     * @brief 获取此包的根路径 (在 src/ 目录下)
     *
     * 此函数从 CMake 在编译时注入的 AUTONOMOUS_LOADER_BT_PATH 宏获取路径。
     *
     * 这避免了使用 ros::package::getPath() (可能导致堆损坏)     */
    std::string getPackagePath()
    {
        // 1. 从 CMake 宏获取路径
        // XSTR(AUTONOMOUS_LOADER_BT_PATH) 会将宏转换为C字符串
        // 例如: "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_bt"
        std::string path = XSTR(AUTONOMOUS_LOADER_BT_PATH);

        // 2. （重要）验证路径是否为空或未定义
        if (path.empty() || path == "AUTONOMOUS_LOADER_BT_PATH") {
            // 如果 CMake 配置失败，这将防止静默错误
            throw std::runtime_error("AUTONOMOUS_LOADER_BT_PATH 未在 CMake 中正确设置!");
        }

        // 3. （可选）验证路径是否真的存在
        if (access(path.c_str(), F_OK) != 0) {
            // 如果路径不存在，发出警告或抛出错误
            // (这不应该发生，除非您在编译后移动了文件)
            throw std::runtime_error("Package path " + path + " not found!");
        }

        // 4. 返回在编译时确定的正确路径
        return path;
    }
    
    void loadConfigFile(const std::string& config_file)
    {
        std::string config_path = getPackagePath() + "/config/" + config_file;
        
        auto& config_manager = autonomous_loader_bt::ConfigManager::getInstance();
        if (!config_manager.loadConfig(config_path)) {
            ROS_WARN("Config file loading failed, will use default configuration");
        }
    }

    void setupROSTopics()
    {
        // 发布者
        status_pub_ = nh_.advertise<std_msgs::String>("state_machine/status", 10);
        workstate_pub_ = nh_.advertise<std_msgs::Int8>("workstate", 10);
        raise_arm_pub_ = nh_.advertise<std_msgs::Bool>("work_device/raise_arm", 10);
        lower_bucket_pub_ = nh_.advertise<std_msgs::Bool>("work_device/lower_bucket", 10);
        start_scoop_pub_ = nh_.advertise<std_msgs::Bool>("scoop/start_scoop", 10);
        navigation_goal_pub_ = nh_.advertise<geometry_msgs::PoseStamped>("navigation/goal", 10);
        navigation_pause_pub_ = nh_.advertise<std_msgs::Bool>("navigation/pause", 10);
        
        // 订阅者
        start_task_sub_ = nh_.subscribe("scheduler/start_task", 10, 
                                        &AutonomousLoaderBTNode::startTaskCallback, this);
        pause_task_sub_ = nh_.subscribe("scheduler/pause_task", 10, 
                                       &AutonomousLoaderBTNode::pauseTaskCallback, this);
        end_task_sub_ = nh_.subscribe("scheduler/end_task", 10, 
                                     &AutonomousLoaderBTNode::endTaskCallback, this);
        work_device_completed_sub_ = nh_.subscribe("work_device/task_completed", 10, 
                                                  &AutonomousLoaderBTNode::workDeviceCompletedCallback, this);
        arm_raised_sub_ = nh_.subscribe("work_device/arm_raised", 10, 
                                       &AutonomousLoaderBTNode::armRaisedCallback, this);
        bucket_lowered_sub_ = nh_.subscribe("work_device/bucket_lowered", 10, 
                                           &AutonomousLoaderBTNode::bucketLoweredCallback, this);
        scoop_completed_sub_ = nh_.subscribe("scoop/scoop_completed", 10, 
                                            &AutonomousLoaderBTNode::scoopCompletedCallback, this);
        navigation_planning_success_sub_ = nh_.subscribe("navigation/planning_success", 10, 
                                                        &AutonomousLoaderBTNode::navigationPlanningSuccessCallback, this);
        navigation_arrived_sub_ = nh_.subscribe("navigation/arrived", 10, 
                                               &AutonomousLoaderBTNode::navigationArrivedCallback, this);
        distance_to_goal_sub_ = nh_.subscribe("navigation/distance_to_goal", 10, 
                                             &AutonomousLoaderBTNode::distanceToGoalCallback, this);
        current_pose_sub_ = nh_.subscribe("navigation/current_pose", 10, 
                                         &AutonomousLoaderBTNode::currentPoseCallback, this);
        
        // 服务端：接收调度下发任务
        task_service_ = nh_.advertiseService("liaodou", &AutonomousLoaderBTNode::taskServiceCallback, this);
        
        ROS_INFO("Service /liaodou advertised (private namespace: %s/liaodou)", nh_.getNamespace().c_str());
        ROS_INFO("Waiting for task requests from scheduler...");

        ROS_INFO("All ROS topics set up");
    }

    void setupLoggers(const std::string& log_file, bool enable_console)
    {
        // 控制台日志记录器（可选，默认禁用）
        if (enable_console) {
            console_logger_ = std::make_unique<BT::StdCoutLogger>(tree_);
            ROS_INFO("Console logging enabled");
        } else {
            ROS_INFO("Console logging disabled (use enable_console_logging:=true to enable)");
        }
        
        // 文件日志记录器
        try {
            file_logger_ = std::make_unique<BT::FileLogger2>(tree_, log_file);
            ROS_INFO("File logging enabled: %s", log_file.c_str());
        } catch (const std::exception& e) {
            ROS_WARN("Failed to create file logger: %s", e.what());
        }
    }

    void executeTree(const ros::TimerEvent&)
    {
        try {
            // 执行行为树的一个tick
            BT::NodeStatus status = tree_.tickOnce();
            
            // 发布状态信息
            publishStatus(status);
            publishWorkState(status);
            
            // If tree execution completes, can restart or stop
            if (status == BT::NodeStatus::SUCCESS || status == BT::NodeStatus::FAILURE) {
                // ROS_INFO("Behavior tree execution completed, status: %s", 
                //         (status == BT::NodeStatus::SUCCESS) ? "SUCCESS" : "FAILURE");
                
                // Can restart the tree
                tree_.haltTree();
                // ROS_INFO("Restarting behavior tree");
            }
            
        } catch (const std::exception& e) {
            ROS_ERROR("Error executing behavior tree: %s", e.what());
        }
    }

    void publishStatus(BT::NodeStatus status)
    {
        std_msgs::String status_msg;
        switch (status) {
            case BT::NodeStatus::SUCCESS:
                status_msg.data = "SUCCESS";
                break;
            case BT::NodeStatus::FAILURE:
                status_msg.data = "FAILURE";
                break;
            case BT::NodeStatus::RUNNING:
                status_msg.data = "RUNNING";
                break;
            case BT::NodeStatus::IDLE:
                status_msg.data = "IDLE";
                break;
            case BT::NodeStatus::SKIPPED:
                status_msg.data = "SKIPPED";
                break;
        }
        status_pub_.publish(status_msg);
    }

    // 0空闲 1执行中 2暂停中 3结束中 4已结束
    void publishWorkState(BT::NodeStatus bt_status)
    {
        int8_t work_state = 0;

        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        const bool is_pausing = state.isPauseTask();
        const bool is_ending = state.isEndTask();
        const bool has_tasks = state.hasNewTask();

        if (is_pausing) {
            work_state = 2; // 暂停中
        } else if (is_ending) {
            // 若尚未完全结束，标记为结束中
            work_state = (bt_status == BT::NodeStatus::IDLE) ? 4 : 3;
        } else if (bt_status == BT::NodeStatus::RUNNING || has_tasks) {
            work_state = 1; // 执行中
        } else if (bt_status == BT::NodeStatus::IDLE) {
            work_state = 0; // 空闲
        }

        std_msgs::Int8 msg;
        msg.data = work_state;
        workstate_pub_.publish(msg);
        nh_.setParam("workstate", static_cast<int>(work_state));
    }


    // ========== ROS回调函数 ==========

    void startTaskCallback(const autonomous_loader_msgs::TaskCommand::ConstPtr& msg)
    {
        ROS_INFO("Received start task command - Task ID: %d, Bin: %d, Hopper: %d, Type: %s", 
                 msg->task_id, msg->bin_id, msg->hopper_id, msg->task_type.c_str());
        
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        
        // Create task
        autonomous_loader_bt::Task task(msg->task_id, msg->bin_id, msg->hopper_id, msg->task_type);
        
        // Add to task queue
        state.addTask(task);
        
        // Check queue size after adding
        bool has_new = state.hasNewTask();
        ROS_INFO("Task added to queue. Has new task: %s", has_new ? "yes" : "no");
    }

    void pauseTaskCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setPauseTask(msg->data);
        ROS_INFO("Received pause task command: %s", msg->data ? "yes" : "no");
    }

    void endTaskCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setEndTask(msg->data);
        ROS_INFO("Received end task command: %s", msg->data ? "yes" : "no");
    }

    void workDeviceCompletedCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setWorkDeviceCompleted(msg->data);
        ROS_INFO("Work device task completion status: %s", msg->data ? "completed" : "not completed");
    }

    void armRaisedCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        if (msg->data) {
            ROS_INFO("Received arm raised completion acknowledgment");
            auto& state = autonomous_loader_bt::GlobalState::getInstance();
            state.setArmRaisedAck(true);
            state.setWorkDeviceCompleted(true);
        }
    }

    void bucketLoweredCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        if (msg->data) {
            ROS_INFO("Received bucket lowered completion acknowledgment");
            auto& state = autonomous_loader_bt::GlobalState::getInstance();
            state.setBucketLoweredAck(true);
            state.setWorkDeviceCompleted(true);
        }
    }

    void scoopCompletedCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        bool previous = state.isScoopCompleted();
        state.setScoopCompleted(msg->data);
        if (previous != msg->data) {
            ROS_INFO("Scoop task completion status: %s", msg->data ? "completed" : "not completed");
        }
    }

    void navigationPlanningSuccessCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setNavigationPlanningSuccess(msg->data);
        ROS_INFO("Navigation path planning status: %s", msg->data ? "success" : "failed");
    }

    void navigationArrivedCallback(const std_msgs::Bool::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setNavigationArrived(msg->data);
        ROS_INFO("Navigation arrival status: %s", msg->data ? "arrived" : "not arrived");
    }

    void distanceToGoalCallback(const std_msgs::Float64::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        double previous = state.getDistanceToGoal();
        state.setDistanceToGoal(msg->data);

        // 仅当距离发生明显变化时才记录日志，避免刷屏
        if (std::fabs(previous - msg->data) >= 0.1) {
            ROS_INFO("Distance to goal updated: %.2f meters", msg->data);
        }
    }

    void currentPoseCallback(const geometry_msgs::PoseStamped::ConstPtr& msg)
    {
        auto& state = autonomous_loader_bt::GlobalState::getInstance();
        state.setCurrentPose(*msg);
    }

    // Service callback: receive task from scheduler and respond
    bool taskServiceCallback(shuju::cangdou::Request& req, shuju::cangdou::Response& res)
    {
        ROS_INFO("Received service task: taskID=%d, bin=%d, hopper=%d", req.taskID, req.cang, req.dou);

        auto& state = autonomous_loader_bt::GlobalState::getInstance();

        // Map service request to internal task (default type is "scoop")
        autonomous_loader_bt::Task task(static_cast<int>(req.taskID),
                                        static_cast<int>(req.cang),
                                        static_cast<int>(req.dou),
                                        "scoop");
        state.addTask(task);

        // Publish bin ID to parameter server
        nh_.setParam("canggoal", static_cast<int>(req.cang));
        ROS_INFO("Parameter canggoal set to %d", static_cast<int>(req.cang));

        // Respond immediately
        res.huiying = true;

        // Update work state to running
        std_msgs::Int8 ws; ws.data = 1;
        workstate_pub_.publish(ws);
        nh_.setParam("workstate", 1);

        ROS_INFO("Task added to queue and responded with huiying=true");
        return true;
    }

    ros::NodeHandle& nh_;
    BT::Tree tree_;
    ros::Timer timer_;
    
    // ROS发布者
    ros::Publisher status_pub_;
    ros::Publisher workstate_pub_;
    ros::Publisher raise_arm_pub_;
    ros::Publisher lower_bucket_pub_;
    ros::Publisher start_scoop_pub_;
    ros::Publisher navigation_goal_pub_;
    ros::Publisher navigation_pause_pub_;
    
    // ROS订阅者
    ros::Subscriber start_task_sub_;
    ros::Subscriber pause_task_sub_;
    ros::Subscriber end_task_sub_;
    ros::Subscriber work_device_completed_sub_;
    ros::Subscriber arm_raised_sub_;
    ros::Subscriber bucket_lowered_sub_;
    ros::Subscriber scoop_completed_sub_;
    ros::Subscriber navigation_planning_success_sub_;
    ros::Subscriber navigation_arrived_sub_;
    ros::Subscriber distance_to_goal_sub_;
    ros::Subscriber current_pose_sub_;
    
    // 服务端
    ros::ServiceServer task_service_;
    
    // 日志记录器
    std::unique_ptr<BT::StdCoutLogger> console_logger_;
    std::unique_ptr<BT::FileLogger2> file_logger_;
};

int main(int argc, char** argv)
{
    ros::init(argc, argv, "autonomous_loader_bt_node");
    ros::NodeHandle nh("~");  // 私有命名空间
    
    AutonomousLoaderBTNode node(nh);
    
    ROS_INFO("Autonomous loader robot behavior tree node started");
    
    ros::spin();
    
    return 0;
}
