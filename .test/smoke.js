const fs = require('fs');
const { blur } = require('../index');


// small smoke test: 4×4 RGBA test image
const width = 4, height = 4;
const buf = new Uint8Array(width * height * 4);
// fill with a simple gradient
for (let y = 0; y < height; y++) {
for (let x = 0; x < width; x++) {
const i = (y * width + x) * 4;
buf[i] = x * 10; // r
buf[i+1] = y * 20; // g
buf[i+2] = (x+y) * 5; // b
buf[i+3] = 255; // a
}
}


const out = blur(buf, width, height);
console.log('input[0..8]:', buf.slice(0, 9));
console.log('out[0..8]:', out.slice(0, 9));
console.log('smoke test OK');