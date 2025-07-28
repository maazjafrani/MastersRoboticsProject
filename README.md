# connect4

A ROS-based project for playing Connect4 using a RealSense camera and a Franka Emika Panda robot arm.


## How to run


Follow these steps to launch all required nodes for the project:

1. Navigate to your catkin workspace:
   ```bash
   cd workspace/catkin_ws

2. Launch the RealSense camera node:
    ```bash
    roslaunch realsense2_camera rs_camera.launch align_depth:=true

3. Open the image viewer:
    ```bash
    rqt_image_view

4. Launch the Franka robot service (replace the IP if needed):
    ```bash
    roslaunch franka_ros_example frankX_service.launch robot_ip:=192.168.0.101

5. Build the workspace:
    ```bash
    catkin_make

5. Run the Connect4 nodes (each in a separate terminal):

    ```bash
    rosrun connect4 process_opponent_move
    ```bash
    rosrun connect4 board_detector
    ```bash
    rosrun connect4 robot_command_node
    ```bash
    rosrun connect4 logic_node
    ```bash
    rosrun connect4 game_state_manager



