add_executable(myproject_benchmarks
    bench_core.cpp
)

target_link_libraries(myproject_benchmarks
    PRIVATE
        MyProject::All
        project_warnings
        benchmark::benchmark
        benchmark::benchmark_main
)
