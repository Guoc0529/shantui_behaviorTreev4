// Auto-generated. Do not edit!

// (in-package autonomous_loader_msgs.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------

class TaskCommand {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.task_id = null;
      this.bin_id = null;
      this.hopper_id = null;
      this.task_type = null;
    }
    else {
      if (initObj.hasOwnProperty('task_id')) {
        this.task_id = initObj.task_id
      }
      else {
        this.task_id = 0;
      }
      if (initObj.hasOwnProperty('bin_id')) {
        this.bin_id = initObj.bin_id
      }
      else {
        this.bin_id = 0;
      }
      if (initObj.hasOwnProperty('hopper_id')) {
        this.hopper_id = initObj.hopper_id
      }
      else {
        this.hopper_id = 0;
      }
      if (initObj.hasOwnProperty('task_type')) {
        this.task_type = initObj.task_type
      }
      else {
        this.task_type = '';
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type TaskCommand
    // Serialize message field [task_id]
    bufferOffset = _serializer.int32(obj.task_id, buffer, bufferOffset);
    // Serialize message field [bin_id]
    bufferOffset = _serializer.int32(obj.bin_id, buffer, bufferOffset);
    // Serialize message field [hopper_id]
    bufferOffset = _serializer.int32(obj.hopper_id, buffer, bufferOffset);
    // Serialize message field [task_type]
    bufferOffset = _serializer.string(obj.task_type, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type TaskCommand
    let len;
    let data = new TaskCommand(null);
    // Deserialize message field [task_id]
    data.task_id = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [bin_id]
    data.bin_id = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [hopper_id]
    data.hopper_id = _deserializer.int32(buffer, bufferOffset);
    // Deserialize message field [task_type]
    data.task_type = _deserializer.string(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += _getByteLength(object.task_type);
    return length + 16;
  }

  static datatype() {
    // Returns string type for a message object
    return 'autonomous_loader_msgs/TaskCommand';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '0f8bc0392e4aad3788f72012225165b9';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    # 任务命令消息
    int32 task_id
    int32 bin_id      # 料仓标号
    int32 hopper_id   # 料斗标号
    string task_type  # 任务类型：scoop, dump, park
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new TaskCommand(null);
    if (msg.task_id !== undefined) {
      resolved.task_id = msg.task_id;
    }
    else {
      resolved.task_id = 0
    }

    if (msg.bin_id !== undefined) {
      resolved.bin_id = msg.bin_id;
    }
    else {
      resolved.bin_id = 0
    }

    if (msg.hopper_id !== undefined) {
      resolved.hopper_id = msg.hopper_id;
    }
    else {
      resolved.hopper_id = 0
    }

    if (msg.task_type !== undefined) {
      resolved.task_type = msg.task_type;
    }
    else {
      resolved.task_type = ''
    }

    return resolved;
    }
};

module.exports = TaskCommand;
