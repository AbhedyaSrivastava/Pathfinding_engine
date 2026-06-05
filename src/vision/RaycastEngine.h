#pragma once

#include "grid/VoxelGrid.h"
#include <Eigen/Dense>

namespace tactical {

class RaycastEngine {
public:
    RaycastEngine() = default;
    ~RaycastEngine() = default;

    // Casts a ray from start to check if it hits any opaque voxel in the grid.
    // Returns true if an intersection occurs, false if it reaches the sky/grid boundary.
    bool castRay(const VoxelGrid& grid, 
                 const Eigen::Vector3f& start, 
                 const Eigen::Vector3f& direction) const;

    // Calculates the sky exposure for a specific coordinate (x, y, z) by casting
    // a set of rays pointing upwards (cone/hemisphere).
    // Returns a float from 0.0 (fully concealed/blocked) to 1.0 (fully exposed).
    float calculateExposure(const VoxelGrid& grid, 
                            uint32_t x, 
                            uint32_t y, 
                            uint32_t z) const;
};

} // namespace tactical
