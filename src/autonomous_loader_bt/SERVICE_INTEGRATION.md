# 铲料点服务集成说明

## 修改内容

### 1. 创建服务定义文件

**文件**: `src/autonomous_loader_msgs/srv/spadingPose.srv`

```srv
uint8 pileID
---
geometry_msgs/Pose pose_output
```

- **请求**: `pileID` - 料仓编号
- **响应**: `pose_output` - 铲料点的位置（geometry_msgs/Pose格式）

### 2. 更新CMakeLists.txt

**文件**: `src/autonomous_loader_msgs/CMakeLists.txt`

添加了服务文件的生成配置：
```cmake
add_service_files(
  FILES
  spadingPose.srv
)
```

### 3. 扩展ROSTopicManager

**文件**: `src/autonomous_loader_bt/include/autonomous_loader_bt/ros_topic_manager.h`

#### 新增内容：
1. 添加Service客户端：
   ```cpp
   ros::ServiceClient spading_pose_client_;
   ```

2. 添加requestScoopPoint方法：
   ```cpp
   bool requestScoopPoint(uint8_t pileID, geometry_msgs::PoseStamped& result)
   ```
   
   功能：
   - 调用 `/spadingPose` 服务
   - 传入 pileID（料仓编号）
   - 获取铲料点位置
   - 转换为 PoseStamped 格式并返回

### 4. 修改RequestScoopPoint节点

**文件**: `src/autonomous_loader_bt/src/loader_bt_nodes.cpp`

#### 新的实现逻辑：

```cpp
BT::NodeStatus RequestScoopPoint::tick()
{
    1. 获取当前任务的 bin_id 作为 pileID
    2. 调用 topic_manager.requestScoopPoint(pileID, scoop_point)
    3. 如果成功：
       - 将铲料点存储到 GlobalState
       - 返回 SUCCESS
    4. 如果失败：
       - 使用默认位置(0,0)
       - 返回 SUCCESS (以继续流程)
}
```

**关键改进：**
- 不再使用随机生成的位置
- 通过ROS Service获取真实铲料点
- 失败时使用(0,0)作为降级方案

---

## 工作流程

### 完整调用链

```
行为树执行 RequestScoopPoint 节点
         ↓
获取当前任务的 bin_id
         ↓
调用 topic_manager.requestScoopPoint()
         ↓
ROS Service客户端调用 /spadingPose 服务
         ↓
服务端(pile包)处理请求
   - 根据 pileID 计算铲料点
   - 返回 geometry_msgs/Pose
         ↓
客户端接收响应
         ↓
转换为 PoseStamped 格式
         ↓
存储到 GlobalState.scoop_point_
         ↓
行为树继续执行后续节点
```

### 服务调用示例

**服务名称**: `/spadingPose`

**请求格式**:
```cpp
uint8 pileID  // 例如: 1
```

**响应格式**:
```cpp
geometry_msgs/Pose {
    position: {x, y, z}
    orientation: {x, y, z, w}
}
```

**调用示例（Python）**:
```python
from std_srvs.srv import *
import rospy

rospy.wait_for_service('/spadingPose')
service = rospy.ServiceProxy('/spadingPose', SpadingPose)
response = service.call(pileID=1)
pose = response.pose_output
```

---

## 集成要求

### 1. 服务端必须实现

需要在pile包或其他模块中实现 `/spadingPose` 服务：

```cpp
// 服务端示例代码
bool spadingPoseCallback(autonomous_loader_msgs::spadingPose::Request& req,
                         autonomous_loader_msgs::spadingPose::Response& res)
{
    uint8_t pileID = req.pileID;
    
    // 根据 pileID 计算铲料点位置
    geometry_msgs::Pose scoop_pose;
    
    // TODO: 实现铲料点计算逻辑
    // 例如：
    // scoop_pose.position.x = calculate_x(pileID);
    // scoop_pose.position.y = calculate_y(pileID);
    
    res.pose_output = scoop_pose;
    
    return true;
}

// 注册服务
ros::ServiceServer service = nh.advertiseService("/spadingPose", spadingPoseCallback);
```

### 2. 编译步骤

```bash
# 1. 编译消息包
cd /home/guo/shantui/behaviorTreev4_ws
catkin build autonomous_loader_msgs

# 2. 编译行为树包
catkin build autonomous_loader_bt

# 3. Source环境
source devel/setup.bash
```

### 3. 测试

**测试服务调用**:
```bash
# 启动服务端（pile包）
rosrun pile your_node

# 测试服务调用
rosservice call /spadingPose "pileID: 1"
```

**测试完整流程**:
```bash
# 1. 启动行为树节点
roslaunch autonomous_loader_bt autonomous_loader_bt.launch

# 2. 发送任务
rostopic pub /scheduler/start_task autonomous_loader_msgs/TaskCommand "
task_id: 1
bin_id: 1
hopper_id: 1
task_type: 'scoop'"

# 3. 观察日志
# 应该看到：成功获取铲料点位置
```

---

## 故障排除

### 问题1: Service not available

**症状**:
```
ERROR: Service [/spadingPose] not available
```

**解决方案**:
- 确保pile包的服务端已启动
- 检查服务名称是否正确

### 问题2: Service调用超时

**症状**:
```
ROS_ERROR: 获取铲料点失败: pileID=1
```

**解决方案**:
- 检查网络连接
- 确认服务端正常响应
- 系统会自动使用(0,0)作为降级方案

### 问题3: 消息类型不匹配

**症状**:
```
undefined reference to 'autonomous_loader_msgs::spadingPose'
```

**解决方案**:
```bash
# 重新编译消息包
catkin build autonomous_loader_msgs
source devel/setup.bash
```

---

## 修改总结

### 文件清单

1. ✅ `src/autonomous_loader_msgs/srv/spadingPose.srv` - 新建
2. ✅ `src/autonomous_loader_msgs/CMakeLists.txt` - 修改
3. ✅ `src/autonomous_loader_bt/include/autonomous_loader_bt/ros_topic_manager.h` - 修改
4. ✅ `src/autonomous_loader_bt/src/loader_bt_nodes.cpp` - 修改

### 关键特性

- ✅ 通过ROS Service获取真实铲料点
- ✅ 失败时有降级方案（使用0,0）
- ✅ 使用料仓ID作为pileID
- ✅ 完全集成到现有行为树流程
- ✅ 线程安全（通过单例模式）

---

## 下一步

1. **实现服务端** - 在pile包中实现 `/spadingPose` 服务
2. **测试集成** - 验证服务调用是否正常
3. **优化错误处理** - 根据实际使用情况调整失败处理逻辑
4. **性能优化** - 如果需要，可以添加缓存机制

