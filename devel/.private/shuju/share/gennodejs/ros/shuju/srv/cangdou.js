// Auto-generated. Do not edit!

// (in-package shuju.srv)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------


//-----------------------------------------------------------

class cangdouRequest {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.taskID = null;
      this.cang = null;
      this.dou = null;
    }
    else {
      if (initObj.hasOwnProperty('taskID')) {
        this.taskID = initObj.taskID
      }
      else {
        this.taskID = 0;
      }
      if (initObj.hasOwnProperty('cang')) {
        this.cang = initObj.cang
      }
      else {
        this.cang = 0;
      }
      if (initObj.hasOwnProperty('dou')) {
        this.dou = initObj.dou
      }
      else {
        this.dou = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type cangdouRequest
    // Serialize message field [taskID]
    bufferOffset = _serializer.int8(obj.taskID, buffer, bufferOffset);
    // Serialize message field [cang]
    bufferOffset = _serializer.int8(obj.cang, buffer, bufferOffset);
    // Serialize message field [dou]
    bufferOffset = _serializer.int8(obj.dou, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type cangdouRequest
    let len;
    let data = new cangdouRequest(null);
    // Deserialize message field [taskID]
    data.taskID = _deserializer.int8(buffer, bufferOffset);
    // Deserialize message field [cang]
    data.cang = _deserializer.int8(buffer, bufferOffset);
    // Deserialize message field [dou]
    data.dou = _deserializer.int8(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 3;
  }

  static datatype() {
    // Returns string type for a service object
    return 'shuju/cangdouRequest';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '53a04ca0120d91a9ea4a8e25af439fb0';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    int8 taskID
    int8 cang
    int8 dou
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new cangdouRequest(null);
    if (msg.taskID !== undefined) {
      resolved.taskID = msg.taskID;
    }
    else {
      resolved.taskID = 0
    }

    if (msg.cang !== undefined) {
      resolved.cang = msg.cang;
    }
    else {
      resolved.cang = 0
    }

    if (msg.dou !== undefined) {
      resolved.dou = msg.dou;
    }
    else {
      resolved.dou = 0
    }

    return resolved;
    }
};

class cangdouResponse {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.huiying = null;
    }
    else {
      if (initObj.hasOwnProperty('huiying')) {
        this.huiying = initObj.huiying
      }
      else {
        this.huiying = false;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type cangdouResponse
    // Serialize message field [huiying]
    bufferOffset = _serializer.bool(obj.huiying, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type cangdouResponse
    let len;
    let data = new cangdouResponse(null);
    // Deserialize message field [huiying]
    data.huiying = _deserializer.bool(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 1;
  }

  static datatype() {
    // Returns string type for a service object
    return 'shuju/cangdouResponse';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '8b2962487af512336667470d612b2be3';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    bool huiying
    
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new cangdouResponse(null);
    if (msg.huiying !== undefined) {
      resolved.huiying = msg.huiying;
    }
    else {
      resolved.huiying = false
    }

    return resolved;
    }
};

module.exports = {
  Request: cangdouRequest,
  Response: cangdouResponse,
  md5sum() { return '968bcfa461190e606ce173109699066d'; },
  datatype() { return 'shuju/cangdou'; }
};
