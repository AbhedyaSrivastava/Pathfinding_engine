#include "VoxelGrid.h"

namespace tactical {

VoxelGrid::VoxelGrid(uint32_t width, uint32_t height, uint32_t depth,
                     float voxel_size, std::array<float, 3> origin,
                     const uint8_t* data)
    : width_(width), height_(height), depth_(depth),
      voxel_size_(voxel_size), origin_(origin), data_(data) {}

std::vector<std::array<uint32_t, 3>> VoxelGrid::getNeighbors(uint32_t x, uint32_t y, uint32_t z) const {
    std::vector<std::array<uint32_t, 3>> neighbors;
    neighbors.reserve(26);

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dz = -1; dz <= 1; ++dz) {
                if (dx == 0 && dy == 0 && dz == 0) continue;

                int nx = static_cast<int>(x) + dx;
                int ny = static_cast<int>(y) + dy;
                int nz = static_cast<int>(z) + dz;

                if (nx >= 0 && nx < static_cast<int>(width_) &&
                    ny >= 0 && ny < static_cast<int>(height_) &&
                    nz >= 0 && nz < static_cast<int>(depth_)) {
                    
                    uint32_t unx = static_cast<uint32_t>(nx);
                    uint32_t uny = static_cast<uint32_t>(ny);
                    uint32_t unz = static_cast<uint32_t>(nz);

                    if (isWalkable(unx, uny, unz)) {
                        neighbors.push_back({unx, uny, unz});
                    }
                }
            }
        }
    }
    return neighbors;
}

} // namespace tactical
