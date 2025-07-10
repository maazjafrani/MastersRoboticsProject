
## Starting commands for task sheet 3:

1. source /devel/setup.bash

    roscore
    
2. ⁠source /devel/setup.bash

    roslaunch franka_ros_example frankX_service.launch robot_ip:=192.168.0.105

3. ⁠source /devel/setup.bash

    roslaunch realsense2_camera rs_camera.launch align_depth:=true

4. source /devel/setup.bash

    rqt_image_view

5. source /devel/setup.bash

    roslaunch panda_moveit_config move_group.launch

6. source /devel/setup.bash

    rosrun block_pick_place click_pixel_picker
    
7. source /devel/setup.bash

    rosrun block_pick_place pick_place



## Starting commands for task sheet 4:

1. source /devel/setup.bash

    roscore
    
2. ⁠source /devel/setup.bash

    roslaunch franka_ros_example frankX_service.launch robot_ip:=192.168.0.105

3. ⁠source /devel/setup.bash

    roslaunch realsense2_camera rs_camera.launch align_depth:=true

4. source /devel/setup.bash

    rqt_image_view

5. source /devel/setup.bash

    rosrun block_pick_place tasksheet4_pick_place


## Starting commands for task sheet 4 extra task: Task 4.3: Human-robot interaction:

1. source /devel/setup.bash

    roscore

2. ⁠source /devel/setup.bash

    roslaunch franka_ros_example frankX_service.launch robot_ip:=192.168.0.105

3. ⁠source /devel/setup.bash

    export PATH=$PATH:~/ffmpeg-7.0.2-amd64-static

    
    rosrun block_pick_place live_whisper_ros.py

4. source /devel/setup.bash

    rosrun block_pick_place column_place_node

5. source /devel/setup.bash

    rostopic echo /column_command


    


