
(cl:in-package :asdf)

(defsystem "franka_ros_example-srv"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "frankX_gripper" :depends-on ("_package_frankX_gripper"))
    (:file "_package_frankX_gripper" :depends-on ("_package"))
    (:file "frankX_joint" :depends-on ("_package_frankX_joint"))
    (:file "_package_frankX_joint" :depends-on ("_package"))
    (:file "frankX_move" :depends-on ("_package_frankX_move"))
    (:file "_package_frankX_move" :depends-on ("_package"))
  ))