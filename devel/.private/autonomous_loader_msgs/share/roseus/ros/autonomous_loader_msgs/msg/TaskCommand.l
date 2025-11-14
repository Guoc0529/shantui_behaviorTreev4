;; Auto-generated. Do not edit!


(when (boundp 'autonomous_loader_msgs::TaskCommand)
  (if (not (find-package "AUTONOMOUS_LOADER_MSGS"))
    (make-package "AUTONOMOUS_LOADER_MSGS"))
  (shadow 'TaskCommand (find-package "AUTONOMOUS_LOADER_MSGS")))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::TASKCOMMAND")
  (make-package "AUTONOMOUS_LOADER_MSGS::TASKCOMMAND"))

(in-package "ROS")
;;//! \htmlinclude TaskCommand.msg.html


(defclass autonomous_loader_msgs::TaskCommand
  :super ros::object
  :slots (_task_id _bin_id _hopper_id _task_type ))

(defmethod autonomous_loader_msgs::TaskCommand
  (:init
   (&key
    ((:task_id __task_id) 0)
    ((:bin_id __bin_id) 0)
    ((:hopper_id __hopper_id) 0)
    ((:task_type __task_type) "")
    )
   (send-super :init)
   (setq _task_id (round __task_id))
   (setq _bin_id (round __bin_id))
   (setq _hopper_id (round __hopper_id))
   (setq _task_type (string __task_type))
   self)
  (:task_id
   (&optional __task_id)
   (if __task_id (setq _task_id __task_id)) _task_id)
  (:bin_id
   (&optional __bin_id)
   (if __bin_id (setq _bin_id __bin_id)) _bin_id)
  (:hopper_id
   (&optional __hopper_id)
   (if __hopper_id (setq _hopper_id __hopper_id)) _hopper_id)
  (:task_type
   (&optional __task_type)
   (if __task_type (setq _task_type __task_type)) _task_type)
  (:serialization-length
   ()
   (+
    ;; int32 _task_id
    4
    ;; int32 _bin_id
    4
    ;; int32 _hopper_id
    4
    ;; string _task_type
    4 (length _task_type)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int32 _task_id
       (write-long _task_id s)
     ;; int32 _bin_id
       (write-long _bin_id s)
     ;; int32 _hopper_id
       (write-long _hopper_id s)
     ;; string _task_type
       (write-long (length _task_type) s) (princ _task_type s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int32 _task_id
     (setq _task_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; int32 _bin_id
     (setq _bin_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; int32 _hopper_id
     (setq _hopper_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; string _task_type
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _task_type (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get autonomous_loader_msgs::TaskCommand :md5sum-) "0f8bc0392e4aad3788f72012225165b9")
(setf (get autonomous_loader_msgs::TaskCommand :datatype-) "autonomous_loader_msgs/TaskCommand")
(setf (get autonomous_loader_msgs::TaskCommand :definition-)
      "# 任务命令消息
int32 task_id
int32 bin_id      # 料仓标号
int32 hopper_id   # 料斗标号
string task_type  # 任务类型：scoop, dump, park

")



(provide :autonomous_loader_msgs/TaskCommand "0f8bc0392e4aad3788f72012225165b9")


