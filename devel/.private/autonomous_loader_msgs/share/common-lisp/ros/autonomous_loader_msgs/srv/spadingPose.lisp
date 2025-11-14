; Auto-generated. Do not edit!


(cl:in-package autonomous_loader_msgs-srv)


;//! \htmlinclude spadingPose-request.msg.html

(cl:defclass <spadingPose-request> (roslisp-msg-protocol:ros-message)
  ((pileID
    :reader pileID
    :initarg :pileID
    :type cl:fixnum
    :initform 0))
)

(cl:defclass spadingPose-request (<spadingPose-request>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <spadingPose-request>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'spadingPose-request)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name autonomous_loader_msgs-srv:<spadingPose-request> is deprecated: use autonomous_loader_msgs-srv:spadingPose-request instead.")))

(cl:ensure-generic-function 'pileID-val :lambda-list '(m))
(cl:defmethod pileID-val ((m <spadingPose-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-srv:pileID-val is deprecated.  Use autonomous_loader_msgs-srv:pileID instead.")
  (pileID m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <spadingPose-request>) ostream)
  "Serializes a message object of type '<spadingPose-request>"
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'pileID)) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <spadingPose-request>) istream)
  "Deserializes a message object of type '<spadingPose-request>"
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'pileID)) (cl:read-byte istream))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<spadingPose-request>)))
  "Returns string type for a service object of type '<spadingPose-request>"
  "autonomous_loader_msgs/spadingPoseRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'spadingPose-request)))
  "Returns string type for a service object of type 'spadingPose-request"
  "autonomous_loader_msgs/spadingPoseRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<spadingPose-request>)))
  "Returns md5sum for a message object of type '<spadingPose-request>"
  "6c0643502532aca07513b90cb81f8620")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'spadingPose-request)))
  "Returns md5sum for a message object of type 'spadingPose-request"
  "6c0643502532aca07513b90cb81f8620")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<spadingPose-request>)))
  "Returns full string definition for message of type '<spadingPose-request>"
  (cl:format cl:nil "uint8 pileID~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'spadingPose-request)))
  "Returns full string definition for message of type 'spadingPose-request"
  (cl:format cl:nil "uint8 pileID~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <spadingPose-request>))
  (cl:+ 0
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <spadingPose-request>))
  "Converts a ROS message object to a list"
  (cl:list 'spadingPose-request
    (cl:cons ':pileID (pileID msg))
))
;//! \htmlinclude spadingPose-response.msg.html

(cl:defclass <spadingPose-response> (roslisp-msg-protocol:ros-message)
  ((pose_output
    :reader pose_output
    :initarg :pose_output
    :type geometry_msgs-msg:Pose
    :initform (cl:make-instance 'geometry_msgs-msg:Pose)))
)

(cl:defclass spadingPose-response (<spadingPose-response>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <spadingPose-response>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'spadingPose-response)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name autonomous_loader_msgs-srv:<spadingPose-response> is deprecated: use autonomous_loader_msgs-srv:spadingPose-response instead.")))

(cl:ensure-generic-function 'pose_output-val :lambda-list '(m))
(cl:defmethod pose_output-val ((m <spadingPose-response>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-srv:pose_output-val is deprecated.  Use autonomous_loader_msgs-srv:pose_output instead.")
  (pose_output m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <spadingPose-response>) ostream)
  "Serializes a message object of type '<spadingPose-response>"
  (roslisp-msg-protocol:serialize (cl:slot-value msg 'pose_output) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <spadingPose-response>) istream)
  "Deserializes a message object of type '<spadingPose-response>"
  (roslisp-msg-protocol:deserialize (cl:slot-value msg 'pose_output) istream)
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<spadingPose-response>)))
  "Returns string type for a service object of type '<spadingPose-response>"
  "autonomous_loader_msgs/spadingPoseResponse")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'spadingPose-response)))
  "Returns string type for a service object of type 'spadingPose-response"
  "autonomous_loader_msgs/spadingPoseResponse")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<spadingPose-response>)))
  "Returns md5sum for a message object of type '<spadingPose-response>"
  "6c0643502532aca07513b90cb81f8620")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'spadingPose-response)))
  "Returns md5sum for a message object of type 'spadingPose-response"
  "6c0643502532aca07513b90cb81f8620")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<spadingPose-response>)))
  "Returns full string definition for message of type '<spadingPose-response>"
  (cl:format cl:nil "geometry_msgs/Pose pose_output~%~%~%~%================================================================================~%MSG: geometry_msgs/Pose~%# A representation of pose in free space, composed of position and orientation. ~%Point position~%Quaternion orientation~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%================================================================================~%MSG: geometry_msgs/Quaternion~%# This represents an orientation in free space in quaternion form.~%~%float64 x~%float64 y~%float64 z~%float64 w~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'spadingPose-response)))
  "Returns full string definition for message of type 'spadingPose-response"
  (cl:format cl:nil "geometry_msgs/Pose pose_output~%~%~%~%================================================================================~%MSG: geometry_msgs/Pose~%# A representation of pose in free space, composed of position and orientation. ~%Point position~%Quaternion orientation~%~%================================================================================~%MSG: geometry_msgs/Point~%# This contains the position of a point in free space~%float64 x~%float64 y~%float64 z~%~%================================================================================~%MSG: geometry_msgs/Quaternion~%# This represents an orientation in free space in quaternion form.~%~%float64 x~%float64 y~%float64 z~%float64 w~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <spadingPose-response>))
  (cl:+ 0
     (roslisp-msg-protocol:serialization-length (cl:slot-value msg 'pose_output))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <spadingPose-response>))
  "Converts a ROS message object to a list"
  (cl:list 'spadingPose-response
    (cl:cons ':pose_output (pose_output msg))
))
(cl:defmethod roslisp-msg-protocol:service-request-type ((msg (cl:eql 'spadingPose)))
  'spadingPose-request)
(cl:defmethod roslisp-msg-protocol:service-response-type ((msg (cl:eql 'spadingPose)))
  'spadingPose-response)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'spadingPose)))
  "Returns string type for a service object of type '<spadingPose>"
  "autonomous_loader_msgs/spadingPose")