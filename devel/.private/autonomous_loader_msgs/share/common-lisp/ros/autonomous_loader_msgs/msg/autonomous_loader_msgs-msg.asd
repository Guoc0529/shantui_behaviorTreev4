
(cl:in-package :asdf)

(defsystem "autonomous_loader_msgs-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils :geometry_msgs-msg
)
  :components ((:file "_package")
    (:file "ScoopPointRequest" :depends-on ("_package_ScoopPointRequest"))
    (:file "_package_ScoopPointRequest" :depends-on ("_package"))
    (:file "TaskCommand" :depends-on ("_package_TaskCommand"))
    (:file "_package_TaskCommand" :depends-on ("_package"))
    (:file "TaskProgress" :depends-on ("_package_TaskProgress"))
    (:file "_package_TaskProgress" :depends-on ("_package"))
  ))