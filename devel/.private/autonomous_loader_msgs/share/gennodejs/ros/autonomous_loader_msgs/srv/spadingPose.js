// Auto-generated. Do not edit!

// (in-package autonomous_loader_msgs.srv)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------

let geometry_msgs = _finder('geometry_msgs');

//-----------------------------------------------------------

class spadingPoseRequest {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.pileID = null;
    }
    else {
      if (initObj.hasOwnProperty('pileID')) {
        this.pileID = initObj.pileID
      }
      else {
        this.pileID = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type spadingPoseRequest
    // Serialize message field [pileID]
    bufferOffset = _serializer.uint8(obj.pileID, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type spadingPoseRequest
    let len;
    let data = new spadingPoseRequest(null);
    // Deserialize message field [pileID]
    data.pileID = _deserializer.uint8(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 1;
  }

  static datatype() {
    // Returns string type for a service object
    return 'autonomous_loader_msgs/spadingPoseRequest';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '3de0142d844d426e05d1266234564aef';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    uint8 pileID
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new spadingPoseRequest(null);
    if (msg.pileID !== undefined) {
      resolved.pileID = msg.pileID;
    }
    else {
      resolved.pileID = 0
    }

    return resolved;
    }
};

class spadingPoseResponse {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.pose_output = null;
    }
    else {
      if (initObj.hasOwnProperty('pose_output')) {
        this.pose_output = initObj.pose_output
      }
      else {
        this.pose_output = new geometry_msgs.msg.Pose();
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type spadingPoseResponse
    // Serialize message field [pose_output]
    bufferOffset = geometry_msgs.msg.Pose.serialize(obj.pose_output, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type spadingPoseResponse
    let len;
    let data = new spadingPoseResponse(null);
    // Deserialize message field [pose_output]
    data.pose_output = geometry_msgs.msg.Pose.deserialize(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 56;
  }

  static datatype() {
    // Returns string type for a service object
    return 'autonomous_loader_msgs/spadingPoseResponse';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'e330ce96fd3ae52dd55238ca0acc6a11';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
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
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new spadingPoseResponse(null);
    if (msg.pose_output !== undefined) {
      resolved.pose_output = geometry_msgs.msg.Pose.Resolve(msg.pose_output)
    }
    else {
      resolved.pose_output = new geometry_msgs.msg.Pose()
    }

    return resolved;
    }
};

module.exports = {
  Request: spadingPoseRequest,
  Response: spadingPoseResponse,
  md5sum() { return '6c0643502532aca07513b90cb81f8620'; },
  datatype() { return 'autonomous_loader_msgs/spadingPose'; }
};
