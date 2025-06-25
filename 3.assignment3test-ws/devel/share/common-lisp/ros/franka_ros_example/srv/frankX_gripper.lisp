; Auto-generated. Do not edit!


(cl:in-package franka_ros_example-srv)


;//! \htmlinclude frankX_gripper-request.msg.html

(cl:defclass <frankX_gripper-request> (roslisp-msg-protocol:ros-message)
  ((option
    :reader option
    :initarg :option
    :type cl:string
    :initform "")
   (move_width
    :reader move_width
    :initarg :move_width
    :type cl:float
    :initform 0.0)
   (clamp_width
    :reader clamp_width
    :initarg :clamp_width
    :type cl:float
    :initform 0.0)
   (release_width
    :reader release_width
    :initarg :release_width
    :type cl:float
    :initform 0.0))
)

(cl:defclass frankX_gripper-request (<frankX_gripper-request>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <frankX_gripper-request>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'frankX_gripper-request)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name franka_ros_example-srv:<frankX_gripper-request> is deprecated: use franka_ros_example-srv:frankX_gripper-request instead.")))

(cl:ensure-generic-function 'option-val :lambda-list '(m))
(cl:defmethod option-val ((m <frankX_gripper-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader franka_ros_example-srv:option-val is deprecated.  Use franka_ros_example-srv:option instead.")
  (option m))

(cl:ensure-generic-function 'move_width-val :lambda-list '(m))
(cl:defmethod move_width-val ((m <frankX_gripper-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader franka_ros_example-srv:move_width-val is deprecated.  Use franka_ros_example-srv:move_width instead.")
  (move_width m))

(cl:ensure-generic-function 'clamp_width-val :lambda-list '(m))
(cl:defmethod clamp_width-val ((m <frankX_gripper-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader franka_ros_example-srv:clamp_width-val is deprecated.  Use franka_ros_example-srv:clamp_width instead.")
  (clamp_width m))

(cl:ensure-generic-function 'release_width-val :lambda-list '(m))
(cl:defmethod release_width-val ((m <frankX_gripper-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader franka_ros_example-srv:release_width-val is deprecated.  Use franka_ros_example-srv:release_width instead.")
  (release_width m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <frankX_gripper-request>) ostream)
  "Serializes a message object of type '<frankX_gripper-request>"
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'option))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'option))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'move_width))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'clamp_width))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-double-float-bits (cl:slot-value msg 'release_width))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 32) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 40) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 48) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 56) bits) ostream))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <frankX_gripper-request>) istream)
  "Deserializes a message object of type '<frankX_gripper-request>"
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'option) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'option) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'move_width) (roslisp-utils:decode-double-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'clamp_width) (roslisp-utils:decode-double-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 32) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 40) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 48) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 56) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'release_width) (roslisp-utils:decode-double-float-bits bits)))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<frankX_gripper-request>)))
  "Returns string type for a service object of type '<frankX_gripper-request>"
  "franka_ros_example/frankX_gripperRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'frankX_gripper-request)))
  "Returns string type for a service object of type 'frankX_gripper-request"
  "franka_ros_example/frankX_gripperRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<frankX_gripper-request>)))
  "Returns md5sum for a message object of type '<frankX_gripper-request>"
  "ebc639972a97cde98ab711cba0dc3b2d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'frankX_gripper-request)))
  "Returns md5sum for a message object of type 'frankX_gripper-request"
  "ebc639972a97cde98ab711cba0dc3b2d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<frankX_gripper-request>)))
  "Returns full string definition for message of type '<frankX_gripper-request>"
  (cl:format cl:nil "string option~%float64 move_width~%float64 clamp_width~%float64 release_width~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'frankX_gripper-request)))
  "Returns full string definition for message of type 'frankX_gripper-request"
  (cl:format cl:nil "string option~%float64 move_width~%float64 clamp_width~%float64 release_width~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <frankX_gripper-request>))
  (cl:+ 0
     4 (cl:length (cl:slot-value msg 'option))
     8
     8
     8
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <frankX_gripper-request>))
  "Converts a ROS message object to a list"
  (cl:list 'frankX_gripper-request
    (cl:cons ':option (option msg))
    (cl:cons ':move_width (move_width msg))
    (cl:cons ':clamp_width (clamp_width msg))
    (cl:cons ':release_width (release_width msg))
))
;//! \htmlinclude frankX_gripper-response.msg.html

(cl:defclass <frankX_gripper-response> (roslisp-msg-protocol:ros-message)
  ()
)

(cl:defclass frankX_gripper-response (<frankX_gripper-response>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <frankX_gripper-response>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'frankX_gripper-response)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name franka_ros_example-srv:<frankX_gripper-response> is deprecated: use franka_ros_example-srv:frankX_gripper-response instead.")))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <frankX_gripper-response>) ostream)
  "Serializes a message object of type '<frankX_gripper-response>"
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <frankX_gripper-response>) istream)
  "Deserializes a message object of type '<frankX_gripper-response>"
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<frankX_gripper-response>)))
  "Returns string type for a service object of type '<frankX_gripper-response>"
  "franka_ros_example/frankX_gripperResponse")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'frankX_gripper-response)))
  "Returns string type for a service object of type 'frankX_gripper-response"
  "franka_ros_example/frankX_gripperResponse")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<frankX_gripper-response>)))
  "Returns md5sum for a message object of type '<frankX_gripper-response>"
  "ebc639972a97cde98ab711cba0dc3b2d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'frankX_gripper-response)))
  "Returns md5sum for a message object of type 'frankX_gripper-response"
  "ebc639972a97cde98ab711cba0dc3b2d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<frankX_gripper-response>)))
  "Returns full string definition for message of type '<frankX_gripper-response>"
  (cl:format cl:nil "~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'frankX_gripper-response)))
  "Returns full string definition for message of type 'frankX_gripper-response"
  (cl:format cl:nil "~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <frankX_gripper-response>))
  (cl:+ 0
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <frankX_gripper-response>))
  "Converts a ROS message object to a list"
  (cl:list 'frankX_gripper-response
))
(cl:defmethod roslisp-msg-protocol:service-request-type ((msg (cl:eql 'frankX_gripper)))
  'frankX_gripper-request)
(cl:defmethod roslisp-msg-protocol:service-response-type ((msg (cl:eql 'frankX_gripper)))
  'frankX_gripper-response)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'frankX_gripper)))
  "Returns string type for a service object of type '<frankX_gripper>"
  "franka_ros_example/frankX_gripper")