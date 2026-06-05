#pragma once

#include <cstdint>
#include <array>
#include <vector>
#include <cstddef>

namespace tactical {

class VoxelGrid {
public:
    VoxelGrid(uint32_t width, uint32_t height, uint32_t depth,
              float voxel_size, std::array<float, 3> origin,
              const uint8_t* data);
    ~VoxelGrid() = default;

    // Bounds checking
    bool isValid(uint32_t x, uint32_t y, uint32_t z) const {
        return (x < width_ && y < height_ && z < depth_);
    }

    // Flat array index
    size_t getIndex(uint32_t x, uint32_t y, uint32_t z) const {
        return static_cast<size_t>(x) * height_ * depth_ + static_cast<size_t>(y) * depth_ + z;
    }

    // Accessors
    uint8_t get(uint32_t x, uint32_t y, uint32_t z) const {
        if (!isValid(x, y, z)) return 0; // Air for out-of-bounds
        return data_[getIndex(x, y, z)];
    }

    // Classification helpers
    bool isSolid(uint8_t tag) const {
        return (tag == 2 || tag == 3); // Rock (2) or Ground (3)
    }

    bool isWalkable(uint32_t x, uint32_t y, uint32_t z) const {
        if (!isValid(x, y, z)) return false;
        uint8_t tag = get(x, y, z);
        // Walkable voxels are Air (0) or Foliage (1)
        if (tag != 0 && tag != 1) return false;
        
        // Supported by Ground or Rock underneath
        if (y > 0) {
            uint8_t below = get(x, y - 1, z);
            return isSolid(below);
        }
        return true; // y == 0 acts as default floor
    }

    // Raycast transparency check (foliage is semi-blocking or conceals, but does it block line of sight?)
    // In our system, foliage or rock/ground blocks the "clear sky" line of sight to conceal you.
    bool isOpaque(uint8_t tag) const {
        return (tag == 1 || tag == 2 || tag == 3); // Foliage, Rock, Ground block line of sight to sky
    }

    // Graph neighbors
    std::vector<std::array<uint32_t, 3>> getNeighbors(uint32_t x, uint32_t y, uint32_t z) const;

    // Getters
    uint32_t getWidth() const { return width_; }
    uint32_t getHeight() const { return height_; }
    uint32_t getDepth() const { return depth_; }
    float getVoxelSize() const { return voxel_size_; }
    const std::array<float, 3>& getOrigin() const { return origin_; }

private:
    uint32_t width_;
    uint32_t height_;
    uint32_t depth_;
    float voxel_size_;
    std::array<float, 3> origin_;
    const uint8_t* data_;
};

} // namespace tactical
