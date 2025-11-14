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

        // Wire action feedback to GlobalState
        topic_manager.setDistanceUpdateCallback([](double dist){
            auto& st = autonomous_loader_bt::GlobalState::getInstance();
            st.setDistanceToGoal(dist);
        });
        topic_manager.setPlanningActiveCallback([](bool active){
            auto& st = autonomous_loader_bt::GlobalState::getInstance();
            st.setNavigationPlanningSuccess(active);
        });
        topic_manager.setArrivalCallback([](bool arrived){
            auto& st = autonomous_loader_bt::GlobalState::getInstance();
            st.setNavigationArrived(arrived);
        });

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
        auto exists = [](const std::string& p){ return !p.empty() && access(p.c_str(), F_OK) == 0; };

        // 0) 允许通过参数覆盖（便于部署/测试）
        std::string param_path;
        if (nh_.getParam("package_root", param_path) && exists(param_path)) {
            ROS_WARN("[PATH] Using param(~package_root): %s", param_path.c_str());
            return param_path;
        }

        // 1) 编译期注入路径
        {
            std::string macro_path = XSTR(AUTONOMOUS_LOADER_BT_PATH);
            if (!macro_path.empty() && macro_path != "AUTONOMOUS_LOADER_BT_PATH" && exists(macro_path)) {
                return macro_path;
            }
        }

        // 2) rospack 查询
        {
            std::string rospack_path = ros::package::getPath("autonomous_loader_bt");
            if (exists(rospack_path)) {
                ROS_WARN("[PATH] Using ros::package::getPath(): %s", rospack_path.c_str());
                return rospack_path;
            }
        }

        // 3) 从可执行程序路径向上搜索包含 trees/ 与 config/ 的目录
        {
            char exe_buf[4096] = {0};
            ssize_t n = readlink("/proc/self/exe", exe_buf, sizeof(exe_buf)-1);
            if (n > 0) {
                std::string exe_path(exe_buf);
                // 去掉文件名，向上爬若干层
                auto dir = exe_path.substr(0, exe_path.find_last_of('/'));
                for (int i = 0; i < 8 && !dir.empty(); ++i) {
                    std::string candidate = dir;
                    // 首选典型源码路径
                    if (exists(candidate + "/src/autonomous_loader_bt")) {
                        ROS_WARN("[PATH] Fallback to discovered src path: %s", (candidate + "/src/autonomous_loader_bt").c_str());
                        return candidate + "/src/autonomous_loader_bt";
                    }
                    // 其次查找包含 trees/ 与 config/
                    if (exists(candidate + "/trees") && exists(candidate + "/config")) {
                        ROS_WARN("[PATH] Fallback to discovered package-like path: %s", candidate.c_str());
                        return candidate;
                    }
                    // 向上一级
                    auto pos = dir.find_last_of('/');
                    if (pos == std::string::npos) break;
                    dir = dir.substr(0, pos);
                }
            }
        }

        // 4) 最后尝试 CWD/src/autonomous_loader_bt 或 CWD
        {
            char cwd[4096] = {0};
            if (getcwd(cwd, sizeof(cwd))) {
                std::string guess = std::string(cwd) + "/src/autonomous_loader_bt";
                if (exists(guess)) {
                    ROS_WARN("[PATH] Fallback to CWD/src path: %s", guess.c_str());
                    return guess;
                }
                ROS_WARN("[PATH] Fallback to CWD: %s", cwd);
                return std::string(cwd);
            }
        }

        // 理论不应到此，仍返回当前目录
        ROS_ERROR("[PATH] Unable to resolve package path; using '.'");
        return std::string(".");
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
        // Deprecated (parameter protocol in use):
        // work_device_completed_sub_ = nh_.subscribe("work_device/task_completed", 10, 
        //                                           &AutonomousLoaderBTNode::workDeviceCompletedCallback, this);
        // Deprecated subscriptions (replaced by parameter protocol and /move_base action)
        // arm_raised_sub_ = nh_.subscribe("work_device/arm_raised", 10, &AutonomousLoaderBTNode::armRaisedCallback, this);
        // bucket_lowered_sub_ = nh_.subscribe("work_device/bucket_lowered", 10, &AutonomousLoaderBTNode::bucketLoweredCallback, this);
        // scoop_completed_sub_ = nh_.subscribe("scoop/scoop_completed", 10, &AutonomousLoaderBTNode::scoopCompletedCallback, this);
        // navigation_planning_success_sub_ = nh_.subscribe("navigation/planning_success", 10, &AutonomousLoaderBTNode::navigationPlanningSuccessCallback, this);
        // navigation_arrived_sub_ = nh_.subscribe("navigation/arrived", 10, &AutonomousLoaderBTNode::navigationArrivedCallback, this);
        // distance_to_goal_sub_ = nh_.subscribe("navigation/distance_to_goal", 10, &AutonomousLoaderBTNode::distanceToGoalCallback, this);
        // current_pose_sub_ = nh_.subscribe("navigation/current_pose", 10, &AutonomousLoaderBTNode::currentPoseCallback, this);
        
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

        // Set initial ArmBucketState=2 per spec
        nh_.setParam("ArmBucketState", 2);
        ROS_INFO("Set param ArmBucketState=2 (prepare raise arm)");
        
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
