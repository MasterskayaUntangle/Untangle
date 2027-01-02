# Общая статическая библиотека проекта.

add_library(common_lib STATIC
    game/edge.h
    game/graph.h
    game/graph.cpp
    game/level_generator.h
    game/level_generator.cpp
    game/node.h 
    game/untangle_engine.h 
    logging/logger.h
    logging/logger.cpp  
    math/geometry.h 
    math/geometry.cpp 
    math/point2d.h
    math/vec2.h
    math/vec2.cpp
    protocol/frame_codec.h
    protocol/messages.h
    protocol/packet_types.h
    protocol/serializer.h
)

target_include_directories(common_lib PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(common_lib PUBLIC
    project_warnings
    Boost::headers  # asio (header-only)
    Threads::Threads
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)

if(WIN32) 
    target_link_libraries(common_lib PUBLIC ws2_32 mswsock) 
endif()
