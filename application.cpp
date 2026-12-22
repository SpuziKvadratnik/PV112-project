// AI assistance: OpenAI Codex.
#include "application.hpp"

Application::Application(int width, int height, const std::vector<std::string>& arguments)
    : PV112Application(width, height, arguments) {
    compile_shaders();
}

Application::~Application() {
    delete_shaders();
}

void Application::compile_shaders() {
    GLuint candidate = create_program(lecture_shaders_path / "main.vert",
                                      lecture_shaders_path / "main.frag");
    GLint linked = GL_FALSE;
    glGetProgramiv(candidate, GL_LINK_STATUS, &linked);
    if (!linked) {
        glDeleteProgram(candidate);
        return; // Keep the last working program on reload.
    }
    delete_shaders();
    program = candidate;
}

void Application::delete_shaders() {
    if (program) glDeleteProgram(program);
    program = 0;
}

void Application::render() {
    glClearColor(4.f / 255.f, 8.f / 255.f, 20.f / 255.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
