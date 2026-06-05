#include "grid/VoxelGrid.h"
#include "vision/ViewshedCache.h"
#include "pathfinding/AStarSolver.h"
#include <cassert>
#include <iostream>
#include <array>

int main() {
    std::cout << "Running AStarSolver tests..." << std::endl;

    // Create a 5x5x5 grid
    // W=5, H=5, D=5 -> Size = 125
    uint8_t data[125] = {0};
    
    // Fill bottom floor with ground (y=0)
    for (uint32_t x = 0; x < 5; ++x) {
        for (uint32_t z = 0; z < 5; ++z) {
            data[x * 25 + 0 * 5 + z] = 3; // Ground
        }
    }
    
    std::array<float, 3> origin = {0.0f, 0.0f, 0.0f};
    float voxel_size = 1.0f;
    
    tactical::VoxelGrid grid(5, 5, 5, voxel_size, origin, data);
    
    // Precompute viewshed
    tactical::RaycastEngine raycaster;
    tactical::ViewshedCache viewshed;
    viewshed.precompute(grid, raycaster);
    
    tactical::AStarSolver solver;
    
    // Case 1: Simple straight path finding on a flat floor
    std::array<uint32_t, 3> start = {0, 1, 0};
    std::array<uint32_t, 3> goal = {4, 1, 4};
    
    auto res = solver.solve(grid, viewshed, start, goal, 1.0f, 1.0f, 0.0f);
    
    std::cout << "Flat path solve time: " << res.solve_time_ms << " ms" << std::endl;
    assert(res.success == true);
    assert(!res.path.empty());
    assert(res.path.front() == start);
    assert(res.path.back() == goal);
    
    // Case 2: Block the path completely with an impenetrable rock wall at x=2, y=1..4, z=0..4
    for (uint32_t y = 1; y < 5; ++y) {
        for (uint32_t z = 0; z < 5; ++z) {
            data[2 * 25 + y * 5 + z] = 2; // Rock wall obstacle
        }
    }
    
    tactical::VoxelGrid blocked_grid(5, 5, 5, voxel_size, origin, data);
    viewshed.precompute(blocked_grid, raycaster);
    
    auto res_blocked = solver.solve(blocked_grid, viewshed, start, goal, 1.0f, 1.0f, 0.0f);
    assert(res_blocked.success == false);
    assert(res_blocked.path.empty());
    
    std::cout << "All AStarSolver tests passed!" << std::endl;
    return 0;
}
