#include "BinaryLoader.h"
#include <iostream>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>

namespace tactical {

BinaryLoader::BinaryLoader() = default;

BinaryLoader::~BinaryLoader() {
    unload();
}

BinaryLoader::BinaryLoader(BinaryLoader&& other) noexcept 
    : header_(other.header_),
      mmap_addr_(other.mmap_addr_),
      file_size_(other.file_size_),
      voxel_data_(other.voxel_data_) {
    other.mmap_addr_ = nullptr;
    other.file_size_ = 0;
    other.voxel_data_ = nullptr;
}

BinaryLoader& BinaryLoader::operator=(BinaryLoader&& other) noexcept {
    if (this != &other) {
        unload();
        header_ = other.header_;
        mmap_addr_ = other.mmap_addr_;
        file_size_ = other.file_size_;
        voxel_data_ = other.voxel_data_;
        
        other.mmap_addr_ = nullptr;
        other.file_size_ = 0;
        other.voxel_data_ = nullptr;
    }
    return *this;
}

bool BinaryLoader::load(const std::string& filepath) {
    unload();

    int fd = ::open(filepath.c_str(), O_RDONLY);
    if (fd < 0) {
        std::cerr << "Failed to open voxel binary file: " << filepath << std::endl;
        return false;
    }

    struct stat sb{};
    if (::fstat(fd, &sb) == -1) {
        std::cerr << "Failed to fstat voxel binary file." << std::endl;
        ::close(fd);
        return false;
    }
    file_size_ = sb.st_size;

    // Minimum size is the header size (33 bytes)
    constexpr size_t HEADER_SIZE = 33;
    if (file_size_ < HEADER_SIZE) {
        std::cerr << "Voxel binary file is too small: " << file_size_ << " bytes." << std::endl;
        ::close(fd);
        return false;
    }

    mmap_addr_ = ::mmap(nullptr, file_size_, PROT_READ, MAP_SHARED, fd, 0);
    ::close(fd); // descriptor can be closed after mmap succeeds

    if (mmap_addr_ == MAP_FAILED) {
        std::cerr << "Failed to mmap voxel binary file." << std::endl;
        mmap_addr_ = nullptr;
        file_size_ = 0;
        return false;
    }

    const uint8_t* ptr = static_cast<const uint8_t*>(mmap_addr_);

    // Safe unaligned reads via memcpy
    std::memcpy(header_.magic, ptr, 4);
    header_.version = ptr[4];
    std::memcpy(&header_.width, ptr + 5, 4);
    std::memcpy(&header_.height, ptr + 9, 4);
    std::memcpy(&header_.depth, ptr + 13, 4);
    std::memcpy(&header_.voxel_size, ptr + 17, 4);
    std::memcpy(&header_.origin[0], ptr + 21, 4);
    std::memcpy(&header_.origin[1], ptr + 25, 4);
    std::memcpy(&header_.origin[2], ptr + 29, 4);

    // Validate magic
    if (std::memcmp(header_.magic, "VOXL", 4) != 0) {
        std::cerr << "Invalid magic bytes in voxel binary: " 
                  << header_.magic[0] << header_.magic[1] 
                  << header_.magic[2] << header_.magic[3] << std::endl;
        unload();
        return false;
    }

    // Set data pointer
    voxel_data_ = ptr + HEADER_SIZE;

    // Verify file size matches dimensions
    size_t expected_data_size = static_cast<size_t>(header_.width) * header_.height * header_.depth;
    if (file_size_ < HEADER_SIZE + expected_data_size) {
        std::cerr << "File size mismatch: got " << file_size_ 
                  << " bytes, expected at least " << (HEADER_SIZE + expected_data_size) 
                  << " bytes (" << header_.width << "x" << header_.height << "x" << header_.depth << ")" << std::endl;
        unload();
        return false;
    }

    return true;
}

void BinaryLoader::unload() {
    if (mmap_addr_ && file_size_ > 0) {
        ::munmap(mmap_addr_, file_size_);
    }
    mmap_addr_ = nullptr;
    file_size_ = 0;
    voxel_data_ = nullptr;
}

} // namespace tactical
