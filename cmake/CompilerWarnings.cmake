# ── Reusable warning + optimization target ──────────────────────────────────
add_library(project_warnings INTERFACE)

target_compile_options(project_warnings
    INTERFACE
        # ── Debug-only flags ────────────────────────────────────────────────
        $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<CONFIG:Debug>>:
            -O0 -g3 -ggdb -fno-omit-frame-pointer
        >
        $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<CONFIG:Debug>>:
            /Od /Zi /RTC1
        >

        # ── Release-only flags ──────────────────────────────────────────────
        $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<CONFIG:Release>>:
            -O3 -DNDEBUG -march=native
        >
        $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<CONFIG:Release>>:
            /O2 /GL /DNDEBUG
        >

        # ── Always-on warnings ─────────────────────────────────────────────
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:
            -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
            -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough
            -Woverloaded-virtual -Wnon-virtual-dtor -Wold-style-cast -Wcast-align
            -Wunused -Wmisleading-indentation
        >
        $<$<CXX_COMPILER_ID:GNU>:
            -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wuseless-cast
        >
        $<$<CXX_COMPILER_ID:MSVC>:
            /W4 /permissive- /w14640 /w14826 /w14928
        >
)
