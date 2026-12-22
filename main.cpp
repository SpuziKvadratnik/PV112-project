// AI assistance: OpenAI Codex, based on the PV112 seminar lifecycle.
#include "application.hpp"
#include "gui_manager.h"
#include <iostream>

int main(int argc, char** argv) {
    constexpr int width = 1280, height = 720;
    ImGuiManager manager;
    manager.init(width, height, "Orbital Observatory", 4, 5);
    if (manager.is_fail()) return 1;

    int result = 0;
    {
        std::vector<std::string> arguments(argv, argv + argc);
        Application app(width, height, arguments);
        if (!app.ready()) {
            result = 1;
        } else if (argc == 2 && arguments[1] == "--smoke-test") {
            app.render();
            unsigned char pixel[4]{};
            glReadPixels(0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
            std::cout << "OpenGL " << glGetString(GL_VERSION) << " RGB "
                      << int(pixel[0]) << ' ' << int(pixel[1]) << ' ' << int(pixel[2]) << '\n';
            if (glGetError() != GL_NO_ERROR || pixel[0] != 4 || pixel[1] != 8 || pixel[2] != 20)
                result = 1;
        } else {
            manager.run(app);
        }
    } // Release GPU resources while the context still exists.
    manager.terminate();
    return result;
}
