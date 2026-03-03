#include <myproject/core/data_processor.hpp>
#include <myproject/utils/math_utils.hpp>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <stdexcept>
#include <vector>

using myproject::core::DataProcessor;

class DataProcessorTest : public testing::Test {
protected:
    DataProcessor dp{"test_processor"};
};

// ── Construction ───────────────────────────────────────────────────────────

TEST_F(DataProcessorTest, StartsEmpty) {
    EXPECT_EQ(dp.count(), 0);
    EXPECT_DOUBLE_EQ(dp.sum(), 0.0);
    EXPECT_EQ(dp.name(), "test_processor");
}

// ── Adding data ────────────────────────────────────────────────────────────

TEST_F(DataProcessorTest, AddSingle) {
    dp.add(42.0);
    EXPECT_EQ(dp.count(), 1);
    EXPECT_DOUBLE_EQ(dp.sum(), 42.0);
}

TEST_F(DataProcessorTest, AddBatch) {
    std::vector<double> batch{1.0, 2.0, 3.0};
    dp.add_batch(batch);
    EXPECT_EQ(dp.count(), 3);
    EXPECT_DOUBLE_EQ(dp.sum(), 6.0);
}

// ── Statistics ─────────────────────────────────────────────────────────────

TEST_F(DataProcessorTest, MeanCalculation) {
    dp.add_batch(std::vector{1.0, 2.0, 3.0, 4.0, 5.0});
    EXPECT_DOUBLE_EQ(dp.mean(), 3.0);
}

TEST_F(DataProcessorTest, MinMax) {
    dp.add_batch(std::vector{5.0, 1.0, 3.0});
    EXPECT_DOUBLE_EQ(dp.min(), 1.0);
    EXPECT_DOUBLE_EQ(dp.max(), 5.0);
}

TEST_F(DataProcessorTest, ThrowsOnEmptyMean) {
    EXPECT_THROW(dp.mean(), std::runtime_error);
}

TEST_F(DataProcessorTest, ThrowsOnEmptyMinMax) {
    EXPECT_THROW(dp.min(), std::runtime_error);
    EXPECT_THROW(dp.max(), std::runtime_error);
}

// ── Sorting ────────────────────────────────────────────────────────────────

TEST_F(DataProcessorTest, SortedData) {
    dp.add_batch(std::vector{5.0, 3.0, 1.0, 4.0, 2.0});
    EXPECT_THAT(dp.sorted_data(), testing::ElementsAre(1.0, 2.0, 3.0, 4.0, 5.0));
}

TEST_F(DataProcessorTest, SortedDoesNotMutate) {
    dp.add_batch(std::vector{3.0, 1.0, 2.0});
    [[maybe_unused]] auto _ = dp.sorted_data();
    EXPECT_EQ(dp.count(), 3);
    EXPECT_DOUBLE_EQ(dp.sum(), 6.0);
}

// ── Clear ──────────────────────────────────────────────────────────────────

TEST_F(DataProcessorTest, ClearResetsState) {
    dp.add_batch(std::vector{1.0, 2.0, 3.0});
    dp.clear();
    EXPECT_EQ(dp.count(), 0);
    EXPECT_DOUBLE_EQ(dp.sum(), 0.0);
}

// ── Utils ──────────────────────────────────────────────────────────────────

TEST(UtilsMeanTest, BasicAverage) {
    std::vector<double> v{1.0, 2.0, 3.0, 4.0, 5.0};
    EXPECT_DOUBLE_EQ(myproject::utils::mean<double>(v), 3.0);
}

TEST(UtilsMeanTest, ThrowsOnEmpty) {
    std::vector<double> v;
    EXPECT_THROW(myproject::utils::mean<double>(v), std::invalid_argument);
}

TEST(UtilsClampTest, ClampsToRange) {
    std::vector<int> v{-5, 0, 5, 10, 15};
    myproject::utils::clamp_all<int>(v, 0, 10);
    EXPECT_THAT(v, testing::ElementsAre(0, 0, 5, 10, 10));
}

TEST(UtilsSortedTest, SortsIntegers) {
    std::vector<int> v{5, 3, 1, 4, 2};
    EXPECT_THAT(myproject::utils::sorted(v), testing::ElementsAre(1, 2, 3, 4, 5));
}

TEST(UtilsSortedTest, DoesNotModifyOriginal) {
    std::vector<int> v{3, 1, 2};
    [[maybe_unused]] auto result = myproject::utils::sorted(v);
    EXPECT_THAT(v, testing::ElementsAre(3, 1, 2));
}
