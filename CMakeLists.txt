cmake_minimum_required(VERSION 3.15)
project(pathfinding_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add Homebrew prefix path for Apple Silicon macOS
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

# Try to find packages
find_package(Eigen3 REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Crow REQUIRED)

# If Crow pkg-config or config is not found, print diagnostic info
if(NOT Crow_FOUND)
    message(FATAL_ERROR "Crow C++ framework not found. Make sure 'brew install crow' completed successfully.")
endif()

# Source files
set(SOURCES
    main.cpp
    src/grid/VoxelGrid.cpp
    src/grid/BinaryLoader.cpp
    src/vision/RaycastEngine.cpp
    src/vision/ViewshedCache.cpp
    src/pathfinding/AStarSolver.cpp
    src/api/WebSocketServer.cpp
)

# Header files (for IDE visibility)
set(HEADERS
    src/grid/VoxelGrid.h
    src/grid/BinaryLoader.h
    src/vision/RaycastEngine.h
    src/vision/ViewshedCache.h
    src/pathfinding/AStarSolver.h
    src/pathfinding/CostFunction.h
    src/api/WebSocketServer.h
    src/api/MessageSchema.h
)

# Create executable
add_executable(pathfinding_engine ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(pathfinding_engine PRIVATE
    src
    ${EIGEN3_INCLUDE_DIR}
)

# Link libraries
target_link_libraries(pathfinding_engine PRIVATE
    Eigen3::Eigen
    nlohmann_json::nlohmann_json
    Crow::Crow
)

# Enable compiler optimizations
if(MSVC)
    target_compile_options(pathfinding_engine PRIVATE /O2 /W4)
else()
    target_compile_options(pathfinding_engine PRIVATE -O3 -Wall -Wextra)
endif()

# Build tests and benchmarks
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    
    # Grid tests
    add_executable(test_grid 
        tests/test_grid.cpp 
        src/grid/VoxelGrid.cpp 
        src/grid/BinaryLoader.cpp
    )
    target_include_directories(test_grid PRIVATE src)
    
    # Raycast tests
    add_executable(test_raycast 
        tests/test_raycast.cpp 
        src/grid/VoxelGrid.cpp 
        src/grid/BinaryLoader.cpp
        src/vision/RaycastEngine.cpp
    )
    target_include_directories(test_raycast PRIVATE src ${EIGEN3_INCLUDE_DIR})
    target_link_libraries(test_raycast PRIVATE Eigen3::Eigen)
    
    # A* tests
    add_executable(test_astar 
        tests/test_astar.cpp 
        src/grid/VoxelGrid.cpp 
        src/grid/BinaryLoader.cpp
        src/vision/RaycastEngine.cpp
        src/vision/ViewshedCache.cpp
        src/pathfinding/AStarSolver.cpp
    )
    target_include_directories(test_astar PRIVATE src ${EIGEN3_INCLUDE_DIR})
    target_link_libraries(test_astar PRIVATE Eigen3::Eigen)
    
    # Add tests
    add_test(NAME GridTest COMMAND test_grid)
    add_test(NAME RaycastTest COMMAND test_raycast)
    add_test(NAME AStarTest COMMAND test_astar)
endif()
