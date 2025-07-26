;; Auto-generated. Do not edit!


(when (boundp 'franka_msgs::FrankaJointState)
  (if (not (find-package "FRANKA_MSGS"))
    (make-package "FRANKA_MSGS"))
  (shadow 'FrankaJointState (find-package "FRANKA_MSGS")))
(unless (find-package "FRANKA_MSGS::FRANKAJOINTSTATE")
  (make-package "FRANKA_MSGS::FRANKAJOINTSTATE"))

(in-package "ROS")
;;//! \htmlinclude FrankaJointState.msg.html


(defclass franka_msgs::FrankaJointState
  :super ros::object
  :slots (_q ))

(defmethod franka_msgs::FrankaJointState
  (:init
   (&key
    ((:q __q) (make-array 7 :initial-element 0.0 :element-type :float))
    )
   (send-super :init)
   (setq _q __q)
   self)
  (:q
   (&optional __q)
   (if __q (setq _q __q)) _q)
  (:serialization-length
   ()
   (+
    ;; float64[7] _q
    (* 8    7)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float64[7] _q
     (dotimes (i 7)
       (sys::poke (elt _q i) (send s :buffer) (send s :count) :double) (incf (stream-count s) 8)
       )
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float64[7] _q
   (dotimes (i (length _q))
     (setf (elt _q i) (sys::peek buf ptr- :double)) (incf ptr- 8)
     )
   ;;
   self)
  )

(setf (get franka_msgs::FrankaJointState :md5sum-) "27832f8e222887367499768ccebb684d")
(setf (get franka_msgs::FrankaJointState :datatype-) "franka_msgs/FrankaJointState")
(setf (get franka_msgs::FrankaJointState :definition-)
      "float64[7] q
")



(provide :franka_msgs/FrankaJointState "27832f8e222887367499768ccebb684d")


