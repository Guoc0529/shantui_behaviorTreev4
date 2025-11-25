# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "autonomous_loader_msgs: 10 messages, 1 services")

set(MSG_I_FLAGS "-Iautonomous_loader_msgs:/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg;-Iautonomous_loader_msgs:/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg;-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg;-Igeometry_msgs:/opt/ros/noetic/share/geometry_msgs/cmake/../msg;-Iactionlib_msgs:/opt/ros/noetic/share/actionlib_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(autonomous_loader_msgs_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" ""
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" "geometry_msgs/Quaternion:geometry_msgs/Pose:geometry_msgs/Point:std_msgs/Header:geometry_msgs/PoseStamped"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" ""
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" "geometry_msgs/Quaternion:autonomous_loader_msgs/NavigateActionResult:autonomous_loader_msgs/NavigateActionGoal:autonomous_loader_msgs/NavigateActionFeedback:autonomous_loader_msgs/NavigateResult:autonomous_loader_msgs/NavigateGoal:geometry_msgs/Pose:geometry_msgs/Point:autonomous_loader_msgs/NavigateFeedback:actionlib_msgs/GoalID:std_msgs/Header:actionlib_msgs/GoalStatus:geometry_msgs/PoseStamped"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" "geometry_msgs/Quaternion:autonomous_loader_msgs/NavigateGoal:geometry_msgs/Pose:geometry_msgs/Point:actionlib_msgs/GoalID:std_msgs/Header:geometry_msgs/PoseStamped"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" "std_msgs/Header:actionlib_msgs/GoalStatus:autonomous_loader_msgs/NavigateResult:actionlib_msgs/GoalID"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" "std_msgs/Header:actionlib_msgs/GoalStatus:autonomous_loader_msgs/NavigateFeedback:actionlib_msgs/GoalID"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" "geometry_msgs/Quaternion:geometry_msgs/Pose:geometry_msgs/Point:std_msgs/Header:geometry_msgs/PoseStamped"
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" ""
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" ""
)

get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_custom_target(_autonomous_loader_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "autonomous_loader_msgs" "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" "geometry_msgs/Quaternion:geometry_msgs/Pose:geometry_msgs/Point"
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Services
_generate_srv_cpp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Module File
_generate_module_cpp(autonomous_loader_msgs
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(autonomous_loader_msgs_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(autonomous_loader_msgs_generate_messages autonomous_loader_msgs_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_cpp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(autonomous_loader_msgs_gencpp)
add_dependencies(autonomous_loader_msgs_gencpp autonomous_loader_msgs_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS autonomous_loader_msgs_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Services
_generate_srv_eus(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Module File
_generate_module_eus(autonomous_loader_msgs
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(autonomous_loader_msgs_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(autonomous_loader_msgs_generate_messages autonomous_loader_msgs_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_eus _autonomous_loader_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(autonomous_loader_msgs_geneus)
add_dependencies(autonomous_loader_msgs_geneus autonomous_loader_msgs_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS autonomous_loader_msgs_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Services
_generate_srv_lisp(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Module File
_generate_module_lisp(autonomous_loader_msgs
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(autonomous_loader_msgs_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(autonomous_loader_msgs_generate_messages autonomous_loader_msgs_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_lisp _autonomous_loader_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(autonomous_loader_msgs_genlisp)
add_dependencies(autonomous_loader_msgs_genlisp autonomous_loader_msgs_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS autonomous_loader_msgs_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Services
_generate_srv_nodejs(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Module File
_generate_module_nodejs(autonomous_loader_msgs
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(autonomous_loader_msgs_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(autonomous_loader_msgs_generate_messages autonomous_loader_msgs_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_nodejs _autonomous_loader_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(autonomous_loader_msgs_gennodejs)
add_dependencies(autonomous_loader_msgs_gennodejs autonomous_loader_msgs_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS autonomous_loader_msgs_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalStatus.msg;/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg;/opt/ros/noetic/share/actionlib_msgs/cmake/../msg/GoalID.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/PoseStamped.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)
_generate_msg_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Services
_generate_srv_py(autonomous_loader_msgs
  "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
)

### Generating Module File
_generate_module_py(autonomous_loader_msgs
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(autonomous_loader_msgs_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(autonomous_loader_msgs_generate_messages autonomous_loader_msgs_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskCommand.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/ScoopPointRequest.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/msg/TaskProgress.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateAction.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateActionFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateGoal.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateResult.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/devel/.private/autonomous_loader_msgs/share/autonomous_loader_msgs/msg/NavigateFeedback.msg" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/autonomous_loader_msgs/srv/spadingPose.srv" NAME_WE)
add_dependencies(autonomous_loader_msgs_generate_messages_py _autonomous_loader_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(autonomous_loader_msgs_genpy)
add_dependencies(autonomous_loader_msgs_genpy autonomous_loader_msgs_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS autonomous_loader_msgs_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/autonomous_loader_msgs
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(autonomous_loader_msgs_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()
if(TARGET geometry_msgs_generate_messages_cpp)
  add_dependencies(autonomous_loader_msgs_generate_messages_cpp geometry_msgs_generate_messages_cpp)
endif()
if(TARGET actionlib_msgs_generate_messages_cpp)
  add_dependencies(autonomous_loader_msgs_generate_messages_cpp actionlib_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/autonomous_loader_msgs
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(autonomous_loader_msgs_generate_messages_eus std_msgs_generate_messages_eus)
endif()
if(TARGET geometry_msgs_generate_messages_eus)
  add_dependencies(autonomous_loader_msgs_generate_messages_eus geometry_msgs_generate_messages_eus)
endif()
if(TARGET actionlib_msgs_generate_messages_eus)
  add_dependencies(autonomous_loader_msgs_generate_messages_eus actionlib_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/autonomous_loader_msgs
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(autonomous_loader_msgs_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()
if(TARGET geometry_msgs_generate_messages_lisp)
  add_dependencies(autonomous_loader_msgs_generate_messages_lisp geometry_msgs_generate_messages_lisp)
endif()
if(TARGET actionlib_msgs_generate_messages_lisp)
  add_dependencies(autonomous_loader_msgs_generate_messages_lisp actionlib_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/autonomous_loader_msgs
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(autonomous_loader_msgs_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()
if(TARGET geometry_msgs_generate_messages_nodejs)
  add_dependencies(autonomous_loader_msgs_generate_messages_nodejs geometry_msgs_generate_messages_nodejs)
endif()
if(TARGET actionlib_msgs_generate_messages_nodejs)
  add_dependencies(autonomous_loader_msgs_generate_messages_nodejs actionlib_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/autonomous_loader_msgs
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(autonomous_loader_msgs_generate_messages_py std_msgs_generate_messages_py)
endif()
if(TARGET geometry_msgs_generate_messages_py)
  add_dependencies(autonomous_loader_msgs_generate_messages_py geometry_msgs_generate_messages_py)
endif()
if(TARGET actionlib_msgs_generate_messages_py)
  add_dependencies(autonomous_loader_msgs_generate_messages_py actionlib_msgs_generate_messages_py)
endif()
