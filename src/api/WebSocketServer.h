#pragma once

#include "grid/VoxelGrid.h"
#include "vision/ViewshedCache.h"
#include "pathfinding/AStarSolver.h"
#include <cstdint>

namespace tactical {

class WebSocketServer {
public:
    WebSocketServer(const VoxelGrid& grid, const ViewshedCache& viewshed);
    ~WebSocketServer() = default;

    // Disable copy/move semantics for the server instance
    WebSocketServer(const WebSocketServer&) = delete;
    WebSocketServer& operator=(const WebSocketServer&) = delete;

    // Starts the API server (blocking call)
    void start(uint16_t port);

private:
    const VoxelGrid& grid_;
    const ViewshedCache& viewshed_;
    AStarSolver solver_;
};

} // namespace tactical
