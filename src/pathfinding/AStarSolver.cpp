#include "AStarSolver.h"
#include "CostFunction.h"
#include <queue>
#include <limits>
#include <chrono>
#include <algorithm>
#include <iostream>

namespace tactical {

struct AStarNode {
    uint32_t x, y, z;
    float f_score;

    // Min-heap comparator
    bool operator>(const AStarNode& other) const {
        return f_score > other.f_score;
    }
};

PathResult AStarSolver::solve(const VoxelGrid& grid,
                              const ViewshedCache& viewshed,
                              const std::array<uint32_t, 3>& start,
                              const std::array<uint32_t, 3>& goal,
                              float w1, float w2, float w3) const {
    auto start_time = std::chrono::high_resolution_clock::now();
    PathResult result;

    uint32_t w = grid.getWidth();
    uint32_t h = grid.getHeight();
    uint32_t d = grid.getDepth();
    float voxel_size = grid.getVoxelSize();

    // Check bounds
    if (!grid.isValid(start[0], start[1], start[2]) || !grid.isValid(goal[0], goal[1], goal[2])) {
        auto end_time = std::chrono::high_resolution_clock::now();
        result.solve_time_ms = std::chrono::duration<double, std::milli>(end_time - start_time).count();
        result.success = false;
        return result;
    }

    // Start coordinates equal to goal check
    if (start == goal) {
        auto end_time = std::chrono::high_resolution_clock::now();
        result.solve_time_ms = std::chrono::duration<double, std::milli>(end_time - start_time).count();
        result.success = true;
        result.path = {start};
        result.total_cost = 0.0f;
        return result;
    }

    size_t total_nodes = static_cast<size_t>(w) * h * d;
    
    // Flat vectors for fast A* allocations
    std::vector<float> g_score(total_nodes, std::numeric_limits<float>::infinity());
    std::vector<size_t> came_from(total_nodes, std::numeric_limits<size_t>::max());

    std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> open_set;

    size_t start_idx = grid.getIndex(start[0], start[1], start[2]);
    g_score[start_idx] = 0.0f;

    float h_start = calculateHeuristic(start[0], start[1], start[2], goal[0], goal[1], goal[2], w1, voxel_size);
    open_set.push({start[0], start[1], start[2], h_start});

    bool found = false;

    while (!open_set.empty()) {
        AStarNode current = open_set.top();
        open_set.pop();

        size_t current_idx = grid.getIndex(current.x, current.y, current.z);

        // If we found a cheaper way to current, skip this queue entry
        float current_h = calculateHeuristic(current.x, current.y, current.z, goal[0], goal[1], goal[2], w1, voxel_size);
        if (current.f_score > g_score[current_idx] + current_h + 1e-4f) {
            continue;
        }

        if (current.x == goal[0] && current.y == goal[1] && current.z == goal[2]) {
            found = true;
            break;
        }

        // Retrieve and evaluate the 26 adjacent neighbors
        auto neighbors = grid.getNeighbors(current.x, current.y, current.z);
        for (const auto& neighbor : neighbors) {
            uint32_t nx = neighbor[0];
            uint32_t ny = neighbor[1];
            uint32_t nz = neighbor[2];
            size_t neighbor_idx = grid.getIndex(nx, ny, nz);

            float exp_val = viewshed.getExposure(nx, ny, nz);
            float step_cost = calculateTransitionCost(
                current.x, current.y, current.z,
                nx, ny, nz,
                exp_val,
                w1, w2, w3,
                voxel_size
            );

            float tentative_g = g_score[current_idx] + step_cost;
            if (tentative_g < g_score[neighbor_idx]) {
                came_from[neighbor_idx] = current_idx;
                g_score[neighbor_idx] = tentative_g;
                float h_score = calculateHeuristic(nx, ny, nz, goal[0], goal[1], goal[2], w1, voxel_size);
                open_set.push({nx, ny, nz, tentative_g + h_score});
            }
        }
    }

    if (found) {
        result.success = true;
        size_t goal_idx = grid.getIndex(goal[0], goal[1], goal[2]);
        result.total_cost = g_score[goal_idx];

        // Reconstruct path backward
        size_t curr = goal_idx;
        while (curr != std::numeric_limits<size_t>::max()) {
            size_t temp = curr;
            uint32_t x = static_cast<uint32_t>(temp / (h * d));
            temp %= (h * d);
            uint32_t y = static_cast<uint32_t>(temp / d);
            uint32_t z = static_cast<uint32_t>(temp % d);

            result.path.push_back({x, y, z});

            if (curr == start_idx) {
                break;
            }
            curr = came_from[curr];
        }
        std::reverse(result.path.begin(), result.path.end());
    } else {
        result.success = false;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    result.solve_time_ms = std::chrono::duration<double, std::milli>(end_time - start_time).count();

    return result;
}

} // namespace tactical
