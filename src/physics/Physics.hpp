#pragma once

#include <chrono>
#include <thread>

#include "../input/Input.hpp"
#include "../world/WorldState.hpp"

using namespace std::chrono;

class Physics {
public:
    Physics(Input &input, WorldState &world_state, std::mutex &lock);

    void processMovement();

    [[noreturn]] void updateLoop();

private:
    Input &input;
    WorldState &world_state;
    int update_frequency_microseconds = static_cast<int>(1e6 / 60.0f);
    steady_clock::time_point last_update;
    float previous_time_factor{0};
    std::mutex &lock;
};
