#include "grid/BinaryLoader.h"
#include "grid/VoxelGrid.h"
#include "vision/RaycastEngine.h"
#include "vision/ViewshedCache.h"
#include "api/WebSocketServer.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    // Default to the generated output file from Project 1
    std::string filepath = "../terrain_classifier/output/voxel_grid.bin";
    if (argc > 1) {
        filepath = argv[1];
    }

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "Tactical Route Planner & Concealment Engine v1.0" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << "Attempting to load voxel grid from: " << filepath << std::endl;

    tactical::BinaryLoader loader;
    if (!loader.load(filepath)) {
        std::cerr << "[Error] Failed to load voxel grid binary dataset." << std::endl;
        return 1;
    }

    const auto& header = loader.getHeader();
    tactical::VoxelGrid grid(
        header.width, header.height, header.depth,
        header.voxel_size, header.origin,
        loader.getVoxelData()
    );

    std::cout << "[Success] Voxel grid mmap successful!" << std::endl;
    std::cout << "  Dimensions: " << grid.getWidth() << "x" << grid.getHeight() << "x" << grid.getDepth() << std::endl;
    std::cout << "  Voxel Size: " << grid.getVoxelSize() << " meters" << std::endl;
    std::cout << "  Origin:     (" << grid.getOrigin()[0] << ", " << grid.getOrigin()[1] << ", " << grid.getOrigin()[2] << ")" << std::endl;

    // Precomputing the viewshed cache
    std::cout << "Precomputing Viewshed Exposure Cache..." << std::endl;
    tactical::RaycastEngine raycaster;
    tactical::ViewshedCache viewshed;
    viewshed.precompute(grid, raycaster);

    // Bootstrap and start the WebSocket and HTTP API server
    uint16_t port = 8080;
    tactical::WebSocketServer server(grid, viewshed);
    server.start(port);

    return 0;
}
