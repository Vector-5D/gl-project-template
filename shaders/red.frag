// SPDX-License-Identifier: MIT
// red.frag - Very simple fragment shader. Always outputs the color red.

#version 330 core
out vec4 fragment_color;

void main() {
    fragment_color = vec4(1.0f, 0.0f, 0.0f, 0.5f);
}
