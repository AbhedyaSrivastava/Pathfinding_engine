#pragma once

#include <string>
#include <vector>
#include <array>

namespace tactical {

struct PathRequest {
    std::string request_id;
    std::array<uint32_t, 3> start;
    std::array<uint32_t, 3> goal;
    float w1 = 1.0f;
    float w2 = 1.0f;
    float w3 = 1.0f;
};

struct PathResponse {
    std::string request_id;
    std::string status; // "ok" or "error"
    std::string error_message;
    std::vector<std::array<uint32_t, 3>> path;
    float cost = 0.0f;
    float exposure_score = 0.0f;
    float solve_ms = 0.0f;
};

} // namespace tactical
