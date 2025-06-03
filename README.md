## Starting commands
1.⁠ ⁠source /devel/setup.bash

roscore

2.⁠ ⁠source /devel/setup.bash

roslaunch franka_gazebo panda_moveit.launch world:=$(rospack find franka_gazebo)/world/pickandplace.sdf controller:=joint_position_example_controller

3.⁠ ⁠source /devel/setup.bash

rosrun franka_ros_example frankX_service_sim

4.⁠ ⁠source /devel/setup.bash

rosrun block_pick_place detect_block_pickplace

5.⁠ ⁠source /devel/setup.bash

rosrun block_pick_place my_pick_block_node
