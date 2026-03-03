file(GLOB UTILS_SOURCES "*.cpp")

add_library(MyProject_Utils ${UTILS_SOURCES})
add_library(MyProject::Utils ALIAS MyProject_Utils)

target_include_directories(MyProject_Utils
    PUBLIC
        ${PROJECT_INCLUDE_DIR}/myproject/utils
        ${PROJECT_INCLUDE_DIR}
)

target_link_libraries(MyProject_Utils
    PRIVATE
        project_warnings
        project_sanitizers
    PUBLIC
        MyProject::Core
)
