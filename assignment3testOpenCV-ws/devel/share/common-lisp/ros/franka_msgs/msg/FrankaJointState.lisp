; Auto-generated. Do not edit!


(cl:in-package franka_msgs-msg)


;//! \htmlinclude FrankaJointState.msg.html

(cl:defclass <FrankaJointState> (roslisp-msg-protocol:ros-message)
  ((q
    :reader q
    :initarg :q
    :type (cl:vector cl:float)
   :initform (cl:make-array 7 :element-type 'cl:float :initial-element 0.0)))
)

(cl:defclass FrankaJointState (<FrankaJointState>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <FrankaJointState>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'FrankaJointState)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name franka_msgs-msg:<FrankaJointState> is deprecated: use franka_msgs-msg:FrankaJointState instead.")))

(cl:ensure-generic-function 'q-val :lambda-list '(m))
(cl:defmethod q-val ((m <FrankaJointState>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader franka_msgs-msg:q-val is deprecated.  Use franka_msgs-msg:q instead.")
  (q m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <FrankaJointState>) ostream)
  "Serializes a message object of type '<FrankaJointState>"
  (cl:map cl:nil #'(cl:lambda (ele) (cl:let ((bits (roslisp-utils:encode-double-float-bits ele)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream)))
   (cl:slot-value msg 'q))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <FrankaJointState>) istream)
  "Deserializes a message object of type '<FrankaJointState>"
  (cl:setf (cl:slot-value msg 'q) (cl:make-array 7))
  (cl:let ((vals (cl:slot-value msg 'q)))
    (cl:dotimes (i 7)
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:aref vals i) (roslisp-utils:decode-double-float-bits bits)))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<FrankaJointState>)))
  "Returns string type for a message object of type '<FrankaJointState>"
  "franka_msgs/FrankaJointState")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'FrankaJointState)))
  "Returns string type for a message object of type 'FrankaJointState"
  "franka_msgs/FrankaJointState")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<FrankaJointState>)))
  "Returns md5sum for a message object of type '<FrankaJointState>"
  "27832f8e222887367499768ccebb684d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'FrankaJointState)))
  "Returns md5sum for a message object of type 'FrankaJointState"
  "27832f8e222887367499768ccebb684d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<FrankaJointState>)))
  "Returns full string definition for message of type '<FrankaJointState>"
  (cl:format cl:nil "float64[7] q~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'FrankaJointState)))
  "Returns full string definition for message of type 'FrankaJointState"
  (cl:format cl:nil "float64[7] q~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <FrankaJointState>))
  (cl:+ 0
     0 (cl:reduce #'cl:+ (cl:slot-value msg 'q) :key #'(cl:lambda (ele) (cl:declare (cl:ignorable ele)) (cl:+ 8)))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <FrankaJointState>))
  "Converts a ROS message object to a list"
  (cl:list 'FrankaJointState
    (cl:cons ':q (q msg))
))
