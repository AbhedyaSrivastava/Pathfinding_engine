#pragma once

#include "grid/VoxelGrid.h"
#include "vision/ViewshedCache.h"
#include <vector>
#include <array>

namespace tactical {

struct PathResult {
    bool success = false;
    std::vector<std::array<uint32_t, 3>> path;
    float total_cost = 0.0f;
    double solve_time_ms = 0.0f;
};

class AStarSolver {
public:
    AStarSolver() = default;
    ~AStarSolver() = default;

    // Runs A* pathfinding on the 3D voxel grid.
    // Returns a PathResult containing the path vertices, total cost, and solve time.
    PathResult solve(const VoxelGrid& grid,
                     const ViewshedCache& viewshed,
                     const std::array<uint32_t, 3>& start,
                     const std::array<uint32_t, 3>& goal,
                     float w1, float w2, float w3) const;
};

} // namespace tactical
