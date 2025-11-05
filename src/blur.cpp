#include <napi.h>
#include <vector>
#include <cstring>


// Simple box blur for RGBA Uint8 buffer
// Expects input as Uint8Array with length = width * height * 4


Napi::Uint8Array Blur(const Napi::CallbackInfo& info) {
Napi::Env env = info.Env();


if (info.Length() < 3) {
Napi::TypeError::New(env, "Expected (Uint8Array, width, height)").ThrowAsJavaScriptException();
return Napi::Uint8Array::New(env, 0);
}


if (!info[0].IsTypedArray() || !info[1].IsNumber() || !info[2].IsNumber()) {
Napi::TypeError::New(env, "Invalid arguments").ThrowAsJavaScriptException();
return Napi::Uint8Array::New(env, 0);
}


Napi::Uint8Array input = info[0].As<Napi::Uint8Array>();
int width = info[1].As<Napi::Number>().Int32Value();
int height = info[2].As<Napi::Number>().Int32Value();


size_t expected = static_cast<size_t>(width) * static_cast<size_t>(height) * 4;
if (input.ByteLength() < expected) {
Napi::RangeError::New(env, "Input buffer too small for width*height*4").ThrowAsJavaScriptException();
return Napi::Uint8Array::New(env, 0);
}


// Create output vector and zero it
std::vector<uint8_t> output(expected);


// For small kernels, direct nested loops are fastest and simple.
// We'll do a 3x3 box blur using integer arithmetic.


for (int y = 0; y < height; ++y) {
for (int x = 0; x < width; ++x) {
int idx = (y * width + x) * 4;


// For edges, copy original pixel (simple handling). You can change to replicate or clamp.
if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {
output[idx + 0] = input[idx + 0];
output[idx + 1] = input[idx + 1];
output[idx + 2] = input[idx + 2];
output[idx + 3] = input[idx + 3];
continue;
}


int sumR = 0, sumG = 0, sumB = 0;
for (int ky = -1; ky <= 1; ++ky) {
for (int kx = -1; kx <= 1; ++kx) {
int nidx = ((y + ky) * width + (x + kx)) * 4;
sumR += input[nidx + 0];
sumG += input[nidx + 1];
sumB += input[nidx + 2];
}
}


output[idx + 0] = static_cast<uint8_t>(sumR / 9);
output[idx + 1] = static_cast<uint8_t>(sumG / 9);
output[idx + 2] = static_cast<uint8_t>(sumB / 9);
output[idx + 3] = input[idx + 3]; // keep alpha
}
}


Napi::Uint8Array result = Napi::Uint8Array::New(env, expected);
// Copy data into result's buffer
std::memcpy(result.ArrayBuffer().Data(), output.data(), expected);
return result;
}


Napi::Object Init(Napi::Env env, Napi::Object exports) {
exports.Set("blur", Napi::Function::New(env, Blur));
return exports;
}


NODE_API_MODULE(node_cpp_blur, Init);