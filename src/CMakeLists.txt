add_library(template_project_library_name
    example.cpp
)

target_include_directories(template_project_library_name
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)
