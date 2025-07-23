cmake_minimum_required(VERSION 3.0.2)
project(connect4)

## Compile as C++11
add_compile_options(-std=c++11)

## Find catkin macros and libraries
find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  message_generation
  cv_bridge
  image_transport
  franka_ros_example
)

## Find OpenCV
find_package(OpenCV REQUIRED)

## Add message and service files
add_message_files(
  FILES
  GameState.msg
  RobotCommand.msg
)

add_service_files(
  FILES
  SendRobotCommand.srv
)

## Generate message/service headers
generate_messages(
  DEPENDENCIES
  std_msgs
)

## Declare catkin package
catkin_package(
  CATKIN_DEPENDS roscpp std_msgs message_runtime cv_bridge image_transport franka_ros_example
)

## Include directories
include_directories(
  ${catkin_INCLUDE_DIRS}
  ${OpenCV_INCLUDE_DIRS}
)

## Declare executables and link libraries

add_executable(game_state_manager src/game_state_manager.cpp)
add_dependencies(game_state_manager ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(game_state_manager ${catkin_LIBRARIES})

add_executable(process_opponent_move src/process_opponent_move.cpp)
add_dependencies(process_opponent_move ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(process_opponent_move ${catkin_LIBRARIES})

add_executable(robot_command_node src/robot_command_node.cpp)
add_dependencies(robot_command_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(robot_command_node
  ${catkin_LIBRARIES}
)

# add_executable(circle_board_detector_full src/circle_board_detector_full.cpp)
# add_dependencies(circle_board_detector_full ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
# target_link_libraries(circle_board_detector_full ${catkin_LIBRARIES} ${OpenCV_LIBRARIES})

add_executable(board_detector src/board_detector.cpp)
add_dependencies(board_detector ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(board_detector ${catkin_LIBRARIES} ${OpenCV_LIBRARIES})

add_library(connect_four_game src/connect_four_game.cpp)
target_link_libraries(connect_four_game ${catkin_LIBRARIES})

add_executable(logic_node src/logic_node.cpp)
target_link_libraries(logic_node connect_four_game ${catkin_LIBRARIES})
add_dependencies(logic_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

add_executable(opponent_move_trigger_node src/opponent_move_trigger_node.cpp)
add_dependencies(opponent_move_trigger_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
target_link_libraries(opponent_move_trigger_node ${catkin_LIBRARIES})

# If you have a library:
# add_library(${PROJECT_NAME} src/${PROJECT_NAME}/connect4.cpp)
# add_dependencies(${PROJECT_NAME} ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
# target_link_libraries(${PROJECT_NAME} ${catkin_LIBRARIES})

## Optional install and test targets can be added here if needed.
