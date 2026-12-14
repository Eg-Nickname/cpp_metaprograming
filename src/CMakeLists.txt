add_library(metaprograming_toy_examples
    type_mapper.cpp
)

add_executable(toy_hand main.cpp)

target_include_directories(metaprograming_toy_examples
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(metaprograming_toy_examples
    PUBLIC
        project_options
)

target_link_libraries(toy_hand
    metaprograming_toy_examples
)
