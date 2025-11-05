const fs = require('fs');
const { createCanvas, loadImage } = require('canvas');
const { blur } = require('@shaxaddd/node-cpp-blur');


(async () => {
    const img = await loadImage('photo.jpg');
    const canvas = createCanvas(img.width, img.height);
    const ctx = canvas.getContext('2d');
    ctx.drawImage(img, 0, 0);


    const imageData = ctx.getImageData(0, 0, img.width, img.height);
    const blurred = blur(imageData.data, img.width, img.height);
    imageData.data.set(blurred);


    ctx.putImageData(imageData, 0, 0);
    fs.writeFileSync('blurred.jpg', canvas.toBuffer('image/jpeg'));
})();