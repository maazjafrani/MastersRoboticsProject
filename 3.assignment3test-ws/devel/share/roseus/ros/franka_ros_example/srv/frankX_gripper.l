;; Auto-generated. Do not edit!


(when (boundp 'franka_ros_example::frankX_gripper)
  (if (not (find-package "FRANKA_ROS_EXAMPLE"))
    (make-package "FRANKA_ROS_EXAMPLE"))
  (shadow 'frankX_gripper (find-package "FRANKA_ROS_EXAMPLE")))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPER")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPER"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPERREQUEST")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPERREQUEST"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPERRESPONSE")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_GRIPPERRESPONSE"))

(in-package "ROS")





(defclass franka_ros_example::frankX_gripperRequest
  :super ros::object
  :slots (_option _move_width _clamp_width _release_width ))

(defmethod franka_ros_example::frankX_gripperRequest
  (:init
   (&key
    ((:option __option) "")
    ((:move_width __move_width) 0.0)
    ((:clamp_width __clamp_width) 0.0)
    ((:release_width __release_width) 0.0)
    )
   (send-super :init)
   (setq _option (string __option))
   (setq _move_width (float __move_width))
   (setq _clamp_width (float __clamp_width))
   (setq _release_width (float __release_width))
   self)
  (:option
   (&optional __option)
   (if __option (setq _option __option)) _option)
  (:move_width
   (&optional __move_width)
   (if __move_width (setq _move_width __move_width)) _move_width)
  (:clamp_width
   (&optional __clamp_width)
   (if __clamp_width (setq _clamp_width __clamp_width)) _clamp_width)
  (:release_width
   (&optional __release_width)
   (if __release_width (setq _release_width __release_width)) _release_width)
  (:serialization-length
   ()
   (+
    ;; string _option
    4 (length _option)
    ;; float64 _move_width
    8
    ;; float64 _clamp_width
    8
    ;; float64 _release_width
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; string _option
       (write-long (length _option) s) (princ _option s)
     ;; float64 _move_width
       (sys::poke _move_width (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _clamp_width
       (sys::poke _clamp_width (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _release_width
       (sys::poke _release_width (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; string _option
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _option (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;; float64 _move_width
     (setq _move_width (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _clamp_width
     (setq _clamp_width (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _release_width
     (setq _release_width (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(defclass franka_ros_example::frankX_gripperResponse
  :super ros::object
  :slots ())

(defmethod franka_ros_example::frankX_gripperResponse
  (:init
   (&key
    )
   (send-super :init)
   self)
  (:serialization-length
   ()
   (+
    0
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;;
   self)
  )

(defclass franka_ros_example::frankX_gripper
  :super ros::object
  :slots ())

(setf (get franka_ros_example::frankX_gripper :md5sum-) "ebc639972a97cde98ab711cba0dc3b2d")
(setf (get franka_ros_example::frankX_gripper :datatype-) "franka_ros_example/frankX_gripper")
(setf (get franka_ros_example::frankX_gripper :request) franka_ros_example::frankX_gripperRequest)
(setf (get franka_ros_example::frankX_gripper :response) franka_ros_example::frankX_gripperResponse)

(defmethod franka_ros_example::frankX_gripperRequest
  (:response () (instance franka_ros_example::frankX_gripperResponse :init)))

(setf (get franka_ros_example::frankX_gripperRequest :md5sum-) "ebc639972a97cde98ab711cba0dc3b2d")
(setf (get franka_ros_example::frankX_gripperRequest :datatype-) "franka_ros_example/frankX_gripperRequest")
(setf (get franka_ros_example::frankX_gripperRequest :definition-)
      "string option
float64 move_width
float64 clamp_width
float64 release_width
---
")

(setf (get franka_ros_example::frankX_gripperResponse :md5sum-) "ebc639972a97cde98ab711cba0dc3b2d")
(setf (get franka_ros_example::frankX_gripperResponse :datatype-) "franka_ros_example/frankX_gripperResponse")
(setf (get franka_ros_example::frankX_gripperResponse :definition-)
      "string option
float64 move_width
float64 clamp_width
float64 release_width
---
")



(provide :franka_ros_example/frankX_gripper "ebc639972a97cde98ab711cba0dc3b2d")


