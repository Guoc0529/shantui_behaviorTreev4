# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "shuju: 0 messages, 1 services")

set(MSG_I_FLAGS "-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(shuju_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_custom_target(_shuju_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "shuju" "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages

### Generating Services
_generate_srv_cpp(shuju
  "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/shuju
)

### Generating Module File
_generate_module_cpp(shuju
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/shuju
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(shuju_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(shuju_generate_messages shuju_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_dependencies(shuju_generate_messages_cpp _shuju_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(shuju_gencpp)
add_dependencies(shuju_gencpp shuju_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS shuju_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages

### Generating Services
_generate_srv_eus(shuju
  "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/shuju
)

### Generating Module File
_generate_module_eus(shuju
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/shuju
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(shuju_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(shuju_generate_messages shuju_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_dependencies(shuju_generate_messages_eus _shuju_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(shuju_geneus)
add_dependencies(shuju_geneus shuju_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS shuju_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages

### Generating Services
_generate_srv_lisp(shuju
  "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/shuju
)

### Generating Module File
_generate_module_lisp(shuju
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/shuju
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(shuju_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(shuju_generate_messages shuju_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_dependencies(shuju_generate_messages_lisp _shuju_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(shuju_genlisp)
add_dependencies(shuju_genlisp shuju_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS shuju_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages

### Generating Services
_generate_srv_nodejs(shuju
  "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/shuju
)

### Generating Module File
_generate_module_nodejs(shuju
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/shuju
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(shuju_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(shuju_generate_messages shuju_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_dependencies(shuju_generate_messages_nodejs _shuju_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(shuju_gennodejs)
add_dependencies(shuju_gennodejs shuju_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS shuju_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages

### Generating Services
_generate_srv_py(shuju
  "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/shuju
)

### Generating Module File
_generate_module_py(shuju
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/shuju
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(shuju_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(shuju_generate_messages shuju_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/wh/shantui/behaviorTreev4_ws/src/shuju/srv/cangdou.srv" NAME_WE)
add_dependencies(shuju_generate_messages_py _shuju_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(shuju_genpy)
add_dependencies(shuju_genpy shuju_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS shuju_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/shuju)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/shuju
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(shuju_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/shuju)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/shuju
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(shuju_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/shuju)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/shuju
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(shuju_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/shuju)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/shuju
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(shuju_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/shuju)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/shuju\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/shuju
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(shuju_generate_messages_py std_msgs_generate_messages_py)
endif()
