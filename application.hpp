// AI assistance: OpenAI Codex.
#pragma once
#include "pv112_application.hpp"

class Application final : public PV112Application {
public:
    Application(int width, int height, const std::vector<std::string>& arguments);
    ~Application() override;
    void compile_shaders() override;
    void delete_shaders() override;
    bool ready() const { return program != 0; }
    void render() override;
    void render_ui() override {}

private:
    GLuint program = 0;
};
