#pragma once

#include "grid/VoxelGrid.h"
#include "RaycastEngine.h"
#include <vector>

namespace tactical {

class ViewshedCache {
public:
    ViewshedCache() = default;
    ~ViewshedCache() = default;

    // Precomputes exposure values for all walkable voxels in the grid
    void precompute(const VoxelGrid& grid, const RaycastEngine& raycaster);

    // Gets the exposure value for a voxel. Returns 1.0 (fully exposed) for out-of-bounds
    float getExposure(uint32_t x, uint32_t y, uint32_t z) const;

    // Checks if the cache has been populated
    bool isReady() const { return !cache_.empty(); }

    const std::vector<float>& getRawCache() const { return cache_; }

private:
    uint32_t width_ = 0;
    uint32_t height_ = 0;
    uint32_t depth_ = 0;
    std::vector<float> cache_;

    size_t getIndex(uint32_t x, uint32_t y, uint32_t z) const {
        return static_cast<size_t>(x) * height_ * depth_ + static_cast<size_t>(y) * depth_ + z;
    }
};

} // namespace tactical
