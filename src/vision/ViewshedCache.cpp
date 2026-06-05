#include "ViewshedCache.h"
#include <iostream>
#include <chrono>

namespace tactical {

void ViewshedCache::precompute(const VoxelGrid& grid, const RaycastEngine& raycaster) {
    auto start_time = std::chrono::high_resolution_clock::now();

    width_ = grid.getWidth();
    height_ = grid.getHeight();
    depth_ = grid.getDepth();
    
    size_t total_voxels = static_cast<size_t>(width_) * height_ * depth_;
    cache_.assign(total_voxels, 1.0f); // Default to fully exposed (1.0)

    size_t computed_count = 0;

    for (uint32_t x = 0; x < width_; ++x) {
        for (uint32_t y = 0; y < height_; ++y) {
            for (uint32_t z = 0; z < depth_; ++z) {
                uint8_t tag = grid.get(x, y, z);
                
                // Only non-solid voxels can be exposure nodes
                if (!grid.isSolid(tag)) {
                    float exp = raycaster.calculateExposure(grid, x, y, z);
                    cache_[getIndex(x, y, z)] = exp;
                    computed_count++;
                } else {
                    // Solid voxels are fully covered (0.0 exposure/concealed if inside ground/rock)
                    cache_[getIndex(x, y, z)] = 0.0f;
                }
            }
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;
    
    std::cout << "Viewshed cache precomputed: " << computed_count 
              << " active nodes in " << duration.count() << " ms" << std::endl;
}

float ViewshedCache::getExposure(uint32_t x, uint32_t y, uint32_t z) const {
    if (x >= width_ || y >= height_ || z >= depth_ || cache_.empty()) {
        return 1.0f; // Default out-of-bounds to exposed
    }
    return cache_[getIndex(x, y, z)];
}

} // namespace tactical
