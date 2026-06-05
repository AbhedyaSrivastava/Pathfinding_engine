#pragma once

#include <string>
#include <cstdint>
#include <array>
#include <cstddef>

namespace tactical {

struct GridHeader {
    char magic[4];
    uint8_t version;
    uint32_t width;
    uint32_t height;
    uint32_t depth;
    float voxel_size;
    std::array<float, 3> origin;
};

class BinaryLoader {
public:
    BinaryLoader();
    ~BinaryLoader();

    // Disable copy semantics
    BinaryLoader(const BinaryLoader&) = delete;
    BinaryLoader& operator=(const BinaryLoader&) = delete;

    // Enable move semantics
    BinaryLoader(BinaryLoader&& other) noexcept;
    BinaryLoader& operator=(BinaryLoader&& other) noexcept;

    bool load(const std::string& filepath);
    void unload();

    const GridHeader& getHeader() const { return header_; }
    const uint8_t* getVoxelData() const { return voxel_data_; }
    size_t getFileSize() const { return file_size_; }

private:
    GridHeader header_{};
    void* mmap_addr_ = nullptr;
    size_t file_size_ = 0;
    const uint8_t* voxel_data_ = nullptr;
};

} // namespace tactical
