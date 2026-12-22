#version 450 core
// AI assistance: OpenAI Codex.
layout(location = 0) in vec3 position;
void main() {
    gl_Position = vec4(position, 1.0);
}
