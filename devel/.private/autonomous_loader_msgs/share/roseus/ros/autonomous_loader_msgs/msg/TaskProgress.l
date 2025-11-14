;; Auto-generated. Do not edit!


(when (boundp 'autonomous_loader_msgs::TaskProgress)
  (if (not (find-package "AUTONOMOUS_LOADER_MSGS"))
    (make-package "AUTONOMOUS_LOADER_MSGS"))
  (shadow 'TaskProgress (find-package "AUTONOMOUS_LOADER_MSGS")))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::TASKPROGRESS")
  (make-package "AUTONOMOUS_LOADER_MSGS::TASKPROGRESS"))

(in-package "ROS")
;;//! \htmlinclude TaskProgress.msg.html


(defclass autonomous_loader_msgs::TaskProgress
  :super ros::object
  :slots (_task_id _current_phase _progress _status_message ))

(defmethod autonomous_loader_msgs::TaskProgress
  (:init
   (&key
    ((:task_id __task_id) 0)
    ((:current_phase __current_phase) "")
    ((:progress __progress) 0.0)
    ((:status_message __status_message) "")
    )
   (send-super :init)
   (setq _task_id (round __task_id))
   (setq _current_phase (string __current_phase))
   (setq _progress (float __progress))
   (setq _status_message (string __status_message))
   self)
  (:task_id
   (&optional __task_id)
   (if __task_id (setq _task_id __task_id)) _task_id)
  (:current_phase
   (&optional __current_phase)
   (if __current_phase (setq _current_phase __current_phase)) _current_phase)
  (:progress
   (&optional __progress)
   (if __progress (setq _progress __progress)) _progress)
  (:status_message
   (&optional __status_message)
   (if __status_message (setq _status_message __status_message)) _status_message)
  (:serialization-length
   ()
   (+
    ;; int32 _task_id
    4
    ;; string _current_phase
    4 (length _current_phase)
    ;; float32 _progress
    4
    ;; string _status_message
    4 (length _status_message)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int32 _task_id
       (write-long _task_id s)
     ;; string _current_phase
       (write-long (length _current_phase) s) (princ _current_phase s)
     ;; float32 _progress
       (sys::poke _progress (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; string _status_message
       (write-long (length _status_message) s) (princ _status_message s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int32 _task_id
     (setq _task_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; string _current_phase
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _current_phase (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;; float32 _progress
     (setq _progress (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; string _status_message
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _status_message (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get autonomous_loader_msgs::TaskProgress :md5sum-) "86a9d38f9e548b47718af36f0307604f")
(setf (get autonomous_loader_msgs::TaskProgress :datatype-) "autonomous_loader_msgs/TaskProgress")
(setf (get autonomous_loader_msgs::TaskProgress :definition-)
      "# 任务进度消息
int32 task_id
string current_phase    # 当前阶段：preparing, scooping, dumping, parking
float32 progress        # 进度百分比 0-100
string status_message   # 状态描述

")



(provide :autonomous_loader_msgs/TaskProgress "86a9d38f9e548b47718af36f0307604f")


