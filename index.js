const path = require('path');
let binding;
try {
    // prefer prebuilt path if available
    binding = require('./build/Release/node_cpp_blur.node');
} catch (e) {
    // fallback to node-gyp built addon
    binding = require('bindings')('node_cpp_blur');
}


module.exports = {
    /**
    * blur(buffer: Uint8Array, width: number, height: number): Uint8Array
    * - buffer: RGBA pixel data (Uint8Array) length >= width*height*4
    * - returns a new Uint8Array with blurred pixels
    */
    blur: function (buffer, width, height) {
        if (!(buffer instanceof Uint8Array)) throw new TypeError('buffer must be Uint8Array');
        if (typeof width !== 'number' || typeof height !== 'number') throw new TypeError('width and height must be numbers');
        return binding.blur(buffer, width, height);
    }
};