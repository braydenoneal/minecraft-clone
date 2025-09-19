#include "Chunk.hpp"

bool Position::operator==(const Position &position) const {
    return x == position.x && y == position.y && z == position.z;
}

Chunk::Chunk(Position chunk_position) {
    position = chunk_position;

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            const auto x_position = static_cast<float>(x + position.x * CHUNK_SIZE);
            const auto z_position = static_cast<float>(z + position.z * CHUNK_SIZE);

            float vertical_scale = 3;
            float horizontal_scale = 24;
            float noise_value = glm::perlin(glm::vec2(x_position / horizontal_scale, z_position / horizontal_scale));
            float surface_y = vertical_scale + vertical_scale * noise_value - static_cast<float>(chunk_position.y * CHUNK_HEIGHT);

            vertical_scale = 64;
            horizontal_scale = 245;
            noise_value = glm::perlin(glm::vec2(x_position / horizontal_scale, z_position / horizontal_scale));
            noise_value *= noise_value;

            surface_y += vertical_scale + vertical_scale * noise_value - static_cast<float>(chunk_position.y * CHUNK_HEIGHT);

            for (int y = 0; y <= static_cast<int>(std::round(surface_y)) && y < CHUNK_HEIGHT; y++) {
            // for (int y = 0; y <= 5; y++) {
                set(x, y, z, {1});
            }
        }
    }
}


Block Chunk::get(int block_x, int block_y, int block_z) const {
    return blocks[block_x * CHUNK_SIZE * CHUNK_HEIGHT + block_y * CHUNK_SIZE + block_z];
}

void Chunk::set(int block_x, int block_y, int block_z, Block block) {
    blocks[block_x * CHUNK_SIZE * CHUNK_HEIGHT + block_y * CHUNK_SIZE + block_z] = block;
}
