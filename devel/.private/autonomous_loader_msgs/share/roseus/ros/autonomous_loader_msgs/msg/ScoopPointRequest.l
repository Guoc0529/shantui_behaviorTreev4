;; Auto-generated. Do not edit!


(when (boundp 'autonomous_loader_msgs::ScoopPointRequest)
  (if (not (find-package "AUTONOMOUS_LOADER_MSGS"))
    (make-package "AUTONOMOUS_LOADER_MSGS"))
  (shadow 'ScoopPointRequest (find-package "AUTONOMOUS_LOADER_MSGS")))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::SCOOPPOINTREQUEST")
  (make-package "AUTONOMOUS_LOADER_MSGS::SCOOPPOINTREQUEST"))

(in-package "ROS")
;;//! \htmlinclude ScoopPointRequest.msg.html
(if (not (find-package "GEOMETRY_MSGS"))
  (ros::roseus-add-msgs "geometry_msgs"))


(defclass autonomous_loader_msgs::ScoopPointRequest
  :super ros::object
  :slots (_bin_id _current_pose ))

(defmethod autonomous_loader_msgs::ScoopPointRequest
  (:init
   (&key
    ((:bin_id __bin_id) 0)
    ((:current_pose __current_pose) (instance geometry_msgs::PoseStamped :init))
    )
   (send-super :init)
   (setq _bin_id (round __bin_id))
   (setq _current_pose __current_pose)
   self)
  (:bin_id
   (&optional __bin_id)
   (if __bin_id (setq _bin_id __bin_id)) _bin_id)
  (:current_pose
   (&rest __current_pose)
   (if (keywordp (car __current_pose))
       (send* _current_pose __current_pose)
     (progn
       (if __current_pose (setq _current_pose (car __current_pose)))
       _current_pose)))
  (:serialization-length
   ()
   (+
    ;; int32 _bin_id
    4
    ;; geometry_msgs/PoseStamped _current_pose
    (send _current_pose :serialization-length)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int32 _bin_id
       (write-long _bin_id s)
     ;; geometry_msgs/PoseStamped _current_pose
       (send _current_pose :serialize s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int32 _bin_id
     (setq _bin_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;; geometry_msgs/PoseStamped _current_pose
     (send _current_pose :deserialize buf ptr-) (incf ptr- (send _current_pose :serialization-length))
   ;;
   self)
  )

(setf (get autonomous_loader_msgs::ScoopPointRequest :md5sum-) "1bd39bac9266975ec8f4933ee24ea2bc")
(setf (get autonomous_loader_msgs::ScoopPointRequest :datatype-) "autonomous_loader_msgs/ScoopPointRequest")
(setf (get autonomous_loader_msgs::ScoopPointRequest :definition-)
      "# 铲料点请求消息
int32 bin_id      # 料仓标号
geometry_msgs/PoseStamped current_pose  # 当前机器人位置

================================================================================
MSG: geometry_msgs/PoseStamped
# A Pose with reference coordinate frame and timestamp
Header header
Pose pose

================================================================================
MSG: std_msgs/Header
# Standard metadata for higher-level stamped data types.
# This is generally used to communicate timestamped data 
# in a particular coordinate frame.
# 
# sequence ID: consecutively increasing ID 
uint32 seq
#Two-integer timestamp that is expressed as:
# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')
# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')
# time-handling sugar is provided by the client library
time stamp
#Frame this data is associated with
string frame_id

================================================================================
MSG: geometry_msgs/Pose
# A representation of pose in free space, composed of position and orientation. 
Point position
Quaternion orientation

================================================================================
MSG: geometry_msgs/Point
# This contains the position of a point in free space
float64 x
float64 y
float64 z

================================================================================
MSG: geometry_msgs/Quaternion
# This represents an orientation in free space in quaternion form.

float64 x
float64 y
float64 z
float64 w

")



(provide :autonomous_loader_msgs/ScoopPointRequest "1bd39bac9266975ec8f4933ee24ea2bc")


