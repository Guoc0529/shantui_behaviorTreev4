;; Auto-generated. Do not edit!


(when (boundp 'shuju::cangdou)
  (if (not (find-package "SHUJU"))
    (make-package "SHUJU"))
  (shadow 'cangdou (find-package "SHUJU")))
(unless (find-package "SHUJU::CANGDOU")
  (make-package "SHUJU::CANGDOU"))
(unless (find-package "SHUJU::CANGDOUREQUEST")
  (make-package "SHUJU::CANGDOUREQUEST"))
(unless (find-package "SHUJU::CANGDOURESPONSE")
  (make-package "SHUJU::CANGDOURESPONSE"))

(in-package "ROS")





(defclass shuju::cangdouRequest
  :super ros::object
  :slots (_taskID _cang _dou ))

(defmethod shuju::cangdouRequest
  (:init
   (&key
    ((:taskID __taskID) 0)
    ((:cang __cang) 0)
    ((:dou __dou) 0)
    )
   (send-super :init)
   (setq _taskID (round __taskID))
   (setq _cang (round __cang))
   (setq _dou (round __dou))
   self)
  (:taskID
   (&optional __taskID)
   (if __taskID (setq _taskID __taskID)) _taskID)
  (:cang
   (&optional __cang)
   (if __cang (setq _cang __cang)) _cang)
  (:dou
   (&optional __dou)
   (if __dou (setq _dou __dou)) _dou)
  (:serialization-length
   ()
   (+
    ;; int8 _taskID
    1
    ;; int8 _cang
    1
    ;; int8 _dou
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int8 _taskID
       (write-byte _taskID s)
     ;; int8 _cang
       (write-byte _cang s)
     ;; int8 _dou
       (write-byte _dou s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int8 _taskID
     (setq _taskID (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _taskID 127) (setq _taskID (- _taskID 256)))
   ;; int8 _cang
     (setq _cang (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _cang 127) (setq _cang (- _cang 256)))
   ;; int8 _dou
     (setq _dou (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _dou 127) (setq _dou (- _dou 256)))
   ;;
   self)
  )

(defclass shuju::cangdouResponse
  :super ros::object
  :slots (_huiying ))

(defmethod shuju::cangdouResponse
  (:init
   (&key
    ((:huiying __huiying) nil)
    )
   (send-super :init)
   (setq _huiying __huiying)
   self)
  (:huiying
   (&optional (__huiying :null))
   (if (not (eq __huiying :null)) (setq _huiying __huiying)) _huiying)
  (:serialization-length
   ()
   (+
    ;; bool _huiying
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; bool _huiying
       (if _huiying (write-byte -1 s) (write-byte 0 s))
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; bool _huiying
     (setq _huiying (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;;
   self)
  )

(defclass shuju::cangdou
  :super ros::object
  :slots ())

(setf (get shuju::cangdou :md5sum-) "968bcfa461190e606ce173109699066d")
(setf (get shuju::cangdou :datatype-) "shuju/cangdou")
(setf (get shuju::cangdou :request) shuju::cangdouRequest)
(setf (get shuju::cangdou :response) shuju::cangdouResponse)

(defmethod shuju::cangdouRequest
  (:response () (instance shuju::cangdouResponse :init)))

(setf (get shuju::cangdouRequest :md5sum-) "968bcfa461190e606ce173109699066d")
(setf (get shuju::cangdouRequest :datatype-) "shuju/cangdouRequest")
(setf (get shuju::cangdouRequest :definition-)
      "int8 taskID
int8 cang
int8 dou
---
bool huiying

")

(setf (get shuju::cangdouResponse :md5sum-) "968bcfa461190e606ce173109699066d")
(setf (get shuju::cangdouResponse :datatype-) "shuju/cangdouResponse")
(setf (get shuju::cangdouResponse :definition-)
      "int8 taskID
int8 cang
int8 dou
---
bool huiying

")



(provide :shuju/cangdou "968bcfa461190e606ce173109699066d")


