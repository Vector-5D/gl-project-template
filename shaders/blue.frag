// SPDX-License-Identifier: MIT
// blue.frag - Very simple fragment shader. Always outputs the color blue.

#version 330 core
out vec4 fragment_color;

void main() {
    fragment_color = vec4(0.0f, 0.0f, 1.0f, 0.5f);
}
