#include "grid/VoxelGrid.h"
#include "vision/RaycastEngine.h"
#include <cassert>
#include <iostream>
#include <array>

int main() {
    std::cout << "Running RaycastEngine tests..." << std::endl;

    // Create a 5x5x5 grid
    // W=5, H=5, D=5 -> Size = 125
    uint8_t data[125] = {0};
    
    // Fill bottom floor with ground (y=0)
    for (uint32_t x = 0; x < 5; ++x) {
        for (uint32_t z = 0; z < 5; ++z) {
            data[x * 25 + 0 * 5 + z] = 3; // Ground
        }
    }
    
    // Place an opaque rock obstacle at (2, 3, 2)
    // Index = 2 * 25 + 3 * 5 + 2 = 67
    data[67] = 2; // Rock (Tag 2)
    
    std::array<float, 3> origin = {0.0f, 0.0f, 0.0f};
    float voxel_size = 1.0f;
    tactical::VoxelGrid grid(5, 5, 5, voxel_size, origin, data);
    
    tactical::RaycastEngine raycaster;
    
    // Case 1: Cast ray from center of (2, 1, 2) straight up (0, 1, 0)
    // Center world coords = (2.5, 1.5, 2.5)
    // It must hit the Rock block at (2, 3, 2)
    Eigen::Vector3f start(2.5f, 1.5f, 2.5f);
    Eigen::Vector3f dir_up(0.0f, 1.0f, 0.0f);
    bool hit_up = raycaster.castRay(grid, start, dir_up);
    assert(hit_up == true);
    
    // Case 2: Cast ray horizontally east (1, 0, 0)
    // It should escape the grid boundaries (no hit)
    Eigen::Vector3f dir_east(1.0f, 0.0f, 0.0f);
    bool hit_east = raycaster.castRay(grid, start, dir_east);
    assert(hit_east == false);
    
    // Case 3: Verify exposure calculations
    // Voxel at (2, 1, 2) has a rock straight above it, so at least one upward ray is blocked.
    // Exposure should be less than 1.0
    float exp_blocked = raycaster.calculateExposure(grid, 2, 1, 2);
    assert(exp_blocked < 1.0f);
    
    // Voxel at (0, 1, 0) has no obstacles in its upward hemisphere.
    // Exposure should be exactly 1.0 (fully exposed)
    float exp_clear = raycaster.calculateExposure(grid, 0, 1, 0);
    assert(exp_clear == 1.0f);

    std::cout << "All RaycastEngine tests passed!" << std::endl;
    return 0;
}
