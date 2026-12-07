#!/usr/bin/env fish

# Generate GLAD
glad --api gl:core=3.3 --out-path external/glad c
or exit 1

# Generate C++ wrappers
python external/gl-cpp-wrap/gen_wrappers.py \
    --glad external/glad/include/glad/gl.h \
    --glfw external/glfw/include/GLFW/glfw3.h \
    --ft \
    --out-dir src/wrap \
    --include-prefix wrap

or exit 1
