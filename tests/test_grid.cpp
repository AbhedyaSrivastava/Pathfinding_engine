#include "grid/VoxelGrid.h"
#include <cassert>
#include <iostream>
#include <array>

int main() {
    std::cout << "Running VoxelGrid tests..." << std::endl;

    // Create a 3x3x3 grid
    // W=3, H=3, D=3
    // Size = 27
    uint8_t data[27] = {0};
    
    // Set ground at y=0
    for (uint32_t x = 0; x < 3; ++x) {
        for (uint32_t z = 0; z < 3; ++z) {
            data[x * 9 + 0 * 3 + z] = 3; // Ground (Tag 3)
        }
    }
    
    // Set foliage at (1, 1, 1)
    // Index: 1*9 + 1*3 + 1 = 13
    data[13] = 1; // Foliage (Tag 1)
    
    // Set rock at (2, 0, 2)
    // Index: 2*9 + 0*3 + 2 = 20
    data[20] = 2; // Rock (Tag 2)
    
    std::array<float, 3> origin = {0.0f, 0.0f, 0.0f};
    float voxel_size = 1.0f;
    
    tactical::VoxelGrid grid(3, 3, 3, voxel_size, origin, data);
    
    // Verify sizes
    assert(grid.getWidth() == 3);
    assert(grid.getHeight() == 3);
    assert(grid.getDepth() == 3);
    
    // Verify get
    assert(grid.get(0, 0, 0) == 3);
    assert(grid.get(1, 1, 1) == 1);
    assert(grid.get(2, 0, 2) == 2);
    assert(grid.get(2, 2, 2) == 0); // Air
    
    // Verify bounds checking
    assert(grid.isValid(0, 0, 0));
    assert(!grid.isValid(3, 0, 0));
    assert(!grid.isValid(0, 3, 0));
    assert(!grid.isValid(0, 0, 3));
    assert(grid.get(3, 0, 0) == 0); // Safe return Air for invalid coords
    
    // Verify classification
    assert(grid.isSolid(2));
    assert(grid.isSolid(3));
    assert(!grid.isSolid(1));
    assert(!grid.isSolid(0));
    
    assert(grid.isOpaque(1));
    assert(grid.isOpaque(2));
    assert(grid.isOpaque(3));
    assert(!grid.isOpaque(0));
    assert(!grid.isOpaque(4));
    
    // Verify walkability
    // Node at (1, 1, 1) is Foliage, supported by Ground (1, 0, 1) below. Walkable.
    assert(grid.isWalkable(1, 1, 1));
    // Node at (1, 0, 1) is Ground itself. Not walkable.
    assert(!grid.isWalkable(1, 0, 1));
    // Node at (1, 2, 1) is Air, supported by Foliage (1, 1, 1) below which is not solid. Not walkable.
    assert(!grid.isWalkable(1, 2, 1));
    
    // Verify neighbors query
    auto neighbors = grid.getNeighbors(1, 1, 1);
    // Walkable nodes in 3x3x3:
    // (0,1,0), (0,1,1), (0,1,2), (1,1,0), (1,1,1), (1,1,2), (2,1,0), (2,1,1), (2,1,2) are all walkable
    // because they are Y=1 (Air/Foliage) supported by Ground/Rock at Y=0.
    // So (1,1,1) neighbors should include all of them except itself (1,1,1).
    // Total walkable neighbors should be 8 (all adjacent nodes at Y=1).
    assert(neighbors.size() == 8);
    
    std::cout << "All VoxelGrid tests passed!" << std::endl;
    return 0;
}
