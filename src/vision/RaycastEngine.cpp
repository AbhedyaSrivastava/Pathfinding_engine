#include "RaycastEngine.h"
#include <cmath>
#include <limits>
#include <algorithm>

namespace tactical {

bool RaycastEngine::castRay(const VoxelGrid& grid, 
                            const Eigen::Vector3f& start, 
                            const Eigen::Vector3f& direction) const {
    float voxel_size = grid.getVoxelSize();
    const auto& origin = grid.getOrigin();
    
    // Transform start position into grid space
    Eigen::Vector3f grid_start = (start - Eigen::Vector3f(origin[0], origin[1], origin[2])) / voxel_size;
    Eigen::Vector3f grid_dir = direction.normalized();

    int w = static_cast<int>(grid.getWidth());
    int h = static_cast<int>(grid.getHeight());
    int d = static_cast<int>(grid.getDepth());

    // Starting voxel coordinates
    int x = static_cast<int>(std::floor(grid_start.x()));
    int y = static_cast<int>(std::floor(grid_start.y()));
    int z = static_cast<int>(std::floor(grid_start.z()));

    // If starting voxel is out of bounds, no intersection inside grid
    if (x < 0 || x >= w || y < 0 || y >= h || z < 0 || z >= d) {
        return false;
    }

    // Step directions (-1, 0, 1)
    int stepX = (grid_dir.x() > 0) ? 1 : ((grid_dir.x() < 0) ? -1 : 0);
    int stepY = (grid_dir.y() > 0) ? 1 : ((grid_dir.y() < 0) ? -1 : 0);
    int stepZ = (grid_dir.z() > 0) ? 1 : ((grid_dir.z() < 0) ? -1 : 0);

    constexpr float INF = std::numeric_limits<float>::infinity();
    float tMaxX = INF, tMaxY = INF, tMaxZ = INF;
    float tDeltaX = INF, tDeltaY = INF, tDeltaZ = INF;

    if (stepX != 0) {
        float voxelBoundaryX = (stepX > 0) ? (x + 1) : x;
        tMaxX = (voxelBoundaryX - grid_start.x()) / grid_dir.x();
        tDeltaX = std::abs(1.0f / grid_dir.x());
    }
    if (stepY != 0) {
        float voxelBoundaryY = (stepY > 0) ? (y + 1) : y;
        tMaxY = (voxelBoundaryY - grid_start.y()) / grid_dir.y();
        tDeltaY = std::abs(1.0f / grid_dir.y());
    }
    if (stepZ != 0) {
        float voxelBoundaryZ = (stepZ > 0) ? (z + 1) : z;
        tMaxZ = (voxelBoundaryZ - grid_start.z()) / grid_dir.z();
        tDeltaZ = std::abs(1.0f / grid_dir.z());
    }

    // Traverse the voxel grid
    while (true) {
        if (tMaxX < tMaxY) {
            if (tMaxX < tMaxZ) {
                x += stepX;
                if (x < 0 || x >= w) break;
                tMaxX += tDeltaX;
            } else {
                z += stepZ;
                if (z < 0 || z >= d) break;
                tMaxZ += tDeltaZ;
            }
        } else {
            if (tMaxY < tMaxZ) {
                y += stepY;
                if (y < 0 || y >= h) break;
                tMaxY += tDeltaY;
            } else {
                z += stepZ;
                if (z < 0 || z >= d) break;
                tMaxZ += tDeltaZ;
            }
        }

        // Check if the current voxel is opaque
        uint8_t tag = grid.get(static_cast<uint32_t>(x), static_cast<uint32_t>(y), static_cast<uint32_t>(z));
        if (grid.isOpaque(tag)) {
            return true; // Hit!
        }
    }

    return false; // Escaped the voxel grid boundaries (hit the sky)
}

float RaycastEngine::calculateExposure(const VoxelGrid& grid, 
                                       uint32_t x, 
                                       uint32_t y, 
                                       uint32_t z) const {
    float voxel_size = grid.getVoxelSize();
    const auto& origin = grid.getOrigin();

    // Start point is the center of the voxel in world coordinates
    Eigen::Vector3f start(
        origin[0] + (static_cast<float>(x) + 0.5f) * voxel_size,
        origin[1] + (static_cast<float>(y) + 0.5f) * voxel_size,
        origin[2] + (static_cast<float>(z) + 0.5f) * voxel_size
    );

    // List of 9 vectors pointing upwards
    static const std::array<Eigen::Vector3f, 9> dirs = {{
        Eigen::Vector3f(0.0f, 1.0f, 0.0f),    // Straight Up
        Eigen::Vector3f(1.0f, 2.0f, 0.0f),    // East
        Eigen::Vector3f(-1.0f, 2.0f, 0.0f),   // West
        Eigen::Vector3f(0.0f, 2.0f, 1.0f),    // North
        Eigen::Vector3f(0.0f, 2.0f, -1.0f),   // South
        Eigen::Vector3f(1.0f, 2.0f, 1.0f),    // North-East
        Eigen::Vector3f(-1.0f, 2.0f, 1.0f),   // North-West
        Eigen::Vector3f(1.0f, 2.0f, -1.0f),   // South-East
        Eigen::Vector3f(-1.0f, 2.0f, -1.0f)   // South-West
    }};

    int blocked_count = 0;
    for (const auto& d : dirs) {
        if (castRay(grid, start, d)) {
            blocked_count++;
        }
    }

    // Exposure = 1.0 - (fraction of blocked rays)
    // If all rays are blocked, exposure is 0.0 (fully concealed).
    // If all rays are clear, exposure is 1.0 (fully exposed).
    return 1.0f - (static_cast<float>(blocked_count) / dirs.size());
}

} // namespace tactical
