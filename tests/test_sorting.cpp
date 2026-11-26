#include <gtest/gtest.h>

#include <string>

#include "sorting.h"

namespace {

ScoreEntry entry(const std::string &name, int score) {
  return ScoreEntry{name, score, "test"};
}

bool is_sorted_by_score(const ScoreEntry *data, int count) {
  for (int i = 1; i < count; ++i) {
    if (data[i - 1].score < data[i].score) {
      return false;
    }
  }
  return true;
}

} // namespace

// ---- provided ---------------------------------------------------------------

TEST(SortingTest, SelectionSortPutsHighScoresFirst) {
  ScoreEntry data[5] = {entry("a", 30), entry("b", 90), entry("c", 10),
                        entry("d", 70), entry("e", 50)};
  long comparisons = 0;
  selection_sort(data, 5, score_descending, comparisons);
  EXPECT_TRUE(is_sorted_by_score(data, 5));
  EXPECT_EQ(data[0].name, "b");
  EXPECT_EQ(data[4].name, "c");
  EXPECT_EQ(comparisons, 10); // 5 * 4 / 2, whatever the input
}

TEST(SortingTest, LinearSearchFindsTheFirstMatchAndCounts) {
  const ScoreEntry data[4] = {entry("ann", 1), entry("bob", 2),
                              entry("cy", 3), entry("bob", 4)};
  long comparisons = 0;
  EXPECT_EQ(linear_search_name(data, 4, "bob", comparisons), 1);
  EXPECT_EQ(comparisons, 2);
  comparisons = 0;
  EXPECT_EQ(linear_search_name(data, 4, "zed", comparisons), -1);
  EXPECT_EQ(comparisons, 4);
}

// ---- yours: add two more here (Task 7) ------------------------------------

TEST(SortingTest, EmptyInputAndSmallBinarySearchRangesAreSafe) {
  long comparisons = 0;
  selection_sort(nullptr, 0, score_descending, comparisons);
  insertion_sort(nullptr, 0, score_descending, comparisons);
  merge_sort(nullptr, 0, score_descending, comparisons);
  EXPECT_EQ(linear_search_name(nullptr, 0, "nobody", comparisons), -1);
  EXPECT_EQ(binary_search_name(nullptr, 0, "nobody", comparisons), -1);
  EXPECT_EQ(comparisons, 0);

  const ScoreEntry names[8] = {
      entry("Ada", 0), entry("Bea", 0), entry("Cal", 0), entry("Dee", 0),
      entry("Eli", 0), entry("Fay", 0), entry("Gus", 0), entry("Hal", 0)};
  for (int count = 0; count <= 8; ++count) {
    comparisons = 0;
    if (count == 0) {
      EXPECT_EQ(binary_search_name(names, count, "Ada", comparisons), -1);
    } else {
      const int target = count / 2;
      EXPECT_EQ(binary_search_name(names, count, names[target].name,
                                   comparisons),
                target);
    }
    comparisons = 0;
    EXPECT_EQ(binary_search_name(names, count, "Zed", comparisons), -1);
  }

  comparisons = 0;
  EXPECT_EQ(binary_search_name(names, 8, "Fay", comparisons), 5);
  EXPECT_EQ(comparisons, 5);
  comparisons = 0;
  EXPECT_EQ(binary_search_name(names, 8, "Eve", comparisons), -1);
  EXPECT_EQ(comparisons, 6);
}

TEST(SortingTest, DuplicateScoresSortCorrectlyAndInsertionIsStable) {
  ScoreEntry data[4] = {entry("third", 10), entry("first", 20),
                        entry("second", 20), entry("fourth", 20)};
  long comparisons = 0;
  insertion_sort(data, 4, score_descending, comparisons);
  EXPECT_EQ(data[0].name, "first");
  EXPECT_EQ(data[1].name, "second");
  EXPECT_EQ(data[2].name, "fourth");
  EXPECT_EQ(data[3].name, "third");
  EXPECT_EQ(data[0].score, 20);
  EXPECT_EQ(data[1].score, 20);
  EXPECT_EQ(data[2].score, 20);
  EXPECT_EQ(data[3].score, 10);
  EXPECT_EQ(comparisons, 5);

  comparisons = 0;
  selection_sort(data, 4, score_descending, comparisons);
  EXPECT_TRUE(is_sorted_by_score(data, 4));
  EXPECT_EQ(comparisons, 6);
}
