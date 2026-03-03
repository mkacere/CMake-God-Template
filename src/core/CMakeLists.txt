file(GLOB CORE_SOURCES "*.cpp")

add_library(MyProject_Core ${CORE_SOURCES})
add_library(MyProject::Core ALIAS MyProject_Core)

target_include_directories(MyProject_Core
    PUBLIC
        ${PROJECT_INCLUDE_DIR}/myproject/core
        ${PROJECT_INCLUDE_DIR}
)

target_link_libraries(MyProject_Core
    PRIVATE
        project_warnings
        project_sanitizers
)
