;; Auto-generated. Do not edit!


(when (boundp 'franka_ros_example::frankX_move)
  (if (not (find-package "FRANKA_ROS_EXAMPLE"))
    (make-package "FRANKA_ROS_EXAMPLE"))
  (shadow 'frankX_move (find-package "FRANKA_ROS_EXAMPLE")))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVE")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVE"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVEREQUEST")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVEREQUEST"))
(unless (find-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVERESPONSE")
  (make-package "FRANKA_ROS_EXAMPLE::FRANKX_MOVERESPONSE"))

(in-package "ROS")





(defclass franka_ros_example::frankX_moveRequest
  :super ros::object
  :slots (_x _y _z _force_limit _speed _a _b _c _elbow ))

(defmethod franka_ros_example::frankX_moveRequest
  (:init
   (&key
    ((:x __x) 0.0)
    ((:y __y) 0.0)
    ((:z __z) 0.0)
    ((:force_limit __force_limit) 0.0)
    ((:speed __speed) 0.0)
    ((:a __a) 0.0)
    ((:b __b) 0.0)
    ((:c __c) 0.0)
    ((:elbow __elbow) 0.0)
    )
   (send-super :init)
   (setq _x (float __x))
   (setq _y (float __y))
   (setq _z (float __z))
   (setq _force_limit (float __force_limit))
   (setq _speed (float __speed))
   (setq _a (float __a))
   (setq _b (float __b))
   (setq _c (float __c))
   (setq _elbow (float __elbow))
   self)
  (:x
   (&optional __x)
   (if __x (setq _x __x)) _x)
  (:y
   (&optional __y)
   (if __y (setq _y __y)) _y)
  (:z
   (&optional __z)
   (if __z (setq _z __z)) _z)
  (:force_limit
   (&optional __force_limit)
   (if __force_limit (setq _force_limit __force_limit)) _force_limit)
  (:speed
   (&optional __speed)
   (if __speed (setq _speed __speed)) _speed)
  (:a
   (&optional __a)
   (if __a (setq _a __a)) _a)
  (:b
   (&optional __b)
   (if __b (setq _b __b)) _b)
  (:c
   (&optional __c)
   (if __c (setq _c __c)) _c)
  (:elbow
   (&optional __elbow)
   (if __elbow (setq _elbow __elbow)) _elbow)
  (:serialization-length
   ()
   (+
    ;; float64 _x
    8
    ;; float64 _y
    8
    ;; float64 _z
    8
    ;; float64 _force_limit
    8
    ;; float64 _speed
    8
    ;; float64 _a
    8
    ;; float64 _b
    8
    ;; float64 _c
    8
    ;; float64 _elbow
    8
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64 _x
       (sys::poke _x (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _y
       (sys::poke _y (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _z
       (sys::poke _z (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _force_limit
       (sys::poke _force_limit (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _speed
       (sys::poke _speed (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _a
       (sys::poke _a (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _b
       (sys::poke _b (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _c
       (sys::poke _c (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;; float64 _elbow
       (sys::poke _elbow (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64 _x
     (setq _x (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _y
     (setq _y (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _z
     (setq _z (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _force_limit
     (setq _force_limit (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _speed
     (setq _speed (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _a
     (setq _a (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _b
     (setq _b (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _c
     (setq _c (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;; float64 _elbow
     (setq _elbow (sys::peek buf ptr- :double)) (incf ptr- 8)
   ;;
   self)
  )

(defclass franka_ros_example::frankX_moveResponse
  :super ros::object
  :slots ())

(defmethod franka_ros_example::frankX_moveResponse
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

(defclass franka_ros_example::frankX_move
  :super ros::object
  :slots ())

(setf (get franka_ros_example::frankX_move :md5sum-) "5df86df9f794499a7c60eede886f3ad3")
(setf (get franka_ros_example::frankX_move :datatype-) "franka_ros_example/frankX_move")
(setf (get franka_ros_example::frankX_move :request) franka_ros_example::frankX_moveRequest)
(setf (get franka_ros_example::frankX_move :response) franka_ros_example::frankX_moveResponse)

(defmethod franka_ros_example::frankX_moveRequest
  (:response () (instance franka_ros_example::frankX_moveResponse :init)))

(setf (get franka_ros_example::frankX_moveRequest :md5sum-) "5df86df9f794499a7c60eede886f3ad3")
(setf (get franka_ros_example::frankX_moveRequest :datatype-) "franka_ros_example/frankX_moveRequest")
(setf (get franka_ros_example::frankX_moveRequest :definition-)
      "#request cartesian
float64 x
float64 y
float64 z
float64 force_limit
float64 speed
float64 a
float64 b
float64 c
float64 elbow
---

")

(setf (get franka_ros_example::frankX_moveResponse :md5sum-) "5df86df9f794499a7c60eede886f3ad3")
(setf (get franka_ros_example::frankX_moveResponse :datatype-) "franka_ros_example/frankX_moveResponse")
(setf (get franka_ros_example::frankX_moveResponse :definition-)
      "#request cartesian
float64 x
float64 y
float64 z
float64 force_limit
float64 speed
float64 a
float64 b
float64 c
float64 elbow
---

")



(provide :franka_ros_example/frankX_move "5df86df9f794499a7c60eede886f3ad3")


