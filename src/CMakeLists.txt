# ── Add each module ─────────────────────────────────────────────────────────
add_subdirectory(core)
add_subdirectory(utils)

# ── Umbrella target that pulls in all modules ───────────────────────────────
add_library(MyProject_All INTERFACE)
add_library(MyProject::All ALIAS MyProject_All)

target_link_libraries(MyProject_All
    INTERFACE
        MyProject::Core
        MyProject::Utils
)
