; Auto-generated. Do not edit!


(cl:in-package autonomous_loader_msgs-msg)


;//! \htmlinclude ScoopPointRequest.msg.html

(cl:defclass <ScoopPointRequest> (roslisp-msg-protocol:ros-message)
  ((bin_id
    :reader bin_id
    :initarg :bin_id
    :type cl:integer
    :initform 0)
   (current_pose
    :reader current_pose
    :initarg :current_pose
    :type geometry_msgs-msg:PoseStamped
    :initform (cl:make-instance 'geometry_msgs-msg:PoseStamped)))
)

(cl:defclass ScoopPointRequest (<ScoopPointRequest>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ScoopPointRequest>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ScoopPointRequest)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name autonomous_loader_msgs-msg:<ScoopPointRequest> is deprecated: use autonomous_loader_msgs-msg:ScoopPointRequest instead.")))

(cl:ensure-generic-function 'bin_id-val :lambda-list '(m))
(cl:defmethod bin_id-val ((m <ScoopPointRequest>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:bin_id-val is deprecated.  Use autonomous_loader_msgs-msg:bin_id instead.")
  (bin_id m))

(cl:ensure-generic-function 'current_pose-val :lambda-list '(m))
(cl:defmethod current_pose-val ((m <ScoopPointRequest>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:current_pose-val is deprecated.  Use autonomous_loader_msgs-msg:current_pose instead.")
  (current_pose m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ScoopPointRequest>) ostream)
  "Serializes a message object of type '<ScoopPointRequest>"
  (cl:let* ((signed (cl:slot-value msg 'bin_id)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'current_pose) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ScoopPointRequest>) istream)
  "Deserializes a message object of type '<ScoopPointRequest>"
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'bin_id) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'current_pose) istream)
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ScoopPointRequest>)))
  "Returns string type for a message object of type '<ScoopPointRequest>"
  "autonomous_loader_msgs/ScoopPointRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ScoopPointRequest)))
  "Returns string type for a message object of type 'ScoopPointRequest"
  "autonomous_loader_msgs/ScoopPointRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ScoopPointRequest>)))
  "Returns md5sum for a message object of type '<ScoopPointRequest>"
  "1bd39bac9266975ec8f4933ee24ea2bc")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ScoopPointRequest)))
  "Returns md5sum for a message object of type 'ScoopPointRequest"
  "1bd39bac9266975ec8f4933ee24ea2bc")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ScoopPointRequest>)))
  "Returns full string definition for message of type '<ScoopPointRequest>"
  (cl:format cl:nil "# 铲料点请求消息~%int32 bin_id      # 料仓标号~%geometry_msgs/PoseStamped current_pose  # 当前机器人位置~%~%================================================================================~%MSG: geometry_msgs/PoseStamped~%# A Pose with reference coordinate frame and timestamp~%Header header~%Pose pose~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: geometry_msgs/Pose~%# A representation of pose in free space, composed of position and orientation. ~%Point position~%Quaternion orientation~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%================================================================================~%MSG: geometry_msgs/Quaternion~%# This represents an orientation in free space in quaternion form.~%~%float64 x~%float64 y~%float64 z~%float64 w~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ScoopPointRequest)))
  "Returns full string definition for message of type 'ScoopPointRequest"
  (cl:format cl:nil "# 铲料点请求消息~%int32 bin_id      # 料仓标号~%geometry_msgs/PoseStamped current_pose  # 当前机器人位置~%~%================================================================================~%MSG: geometry_msgs/PoseStamped~%# A Pose with reference coordinate frame and timestamp~%Header header~%Pose pose~%~%================================================================================~%MSG: std_msgs/Header~%# Standard metadata for higher-level stamped data types.~%# This is generally used to communicate timestamped data ~%# in a particular coordinate frame.~%# ~%# sequence ID: consecutively increasing ID ~%uint32 seq~%#Two-integer timestamp that is expressed as:~%# * stamp.sec: seconds (stamp_secs) since epoch (in Python the variable is called 'secs')~%# * stamp.nsec: nanoseconds since stamp_secs (in Python the variable is called 'nsecs')~%# time-handling sugar is provided by the client library~%time stamp~%#Frame this data is associated with~%string frame_id~%~%================================================================================~%MSG: geometry_msgs/Pose~%# A representation of pose in free space, composed of position and orientation. ~%Point position~%Quaternion orientation~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%================================================================================~%MSG: geometry_msgs/Quaternion~%# This represents an orientation in free space in quaternion form.~%~%float64 x~%float64 y~%float64 z~%float64 w~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ScoopPointRequest>))
  (cl:+ 0
     4
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'current_pose))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ScoopPointRequest>))
  "Converts a ROS message object to a list"
  (cl:list 'ScoopPointRequest
    (cl:cons ':bin_id (bin_id msg))
    (cl:cons ':current_pose (current_pose msg))
))
