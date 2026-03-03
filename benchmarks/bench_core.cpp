#include <myproject/core/data_processor.hpp>
#include <myproject/utils/math_utils.hpp>

#include <benchmark/benchmark.h>

#include <random>
#include <vector>

static auto make_data(std::size_t n) -> std::vector<double> {
    std::mt19937 rng{42};
    std::uniform_real_distribution<double> dist(0.0, 1000.0);
    std::vector<double> v(n);
    std::ranges::generate(v, [&] { return dist(rng); });
    return v;
}

// ── DataProcessor benchmarks ───────────────────────────────────────────────

static void BM_AddBatch(benchmark::State& state) {
    auto data = make_data(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        myproject::core::DataProcessor dp{"bench"};
        dp.add_batch(data);
        benchmark::DoNotOptimize(dp.count());
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}
BENCHMARK(BM_AddBatch)->RangeMultiplier(10)->Range(100, 1'000'000);

static void BM_Mean(benchmark::State& state) {
    auto data = make_data(static_cast<std::size_t>(state.range(0)));
    myproject::core::DataProcessor dp{"bench"};
    dp.add_batch(data);
    for (auto _ : state) {
        benchmark::DoNotOptimize(dp.mean());
    }
}
BENCHMARK(BM_Mean)->RangeMultiplier(10)->Range(100, 1'000'000);

static void BM_SortedData(benchmark::State& state) {
    auto data = make_data(static_cast<std::size_t>(state.range(0)));
    myproject::core::DataProcessor dp{"bench"};
    dp.add_batch(data);
    for (auto _ : state) {
        benchmark::DoNotOptimize(dp.sorted_data());
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}
BENCHMARK(BM_SortedData)->RangeMultiplier(10)->Range(100, 100'000);

// ── Utils benchmarks ───────────────────────────────────────────────────────

static void BM_UtilsMean(benchmark::State& state) {
    auto data = make_data(static_cast<std::size_t>(state.range(0)));
    for (auto _ : state) {
        benchmark::DoNotOptimize(myproject::utils::mean<double>(data));
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}
BENCHMARK(BM_UtilsMean)->RangeMultiplier(10)->Range(10, 1'000'000);

static void BM_UtilsSorted(benchmark::State& state) {
    auto data = make_data(static_cast<std::size_t>(state.range(0)));
    std::vector<int> idata(data.begin(), data.end());
    for (auto _ : state) {
        benchmark::DoNotOptimize(myproject::utils::sorted(idata));
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}
BENCHMARK(BM_UtilsSorted)->RangeMultiplier(10)->Range(10, 100'000);

BENCHMARK_MAIN();
