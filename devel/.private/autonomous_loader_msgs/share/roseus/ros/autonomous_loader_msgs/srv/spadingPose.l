;; Auto-generated. Do not edit!


(when (boundp 'autonomous_loader_msgs::spadingPose)
  (if (not (find-package "AUTONOMOUS_LOADER_MSGS"))
    (make-package "AUTONOMOUS_LOADER_MSGS"))
  (shadow 'spadingPose (find-package "AUTONOMOUS_LOADER_MSGS")))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSE")
  (make-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSE"))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSEREQUEST")
  (make-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSEREQUEST"))
(unless (find-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSERESPONSE")
  (make-package "AUTONOMOUS_LOADER_MSGS::SPADINGPOSERESPONSE"))

(in-package "ROS")



(if (not (find-package "GEOMETRY_MSGS"))
  (ros::roseus-add-msgs "geometry_msgs"))


(defclass autonomous_loader_msgs::spadingPoseRequest
  :super ros::object
  :slots (_pileID ))

(defmethod autonomous_loader_msgs::spadingPoseRequest
  (:init
   (&key
    ((:pileID __pileID) 0)
    )
   (send-super :init)
   (setq _pileID (round __pileID))
   self)
  (:pileID
   (&optional __pileID)
   (if __pileID (setq _pileID __pileID)) _pileID)
  (:serialization-length
   ()
   (+
    ;; uint8 _pileID
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; uint8 _pileID
       (write-byte _pileID s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; uint8 _pileID
     (setq _pileID (sys::peek buf ptr- :char)) (incf ptr- 1)
   ;;
   self)
  )

(defclass autonomous_loader_msgs::spadingPoseResponse
  :super ros::object
  :slots (_pose_output ))

(defmethod autonomous_loader_msgs::spadingPoseResponse
  (:init
   (&key
    ((:pose_output __pose_output) (instance geometry_msgs::Pose :init))
    )
   (send-super :init)
   (setq _pose_output __pose_output)
   self)
  (:pose_output
   (&rest __pose_output)
   (if (keywordp (car __pose_output))
       (send* _pose_output __pose_output)
     (progn
       (if __pose_output (setq _pose_output (car __pose_output)))
       _pose_output)))
  (:serialization-length
   ()
   (+
    ;; geometry_msgs/Pose _pose_output
    (send _pose_output :serialization-length)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; geometry_msgs/Pose _pose_output
       (send _pose_output :serialize s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; geometry_msgs/Pose _pose_output
     (send _pose_output :deserialize buf ptr-) (incf ptr- (send _pose_output :serialization-length))
   ;;
   self)
  )

(defclass autonomous_loader_msgs::spadingPose
  :super ros::object
  :slots ())

(setf (get autonomous_loader_msgs::spadingPose :md5sum-) "6c0643502532aca07513b90cb81f8620")
(setf (get autonomous_loader_msgs::spadingPose :datatype-) "autonomous_loader_msgs/spadingPose")
(setf (get autonomous_loader_msgs::spadingPose :request) autonomous_loader_msgs::spadingPoseRequest)
(setf (get autonomous_loader_msgs::spadingPose :response) autonomous_loader_msgs::spadingPoseResponse)

(defmethod autonomous_loader_msgs::spadingPoseRequest
  (:response () (instance autonomous_loader_msgs::spadingPoseResponse :init)))

(setf (get autonomous_loader_msgs::spadingPoseRequest :md5sum-) "6c0643502532aca07513b90cb81f8620")
(setf (get autonomous_loader_msgs::spadingPoseRequest :datatype-) "autonomous_loader_msgs/spadingPoseRequest")
(setf (get autonomous_loader_msgs::spadingPoseRequest :definition-)
      "uint8 pileID
---
geometry_msgs/Pose pose_output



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

(setf (get autonomous_loader_msgs::spadingPoseResponse :md5sum-) "6c0643502532aca07513b90cb81f8620")
(setf (get autonomous_loader_msgs::spadingPoseResponse :datatype-) "autonomous_loader_msgs/spadingPoseResponse")
(setf (get autonomous_loader_msgs::spadingPoseResponse :definition-)
      "uint8 pileID
---
geometry_msgs/Pose pose_output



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



(provide :autonomous_loader_msgs/spadingPose "6c0643502532aca07513b90cb81f8620")


