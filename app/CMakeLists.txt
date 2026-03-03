add_executable(myproject_app main.cpp)

target_link_libraries(myproject_app
    PRIVATE
        MyProject::All
        project_warnings
        project_sanitizers
)
