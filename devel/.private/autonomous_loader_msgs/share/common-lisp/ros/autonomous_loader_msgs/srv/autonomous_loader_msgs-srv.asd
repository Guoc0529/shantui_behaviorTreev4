
(cl:in-package :asdf)

(defsystem "autonomous_loader_msgs-srv"
  :depends-on (:roslisp-msg-protocol :roslisp-utils :geometry_msgs-msg
)
  :components ((:file "_package")
    (:file "spadingPose" :depends-on ("_package_spadingPose"))
    (:file "_package_spadingPose" :depends-on ("_package"))
  ))