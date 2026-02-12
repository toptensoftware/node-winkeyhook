{
  "targets": [
    {
      "target_name": "rawinput",
      "sources": [ "src/addon.cpp" ],
      "include_dirs": [
        "<!@(node -p \"require('node-addon-api').include\")"
      ],
      "dependencies": [
        "<!(node -p \"require('node-addon-api').gyp\")"
      ],
      "defines": [ 
        "NODE_ADDON_API_DISABLE_CPP_EXCEPTIONS",
        "UNICODE",
        "_UNICODE"
      ]
    }
  ]
}