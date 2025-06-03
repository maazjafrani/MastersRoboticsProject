# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "franka_ros_example: 0 messages, 3 services")

set(MSG_I_FLAGS "-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(franka_ros_example_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_custom_target(_franka_ros_example_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_ros_example" "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_custom_target(_franka_ros_example_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_ros_example" "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" ""
)

get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_custom_target(_franka_ros_example_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "franka_ros_example" "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" ""
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages

### Generating Services
_generate_srv_cpp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example
)
_generate_srv_cpp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example
)
_generate_srv_cpp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example
)

### Generating Module File
_generate_module_cpp(franka_ros_example
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(franka_ros_example_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(franka_ros_example_generate_messages franka_ros_example_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_cpp _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_cpp _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_cpp _franka_ros_example_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_ros_example_gencpp)
add_dependencies(franka_ros_example_gencpp franka_ros_example_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_ros_example_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages

### Generating Services
_generate_srv_eus(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example
)
_generate_srv_eus(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example
)
_generate_srv_eus(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example
)

### Generating Module File
_generate_module_eus(franka_ros_example
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(franka_ros_example_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(franka_ros_example_generate_messages franka_ros_example_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_eus _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_eus _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_eus _franka_ros_example_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_ros_example_geneus)
add_dependencies(franka_ros_example_geneus franka_ros_example_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_ros_example_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages

### Generating Services
_generate_srv_lisp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example
)
_generate_srv_lisp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example
)
_generate_srv_lisp(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example
)

### Generating Module File
_generate_module_lisp(franka_ros_example
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(franka_ros_example_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(franka_ros_example_generate_messages franka_ros_example_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_lisp _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_lisp _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_lisp _franka_ros_example_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_ros_example_genlisp)
add_dependencies(franka_ros_example_genlisp franka_ros_example_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_ros_example_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages

### Generating Services
_generate_srv_nodejs(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example
)
_generate_srv_nodejs(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example
)
_generate_srv_nodejs(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example
)

### Generating Module File
_generate_module_nodejs(franka_ros_example
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(franka_ros_example_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(franka_ros_example_generate_messages franka_ros_example_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_nodejs _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_nodejs _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_nodejs _franka_ros_example_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_ros_example_gennodejs)
add_dependencies(franka_ros_example_gennodejs franka_ros_example_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_ros_example_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages

### Generating Services
_generate_srv_py(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example
)
_generate_srv_py(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example
)
_generate_srv_py(franka_ros_example
  "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv"
  "${MSG_I_FLAGS}"
  ""
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example
)

### Generating Module File
_generate_module_py(franka_ros_example
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(franka_ros_example_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(franka_ros_example_generate_messages franka_ros_example_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_move.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_py _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_gripper.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_py _franka_ros_example_generate_messages_check_deps_${_filename})
get_filename_component(_filename "/home/maazjafrani/practice_folder/2.assignment3test-ws/src/franka_ros_interface/franka_ros_example/srv/frankX_joint.srv" NAME_WE)
add_dependencies(franka_ros_example_generate_messages_py _franka_ros_example_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(franka_ros_example_genpy)
add_dependencies(franka_ros_example_genpy franka_ros_example_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS franka_ros_example_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/franka_ros_example
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(franka_ros_example_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/franka_ros_example
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(franka_ros_example_generate_messages_eus std_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/franka_ros_example
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(franka_ros_example_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/franka_ros_example
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(franka_ros_example_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/franka_ros_example
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(franka_ros_example_generate_messages_py std_msgs_generate_messages_py)
endif()
