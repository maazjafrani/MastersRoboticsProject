// Auto-generated. Do not edit!

// (in-package franka_ros_example.srv)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------


//-----------------------------------------------------------

class frankX_gripperRequest {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.option = null;
      this.move_width = null;
      this.clamp_width = null;
      this.release_width = null;
    }
    else {
      if (initObj.hasOwnProperty('option')) {
        this.option = initObj.option
      }
      else {
        this.option = '';
      }
      if (initObj.hasOwnProperty('move_width')) {
        this.move_width = initObj.move_width
      }
      else {
        this.move_width = 0.0;
      }
      if (initObj.hasOwnProperty('clamp_width')) {
        this.clamp_width = initObj.clamp_width
      }
      else {
        this.clamp_width = 0.0;
      }
      if (initObj.hasOwnProperty('release_width')) {
        this.release_width = initObj.release_width
      }
      else {
        this.release_width = 0.0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type frankX_gripperRequest
    // Serialize message field [option]
    bufferOffset = _serializer.string(obj.option, buffer, bufferOffset);
    // Serialize message field [move_width]
    bufferOffset = _serializer.float64(obj.move_width, buffer, bufferOffset);
    // Serialize message field [clamp_width]
    bufferOffset = _serializer.float64(obj.clamp_width, buffer, bufferOffset);
    // Serialize message field [release_width]
    bufferOffset = _serializer.float64(obj.release_width, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type frankX_gripperRequest
    let len;
    let data = new frankX_gripperRequest(null);
    // Deserialize message field [option]
    data.option = _deserializer.string(buffer, bufferOffset);
    // Deserialize message field [move_width]
    data.move_width = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [clamp_width]
    data.clamp_width = _deserializer.float64(buffer, bufferOffset);
    // Deserialize message field [release_width]
    data.release_width = _deserializer.float64(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += _getByteLength(object.option);
    return length + 28;
  }

  static datatype() {
    // Returns string type for a service object
    return 'franka_ros_example/frankX_gripperRequest';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'ebc639972a97cde98ab711cba0dc3b2d';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    string option
    float64 move_width
    float64 clamp_width
    float64 release_width
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new frankX_gripperRequest(null);
    if (msg.option !== undefined) {
      resolved.option = msg.option;
    }
    else {
      resolved.option = ''
    }

    if (msg.move_width !== undefined) {
      resolved.move_width = msg.move_width;
    }
    else {
      resolved.move_width = 0.0
    }

    if (msg.clamp_width !== undefined) {
      resolved.clamp_width = msg.clamp_width;
    }
    else {
      resolved.clamp_width = 0.0
    }

    if (msg.release_width !== undefined) {
      resolved.release_width = msg.release_width;
    }
    else {
      resolved.release_width = 0.0
    }

    return resolved;
    }
};

class frankX_gripperResponse {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
    }
    else {
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type frankX_gripperResponse
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type frankX_gripperResponse
    let len;
    let data = new frankX_gripperResponse(null);
    return data;
  }

  static getMessageSize(object) {
    return 0;
  }

  static datatype() {
    // Returns string type for a service object
    return 'franka_ros_example/frankX_gripperResponse';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'd41d8cd98f00b204e9800998ecf8427e';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new frankX_gripperResponse(null);
    return resolved;
    }
};

module.exports = {
  Request: frankX_gripperRequest,
  Response: frankX_gripperResponse,
  md5sum() { return 'ebc639972a97cde98ab711cba0dc3b2d'; },
  datatype() { return 'franka_ros_example/frankX_gripper'; }
};
