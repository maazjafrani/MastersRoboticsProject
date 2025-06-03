## Starting commands
1.⁠ ⁠source /devel/setup.bash

roscore

2.⁠ ⁠source /devel/setup.bash

roslaunch franka_control franka_control.launch robot_ip:=<ROBOT_IP> load_gripper:=true

3.⁠ ⁠source /devel/setup.bash

rosrun franka_ros_example frankX_service_sim

4.⁠ ⁠source /devel/setup.bash

rosrun block_pick_place block_detector

5.⁠ ⁠source /devel/setup.bash

rosrun block_pick_place pick_place
