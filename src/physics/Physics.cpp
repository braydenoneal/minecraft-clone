#include "Physics.hpp"

Physics::Physics(Input& input, WorldState& world_state, std::mutex& lock) : input(input), world_state(world_state), lock(lock) {}

void Physics::processMovement() {
    const auto now_time = steady_clock::now();
    const auto difference_microseconds = duration_cast<microseconds>(now_time - last_update).count();
    const float time_factor = static_cast<float>(difference_microseconds) / static_cast<float>(update_frequency_microseconds);

    glm::vec3 next_camera_position = world_state.camera_position;

    for (auto [key, action] : input.keys) {
        if (action) {
            switch (key) {
            case GLFW_KEY_W:
                next_camera_position = Math::translate_in_direction_by_amount(
                    next_camera_position, world_state.camera_angle.y,
                    glm::vec3(0.0f, 0.0f, -world_state.camera_speed * (time_factor - previous_time_factor)));
                break;
            case GLFW_KEY_A:
                next_camera_position = Math::translate_in_direction_by_amount(
                    next_camera_position, world_state.camera_angle.y,
                    glm::vec3(-world_state.camera_speed * (time_factor - previous_time_factor), 0.0f, 0.0f));
                break;
            case GLFW_KEY_S:
                next_camera_position = Math::translate_in_direction_by_amount(
                    next_camera_position, world_state.camera_angle.y,
                    glm::vec3(0.0f, 0.0f, world_state.camera_speed * (time_factor - previous_time_factor)));
                break;
            case GLFW_KEY_D:
                next_camera_position = Math::translate_in_direction_by_amount(
                    next_camera_position, world_state.camera_angle.y,
                    glm::vec3(world_state.camera_speed * (time_factor - previous_time_factor), 0.0f, 0.0f));
                break;
            case GLFW_KEY_SPACE:
                next_camera_position.y += world_state.camera_speed * (time_factor - previous_time_factor);
                break;
            case GLFW_KEY_LEFT_SHIFT:
                next_camera_position.y -= world_state.camera_speed * (time_factor - previous_time_factor);
                break;
            default:
                break;
            }
        }
    }

    world_state.camera_position = next_camera_position;

    previous_time_factor = time_factor;
}

[[noreturn]] void Physics::updateLoop() {
    while (true) {
        lock.lock();
        processMovement();

        last_update = steady_clock::now();
        previous_time_factor = 0;
        lock.unlock();

        std::this_thread::sleep_for(microseconds(update_frequency_microseconds));
    }
}
