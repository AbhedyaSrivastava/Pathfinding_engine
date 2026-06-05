#include "WebSocketServer.h"
#include "MessageSchema.h"
#include <crow.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <numeric>
#include <exception>

using json = nlohmann::json;

namespace tactical {

WebSocketServer::WebSocketServer(const VoxelGrid& grid, const ViewshedCache& viewshed)
    : grid_(grid), viewshed_(viewshed) {}

void WebSocketServer::start(uint16_t port) {
    crow::SimpleApp app;

    // HTTP Route: Health & Grid info
    CROW_ROUTE(app, "/health")([this]() {
        json j;
        j["status"] = "healthy";
        j["grid"] = {
            {"width", grid_.getWidth()},
            {"height", grid_.getHeight()},
            {"depth", grid_.getDepth()},
            {"voxel_size", grid_.getVoxelSize()},
            {"origin", {grid_.getOrigin()[0], grid_.getOrigin()[1], grid_.getOrigin()[2]}}
        };
        j["cached_nodes"] = viewshed_.getRawCache().size();
        return crow::response(j.dump());
    });

    // HTTP Route: Viewshed cache data
    CROW_ROUTE(app, "/viewshed")([this]() {
        json j = viewshed_.getRawCache();
        
        // Add CORS headers so the local Vite server can fetch it
        crow::response res(j.dump());
        res.add_header("Access-Control-Allow-Origin", "*");
        res.add_header("Access-Control-Allow-Headers", "Content-Type");
        return res;
    });

    // WebSocket Route: Real-time route planning
    CROW_WEBSOCKET_ROUTE(app, "/route")
        .onopen([](crow::websocket::connection& /*conn*/) {
            std::cout << "WebSocket connection established." << std::endl;
        })
        .onclose([](crow::websocket::connection& /*conn*/, const std::string& reason, uint16_t /*status_code*/) {
            std::cout << "WebSocket connection closed: " << reason << std::endl;
        })
        .onmessage([this](crow::websocket::connection& conn, const std::string& data, bool is_binary) {
            if (is_binary) {
                // Return immediately for binary data as the dashboard communicates in JSON text
                return;
            }

            json response_json;
            std::string req_id = "";

            try {
                auto request_json = json::parse(data);
                
                if (request_json.contains("request_id")) {
                    req_id = request_json["request_id"].get<std::string>();
                }
                response_json["request_id"] = req_id;

                // Input validation
                if (!request_json.contains("start") || !request_json.contains("goal") ||
                    !request_json.contains("w1") || !request_json.contains("w2") || !request_json.contains("w3")) {
                    throw std::runtime_error("Missing parameters. Required: start, goal, w1, w2, w3");
                }

                auto start_coords = request_json["start"].get<std::array<uint32_t, 3>>();
                auto goal_coords = request_json["goal"].get<std::array<uint32_t, 3>>();
                float w1 = request_json["w1"].get<float>();
                float w2 = request_json["w2"].get<float>();
                float w3 = request_json["w3"].get<float>();

                // Run the pathfinder solver
                PathResult path_res = solver_.solve(grid_, viewshed_, start_coords, goal_coords, w1, w2, w3);

                if (path_res.success) {
                    response_json["status"] = "ok";
                    response_json["cost"] = path_res.total_cost;
                    response_json["solve_ms"] = path_res.solve_time_ms;

                    // Serialize path coordinates
                    json path_arr = json::array();
                    float total_exposure = 0.0f;
                    
                    for (const auto& node : path_res.path) {
                        path_arr.push_back({node[0], node[1], node[2]});
                        total_exposure += viewshed_.getExposure(node[0], node[1], node[2]);
                    }
                    response_json["path"] = path_arr;
                    
                    // Exposure score average calculation
                    float avg_exposure = path_res.path.empty() ? 0.0f : (total_exposure / path_res.path.size());
                    response_json["exposure_score"] = avg_exposure;
                } else {
                    response_json["status"] = "error";
                    response_json["error_message"] = "Pathfinding failed. Start or Goal may be out of bounds, solid obstacles, or unreachable.";
                }
            } catch (const std::exception& e) {
                response_json["request_id"] = req_id;
                response_json["status"] = "error";
                response_json["error_message"] = std::string("Request error: ") + e.what();
            }

            conn.send_text(response_json.dump());
        });

    std::cout << "Starting C++ Pathfinding WebSocket server on port " << port << "..." << std::endl;
    app.port(port).multithreaded().run();
}

} // namespace tactical
