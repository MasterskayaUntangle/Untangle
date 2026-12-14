# Общая статическая библиотека проекта.

add_library(common_lib STATIC
game/edge.h
game/graph.h
game/level_generator.h
game/node.h 
game/untangle_engine.h 
logging/logger.h 
math/geometry.h 
math/point2d.h 
math/vec2.h 
math/vec2.cpp
protocol/frame_codec.h 
)

target_include_directories(common_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_link_libraries(common_lib PUBLIC
    Boost::headers  # asio (header-only)
    Threads::Threads
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)
