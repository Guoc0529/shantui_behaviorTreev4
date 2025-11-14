
(cl:in-package :asdf)

(defsystem "shuju-srv"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "cangdou" :depends-on ("_package_cangdou"))
    (:file "_package_cangdou" :depends-on ("_package"))
  ))