# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "franka_core_msgs: 8 messages, 0 services")

set(MSG_I_FLAGS "-Ifranka_core_msgs:/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg;-Igeometry_msgs:/opt/ros/noetic/share/geometry_msgs/cmake/../msg;-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(franka_core_msgs_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" "franka_core_msgs/JointState"
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" "franka_core_msgs/Point:franka_core_msgs/CartesianPose:franka_core_msgs/Payload:franka_core_msgs/Frame"
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" "franka_core_msgs/CartesianPose"
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_custom_target(_franka_core_msgs_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_core_msgs" "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_cpp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
)

### Generating Services

### Generating Module File
_generate_module_cpp(franka_core_msgs
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(franka_core_msgs_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(franka_core_msgs_generate_messages franka_core_msgs_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_cpp _franka_core_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_core_msgs_gencpp)
add_dependencies(franka_core_msgs_gencpp franka_core_msgs_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_core_msgs_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_eus(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
)

### Generating Services

### Generating Module File
_generate_module_eus(franka_core_msgs
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(franka_core_msgs_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(franka_core_msgs_generate_messages franka_core_msgs_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_eus _franka_core_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_core_msgs_geneus)
add_dependencies(franka_core_msgs_geneus franka_core_msgs_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_core_msgs_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_lisp(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
)

### Generating Services

### Generating Module File
_generate_module_lisp(franka_core_msgs
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(franka_core_msgs_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(franka_core_msgs_generate_messages franka_core_msgs_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_lisp _franka_core_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_core_msgs_genlisp)
add_dependencies(franka_core_msgs_genlisp franka_core_msgs_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_core_msgs_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_nodejs(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
)

### Generating Services

### Generating Module File
_generate_module_nodejs(franka_core_msgs
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(franka_core_msgs_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(franka_core_msgs_generate_messages franka_core_msgs_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_nodejs _franka_core_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_core_msgs_gennodejs)
add_dependencies(franka_core_msgs_gennodejs franka_core_msgs_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_core_msgs_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg;/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg"
  "${MSG_I_FLAGS}"
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)
_generate_msg_py(franka_core_msgs
  "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
)

### Generating Services

### Generating Module File
_generate_module_py(franka_core_msgs
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(franka_core_msgs_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(franka_core_msgs_generate_messages franka_core_msgs_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointState.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/JointStateArray.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementCommand.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/MovementFeedback.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Point.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Payload.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/Frame.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/3.assignment3test-ws/src/franka_ros_interface/franka_core_msgs/msg/CartesianPose.msg" NAME_WE)
add_dependencies(franka_core_msgs_generate_messages_py _franka_core_msgs_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_core_msgs_genpy)
add_dependencies(franka_core_msgs_genpy franka_core_msgs_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_core_msgs_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_core_msgs
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET geometry_msgs_generate_messages_cpp)
  add_dependencies(franka_core_msgs_generate_messages_cpp geometry_msgs_generate_messages_cpp)
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(franka_core_msgs_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_core_msgs
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET geometry_msgs_generate_messages_eus)
  add_dependencies(franka_core_msgs_generate_messages_eus geometry_msgs_generate_messages_eus)
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(franka_core_msgs_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_core_msgs
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET geometry_msgs_generate_messages_lisp)
  add_dependencies(franka_core_msgs_generate_messages_lisp geometry_msgs_generate_messages_lisp)
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(franka_core_msgs_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_core_msgs
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET geometry_msgs_generate_messages_nodejs)
  add_dependencies(franka_core_msgs_generate_messages_nodejs geometry_msgs_generate_messages_nodejs)
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(franka_core_msgs_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_core_msgs
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET geometry_msgs_generate_messages_py)
  add_dependencies(franka_core_msgs_generate_messages_py geometry_msgs_generate_messages_py)
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(franka_core_msgs_generate_messages_py std_msgs_generate_messages_py)
endif()
