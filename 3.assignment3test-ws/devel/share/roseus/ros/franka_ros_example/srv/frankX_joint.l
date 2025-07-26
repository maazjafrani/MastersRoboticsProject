;; Auto-generated. Do not edit!


(when (boundp 'franka_ros_example::frankX_joint)
  (if (not (find-package "FRANKA_ROS_EXAMPLE"))
    (make-package "FRANKA_ROS_EXAMPLE"))
  (shadow 'frankX_joint (find-package "FRANKA_ROS_EXAMPLE")))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINT")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINT"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINTREQUEST")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINTREQUEST"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINTRESPONSE")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_JOINTRESPONSE"))

(in-package "ROS")





(defclass franka_ros_example::frankX_jointRequest
  :super ros::object
  :slots (_q0 _q1 _q2 _q3 _q4 _q5 _q6 _speed ))

(defmethod franka_ros_example::frankX_jointRequest
  (:init
   (&key
    ((:q0 __q0) 0.0)
    ((:q1 __q1) 0.0)
    ((:q2 __q2) 0.0)
    ((:q3 __q3) 0.0)
    ((:q4 __q4) 0.0)
    ((:q5 __q5) 0.0)
    ((:q6 __q6) 0.0)
    ((:speed __speed) 0.0)
    )
   (send-super :init)
   (setq _q0 (float __q0))
   (setq _q1 (float __q1))
   (setq _q2 (float __q2))
   (setq _q3 (float __q3))
   (setq _q4 (float __q4))
   (setq _q5 (float __q5))
   (setq _q6 (float __q6))
   (setq _speed (float __speed))
   self)
  (:q0
   (&optional __q0)
   (if __q0 (setq _q0 __q0)) _q0)
  (:q1
   (&optional __q1)
   (if __q1 (setq _q1 __q1)) _q1)
  (:q2
   (&optional __q2)
   (if __q2 (setq _q2 __q2)) _q2)
  (:q3
   (&optional __q3)
   (if __q3 (setq _q3 __q3)) _q3)
  (:q4
   (&optional __q4)
   (if __q4 (setq _q4 __q4)) _q4)
  (:q5
   (&optional __q5)
   (if __q5 (setq _q5 __q5)) _q5)
  (:q6
   (&optional __q6)
   (if __q6 (setq _q6 __q6)) _q6)
  (:speed
   (&optional __speed)
   (if __speed (setq _speed __speed)) _speed)
  (:serialization-length
   ()
   (+
    ;; float64 _q0
    8
    ;; float64 _q1
    8
    ;; float64 _q2
    8
    ;; float64 _q3
    8
    ;; float64 _q4
    8
    ;; float64 _q5
    8
    ;; float64 _q6
    8
    ;; float64 _speed
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _q0
       (sys::poke _q0 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q1
       (sys::poke _q1 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q2
       (sys::poke _q2 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q3
       (sys::poke _q3 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q4
       (sys::poke _q4 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q5
       (sys::poke _q5 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _q6
       (sys::poke _q6 (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _speed
       (sys::poke _speed (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _q0
     (setq _q0 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q1
     (setq _q1 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q2
     (setq _q2 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q3
     (setq _q3 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q4
     (setq _q4 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q5
     (setq _q5 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _q6
     (setq _q6 (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _speed
     (setq _speed (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(defclass franka_ros_example::frankX_jointResponse
  :super ros::object
  :slots ())

(defmethod franka_ros_example::frankX_jointResponse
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

(defclass franka_ros_example::frankX_joint
  :super ros::object
  :slots ())

(setf (get franka_ros_example::frankX_joint :md5sum-) "313918b2b2e4734422771bbe48fbad86")
(setf (get franka_ros_example::frankX_joint :datatype-) "franka_ros_example/frankX_joint")
(setf (get franka_ros_example::frankX_joint :request) franka_ros_example::frankX_jointRequest)
(setf (get franka_ros_example::frankX_joint :response) franka_ros_example::frankX_jointResponse)

(defmethod franka_ros_example::frankX_jointRequest
  (:response () (instance franka_ros_example::frankX_jointResponse :init)))

(setf (get franka_ros_example::frankX_jointRequest :md5sum-) "313918b2b2e4734422771bbe48fbad86")
(setf (get franka_ros_example::frankX_jointRequest :datatype-) "franka_ros_example/frankX_jointRequest")
(setf (get franka_ros_example::frankX_jointRequest :definition-)
      "#request cartesian
float64 q0
float64 q1
float64 q2
float64 q3
float64 q4
float64 q5
float64 q6
float64 speed
---

")

(setf (get franka_ros_example::frankX_jointResponse :md5sum-) "313918b2b2e4734422771bbe48fbad86")
(setf (get franka_ros_example::frankX_jointResponse :datatype-) "franka_ros_example/frankX_jointResponse")
(setf (get franka_ros_example::frankX_jointResponse :definition-)
      "#request cartesian
float64 q0
float64 q1
float64 q2
float64 q3
float64 q4
float64 q5
float64 q6
float64 speed
---

")



(provide :franka_ros_example/frankX_joint "313918b2b2e4734422771bbe48fbad86")


