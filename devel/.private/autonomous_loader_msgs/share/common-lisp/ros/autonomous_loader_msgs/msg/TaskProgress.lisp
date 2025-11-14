; Auto-generated. Do not edit!


(cl:in-package autonomous_loader_msgs-msg)


;//! \htmlinclude TaskProgress.msg.html

(cl:defclass <TaskProgress> (roslisp-msg-protocol:ros-message)
  ((task_id
    :reader task_id
    :initarg :task_id
    :type cl:integer
    :initform 0)
   (current_phase
    :reader current_phase
    :initarg :current_phase
    :type cl:string
    :initform "")
   (progress
    :reader progress
    :initarg :progress
    :type cl:float
    :initform 0.0)
   (status_message
    :reader status_message
    :initarg :status_message
    :type cl:string
    :initform ""))
)

(cl:defclass TaskProgress (<TaskProgress>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <TaskProgress>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'TaskProgress)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name autonomous_loader_msgs-msg:<TaskProgress> is deprecated: use autonomous_loader_msgs-msg:TaskProgress instead.")))

(cl:ensure-generic-function 'task_id-val :lambda-list '(m))
(cl:defmethod task_id-val ((m <TaskProgress>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:task_id-val is deprecated.  Use autonomous_loader_msgs-msg:task_id instead.")
  (task_id m))

(cl:ensure-generic-function 'current_phase-val :lambda-list '(m))
(cl:defmethod current_phase-val ((m <TaskProgress>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:current_phase-val is deprecated.  Use autonomous_loader_msgs-msg:current_phase instead.")
  (current_phase m))

(cl:ensure-generic-function 'progress-val :lambda-list '(m))
(cl:defmethod progress-val ((m <TaskProgress>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:progress-val is deprecated.  Use autonomous_loader_msgs-msg:progress instead.")
  (progress m))

(cl:ensure-generic-function 'status_message-val :lambda-list '(m))
(cl:defmethod status_message-val ((m <TaskProgress>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader autonomous_loader_msgs-msg:status_message-val is deprecated.  Use autonomous_loader_msgs-msg:status_message instead.")
  (status_message m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <TaskProgress>) ostream)
  "Serializes a message object of type '<TaskProgress>"
  (cl:let* ((signed (cl:slot-value msg 'task_id)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 4294967296) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) unsigned) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) unsigned) ostream)
    )
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'current_phase))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'current_phase))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'progress))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'status_message))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'status_message))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <TaskProgress>) istream)
  "Deserializes a message object of type '<TaskProgress>"
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) unsigned) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'task_id) (cl:if (cl:< unsigned 2147483648) unsigned (cl:- unsigned 4294967296))))
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'current_phase) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'current_phase) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'progress) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'status_message) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'status_message) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<TaskProgress>)))
  "Returns string type for a message object of type '<TaskProgress>"
  "autonomous_loader_msgs/TaskProgress")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'TaskProgress)))
  "Returns string type for a message object of type 'TaskProgress"
  "autonomous_loader_msgs/TaskProgress")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<TaskProgress>)))
  "Returns md5sum for a message object of type '<TaskProgress>"
  "86a9d38f9e548b47718af36f0307604f")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'TaskProgress)))
  "Returns md5sum for a message object of type 'TaskProgress"
  "86a9d38f9e548b47718af36f0307604f")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<TaskProgress>)))
  "Returns full string definition for message of type '<TaskProgress>"
  (cl:format cl:nil "# 任务进度消息~%int32 task_id~%string current_phase    # 当前阶段：preparing, scooping, dumping, parking~%float32 progress        # 进度百分比 0-100~%string status_message   # 状态描述~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'TaskProgress)))
  "Returns full string definition for message of type 'TaskProgress"
  (cl:format cl:nil "# 任务进度消息~%int32 task_id~%string current_phase    # 当前阶段：preparing, scooping, dumping, parking~%float32 progress        # 进度百分比 0-100~%string status_message   # 状态描述~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <TaskProgress>))
  (cl:+ 0
     4
     4 (cl:length (cl:slot-value msg 'current_phase))
     4
     4 (cl:length (cl:slot-value msg 'status_message))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <TaskProgress>))
  "Converts a ROS message object to a list"
  (cl:list 'TaskProgress
    (cl:cons ':task_id (task_id msg))
    (cl:cons ':current_phase (current_phase msg))
    (cl:cons ':progress (progress msg))
    (cl:cons ':status_message (status_message msg))
))
