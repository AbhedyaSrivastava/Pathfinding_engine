#pragma once

#include <cmath>

namespace tactical {

// Calculates the Euclidean physical distance between two nodes
inline float calculateDistance(uint32_t x1, uint32_t y1, uint32_t z1,
                               uint32_t x2, uint32_t y2, uint32_t z2,
                               float voxel_size) {
    float dx = static_cast<float>(x1) - static_cast<float>(x2);
    float dy = static_cast<float>(y1) - static_cast<float>(y2);
    float dz = static_cast<float>(z1) - static_cast<float>(z2);
    return std::sqrt(dx * dx + dy * dy + dz * dz) * voxel_size;
}

// Computes transition cost: Cost = (w1 * Delta_d) + (w2 * Delta_h) + (w3 * Exposure * Delta_d)
inline float calculateTransitionCost(uint32_t x1, uint32_t y1, uint32_t z1,
                                     uint32_t x2, uint32_t y2, uint32_t z2,
                                     float exposure_dest,
                                     float w1, float w2, float w3,
                                     float voxel_size) {
    float delta_d = calculateDistance(x1, y1, z1, x2, y2, z2, voxel_size);
    float delta_h = std::abs(static_cast<float>(y1) - static_cast<float>(y2)) * voxel_size;
    
    // Scale exposure by distance traversed in that state
    float exposure_penalty = exposure_dest * delta_d;
    
    return (w1 * delta_d) + (w2 * delta_h) + (w3 * exposure_penalty);
}

// Consistent and admissible heuristic: w1 * Euclidean physical distance to goal
inline float calculateHeuristic(uint32_t x, uint32_t y, uint32_t z,
                                uint32_t goal_x, uint32_t goal_y, uint32_t goal_z,
                                float w1, float voxel_size) {
    return w1 * calculateDistance(x, y, z, goal_x, goal_y, goal_z, voxel_size);
}

} // namespace tactical
