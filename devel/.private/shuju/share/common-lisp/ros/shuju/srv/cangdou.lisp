; Auto-generated. Do not edit!


(cl:in-package shuju-srv)


;//! \htmlinclude cangdou-request.msg.html

(cl:defclass <cangdou-request> (roslisp-msg-protocol:ros-message)
  ((taskID
    :reader taskID
    :initarg :taskID
    :type cl:fixnum
    :initform 0)
   (cang
    :reader cang
    :initarg :cang
    :type cl:fixnum
    :initform 0)
   (dou
    :reader dou
    :initarg :dou
    :type cl:fixnum
    :initform 0))
)

(cl:defclass cangdou-request (<cangdou-request>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <cangdou-request>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'cangdou-request)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name shuju-srv:<cangdou-request> is deprecated: use shuju-srv:cangdou-request instead.")))

(cl:ensure-generic-function 'taskID-val :lambda-list '(m))
(cl:defmethod taskID-val ((m <cangdou-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader shuju-srv:taskID-val is deprecated.  Use shuju-srv:taskID instead.")
  (taskID m))

(cl:ensure-generic-function 'cang-val :lambda-list '(m))
(cl:defmethod cang-val ((m <cangdou-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader shuju-srv:cang-val is deprecated.  Use shuju-srv:cang instead.")
  (cang m))

(cl:ensure-generic-function 'dou-val :lambda-list '(m))
(cl:defmethod dou-val ((m <cangdou-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader shuju-srv:dou-val is deprecated.  Use shuju-srv:dou instead.")
  (dou m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <cangdou-request>) ostream)
  "Serializes a message object of type '<cangdou-request>"
  (cl:let* ((signed (cl:slot-value msg 'taskID)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 256) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    )
  (cl:let* ((signed (cl:slot-value msg 'cang)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 256) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    )
  (cl:let* ((signed (cl:slot-value msg 'dou)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 256) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    )
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <cangdou-request>) istream)
  "Deserializes a message object of type '<cangdou-request>"
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'taskID) (cl:if (cl:< unsigned 128) unsigned (cl:- unsigned 256))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'cang) (cl:if (cl:< unsigned 128) unsigned (cl:- unsigned 256))))
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'dou) (cl:if (cl:< unsigned 128) unsigned (cl:- unsigned 256))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<cangdou-request>)))
  "Returns string type for a service object of type '<cangdou-request>"
  "shuju/cangdouRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'cangdou-request)))
  "Returns string type for a service object of type 'cangdou-request"
  "shuju/cangdouRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<cangdou-request>)))
  "Returns md5sum for a message object of type '<cangdou-request>"
  "968bcfa461190e606ce173109699066d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'cangdou-request)))
  "Returns md5sum for a message object of type 'cangdou-request"
  "968bcfa461190e606ce173109699066d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<cangdou-request>)))
  "Returns full string definition for message of type '<cangdou-request>"
  (cl:format cl:nil "int8 taskID~%int8 cang~%int8 dou~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'cangdou-request)))
  "Returns full string definition for message of type 'cangdou-request"
  (cl:format cl:nil "int8 taskID~%int8 cang~%int8 dou~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <cangdou-request>))
  (cl:+ 0
     1
     1
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <cangdou-request>))
  "Converts a ROS message object to a list"
  (cl:list 'cangdou-request
    (cl:cons ':taskID (taskID msg))
    (cl:cons ':cang (cang msg))
    (cl:cons ':dou (dou msg))
))
;//! \htmlinclude cangdou-response.msg.html

(cl:defclass <cangdou-response> (roslisp-msg-protocol:ros-message)
  ((huiying
    :reader huiying
    :initarg :huiying
    :type cl:boolean
    :initform cl:nil))
)

(cl:defclass cangdou-response (<cangdou-response>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <cangdou-response>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'cangdou-response)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name shuju-srv:<cangdou-response> is deprecated: use shuju-srv:cangdou-response instead.")))

(cl:ensure-generic-function 'huiying-val :lambda-list '(m))
(cl:defmethod huiying-val ((m <cangdou-response>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader shuju-srv:huiying-val is deprecated.  Use shuju-srv:huiying instead.")
  (huiying m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <cangdou-response>) ostream)
  "Serializes a message object of type '<cangdou-response>"
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'huiying) 1 0)) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <cangdou-response>) istream)
  "Deserializes a message object of type '<cangdou-response>"
    (cl:setf (cl:slot-value msg 'huiying) (cl:not (cl:zerop (cl:read-byte istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<cangdou-response>)))
  "Returns string type for a service object of type '<cangdou-response>"
  "shuju/cangdouResponse")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'cangdou-response)))
  "Returns string type for a service object of type 'cangdou-response"
  "shuju/cangdouResponse")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<cangdou-response>)))
  "Returns md5sum for a message object of type '<cangdou-response>"
  "968bcfa461190e606ce173109699066d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'cangdou-response)))
  "Returns md5sum for a message object of type 'cangdou-response"
  "968bcfa461190e606ce173109699066d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<cangdou-response>)))
  "Returns full string definition for message of type '<cangdou-response>"
  (cl:format cl:nil "bool huiying~%~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'cangdou-response)))
  "Returns full string definition for message of type 'cangdou-response"
  (cl:format cl:nil "bool huiying~%~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <cangdou-response>))
  (cl:+ 0
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <cangdou-response>))
  "Converts a ROS message object to a list"
  (cl:list 'cangdou-response
    (cl:cons ':huiying (huiying msg))
))
(cl:defmethod roslisp-msg-protocol:service-request-type ((msg (cl:eql 'cangdou)))
  'cangdou-request)
(cl:defmethod roslisp-msg-protocol:service-response-type ((msg (cl:eql 'cangdou)))
  'cangdou-response)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'cangdou)))
  "Returns string type for a service object of type '<cangdou>"
  "shuju/cangdou")