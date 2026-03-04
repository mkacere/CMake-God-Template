add_library(project_warnings INTERFACE)

target_compile_options(project_warnings
        INTERFACE
        # ── Debug: GCC / Clang (not clang-cl) ──────────────────────────────
        $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<NOT:$<BOOL:${MSVC}>>,$<CONFIG:Debug>>:
        -O0 -g3 -ggdb -fno-omit-frame-pointer
        >
        # ── Debug: MSVC and clang-cl ────────────────────────────────────────
        $<$<AND:$<BOOL:${MSVC}>,$<CONFIG:Debug>>:
        /Od /Zi
        >

        # ── Release: GCC / Clang (not clang-cl) ────────────────────────────
        $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<NOT:$<BOOL:${MSVC}>>,$<CONFIG:Release>>:
        -O3 -DNDEBUG -march=native
        >
        # ── Release: MSVC and clang-cl ──────────────────────────────────────
        $<$<AND:$<BOOL:${MSVC}>,$<CONFIG:Release>>:
        /O2 /DNDEBUG
        >

        # ── Warnings: GCC / Clang (not clang-cl) ───────────────────────────
        $<$<AND:$<CXX_COMPILER_ID:GNU,Clang,AppleClang>,$<NOT:$<BOOL:${MSVC}>>>:
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion
        -Wnull-dereference -Wdouble-promotion -Wformat=2 -Wimplicit-fallthrough
        -Woverloaded-virtual -Wnon-virtual-dtor -Wold-style-cast -Wcast-align
        -Wunused -Wmisleading-indentation
        >
        $<$<AND:$<CXX_COMPILER_ID:GNU>,$<NOT:$<BOOL:${MSVC}>>>:
        -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wuseless-cast
        >
        # ── Warnings: MSVC and clang-cl ─────────────────────────────────────
        $<$<BOOL:${MSVC}>:
        /W4 /permissive-
        >
)