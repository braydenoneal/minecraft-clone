#include <thread>

#include "window/Window.hpp"
#include "graphics/Graphics.hpp"
#include "world/WorldState.hpp"
#include "input/Input.hpp"
#include "gui/Gui.hpp"
#include "gui/screens/DebugScreen.hpp"
#include "graphics/models/cube/Cube.hpp"
#include "world/chunk/ChunkLoader.hpp"
#include "physics/Physics.hpp"

int main() {
    Window window{};
    Graphics graphics{};
    Gui::create(window.getGlfwWindow());
    DebugScreen debug_screen{};
    WorldState world_state{};
    Input input{window, world_state};

    Cube cube{};

    std::mutex mesh_lock{};
    std::vector<offset> mesh{};
    ChunkLoader chunk_loader{mesh_lock, mesh, world_state.camera_position};

    std::thread chunk_thread(&ChunkLoader::chunkLoop, &chunk_loader);
    chunk_thread.detach();

    std::mutex physics_lock{};
    Physics physics{input, world_state, physics_lock};

    std::thread update_thread(&Physics::updateLoop, &physics);
    update_thread.detach();

    while (!window.shouldClose()) {
        input.pollEvents();

        graphics.clearScreen();

        physics_lock.lock();
        physics.processMovement();
        physics_lock.unlock();

        {
            std::unique_lock unique_mesh_lock(mesh_lock, std::try_to_lock);

            if (unique_mesh_lock) {
                cube.setMesh(mesh);
            }
        }

        {
            cube.shader.bind();
            cube.cube_array.bind();
            cube.texture.bind();
            cube.setUniforms(window.getAspectRatio(), world_state.camera_position, world_state.camera_angle);
            glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, cube.triangle_count, cube.instance_count);
            Texture::unbind();
            VertexArray::unbind();
            Shader::unbind();
        }

        Gui::newFrame();
        debug_screen.render();
        Gui::render();

        window.swapBuffers();
    }

    return 0;
}
