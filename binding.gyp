{
"targets": [
{
"target_name": "node_cpp_blur",
"sources": [ "src/blur.cpp" ],
"include_dirs": [ "<!@(node -p \"require('node-addon-api').include\")" ],
"cflags_cc!": ["-fno-exceptions"],
"defines": [ "NAPI_DISABLE_CPP_EXCEPTIONS=0" ],
"conditions": [
[ "OS=='win'", {
"msvs_settings": { "VCCLCompilerTool": { "ExceptionHandling": 1 } }
}]
]
}
]
}