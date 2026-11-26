# Analysis and design artifact

The sorts below use `score_descending`: a larger score belongs earlier. In the
analysis harness, “ascending” scores are therefore in reverse of the desired
order, while “descending” scores are already in order. The harness uses a
fixed random seed, so its random results are repeatable.

## 1. Hand traces

### Selection sort

Start with scores `[40, 10, 30, 20, 60, 50]`. Each pass selects the largest
remaining score and swaps it into the next position.

| Pass | Array after pass | Comparisons so far |
| --- | --- | ---: |
| 1 | `[60, 10, 30, 20, 40, 50]` | 5 |
| 2 | `[60, 50, 30, 20, 40, 10]` | 9 |
| 3 | `[60, 50, 40, 20, 30, 10]` | 12 |
| 4 | `[60, 50, 40, 30, 20, 10]` | 14 |
| 5 | `[60, 50, 40, 30, 20, 10]` | 15 |

### Insertion sort

Use the same starting scores. The current value is shifted left over smaller
scores; each comparison below is one call to the comparator.

| Pass (insert index) | Array after pass | Comparisons so far |
| --- | --- | ---: |
| 1 (1) | `[40, 10, 30, 20, 60, 50]` | 1 |
| 2 (2) | `[40, 30, 10, 20, 60, 50]` | 3 |
| 3 (3) | `[40, 30, 20, 10, 60, 50]` | 5 |
| 4 (4) | `[60, 40, 30, 20, 10, 50]` | 9 |
| 5 (5) | `[60, 50, 40, 30, 20, 10]` | 14 |

### Binary search

Use the sorted names `[Ada, Bea, Cal, Dee, Eli, Fay, Gus, Hal]`. The search
range is half-open (`[low, high)`). Each iteration first compares for equality;
if not equal, it compares `<` to choose a half.

| Search | mid values examined | Result | Name comparisons |
| --- | --- | --- | ---: |
| `Fay` | Eli, Gus, Fay | index 5 | 5 |
| `Eve` | Eli, Gus, Fay | not found | 6 |

## 2. Flowcharts

```mermaid
flowchart TD
  S0([Start]) --> S1[Set first = 0]
  S1 --> S2{first < count - 1?}
  S2 -- no --> SEnd([End])
  S2 -- yes --> S3[Set next = first; i = first + 1]
  S3 --> S4{i < count?}
  S4 -- yes --> S5[Compare data[i] with data[next]]
  S5 --> S6{data[i] belongs before data[next]?}
  S6 -- yes --> S7[Set next = i]
  S6 -- no --> S8[Keep next]
  S7 --> S9[Increment i]
  S8 --> S9
  S9 --> S4
  S4 -- no --> S10[Swap data[first] and data[next] if needed]
  S10 --> S11[Increment first]
  S11 --> S2
```

```mermaid
flowchart TD
  I0([Start]) --> I1[Set i = 1]
  I1 --> I2{i < count?}
  I2 -- no --> IEnd([End])
  I2 -- yes --> I3[Save data[i]; position = i]
  I3 --> I4{position > 0?}
  I4 -- no --> I7[Put saved value at position]
  I4 -- yes --> I5[Compare saved value with previous entry]
  I5 --> I6{Saved value belongs before previous?}
  I6 -- yes --> I8[Shift previous entry right; decrement position]
  I8 --> I4
  I6 -- no --> I7
  I7 --> I9[Increment i]
  I9 --> I2
```

```mermaid
flowchart TD
  B0([Start]) --> B1[Set low = 0; high = count]
  B1 --> B2{low < high?}
  B2 -- no --> BNotFound[Return -1]
  B2 -- yes --> B3[Set mid = low + (high - low) / 2]
  B3 --> B4[Compare data[mid].name == name]
  B4 --> B5{Equal?}
  B5 -- yes --> BFound[Return mid]
  B5 -- no --> B6[Compare data[mid].name < name]
  B6 --> B7{Less?}
  B7 -- yes --> B8[Set low = mid + 1]
  B7 -- no --> B9[Set high = mid]
  B8 --> B2
  B9 --> B2
```

## 3. Counts and predictions

The measured random-input insertion and merge counts require running
`./build/analysis_main`; the task runner could not execute in this workspace,
so those cells are marked `run`. Selection and the ordered-input counts below
follow directly from the comparison rules and are the values the harness
should print. Parentheses show the formula prediction beside each count.

| Input | n | Selection: count (predicted) | Insertion: count (predicted) | Merge: count (predicted) |
| --- | ---: | ---: | ---: | ---: |
| random | 10 | 45 (45) | run (9–45) | run (~33.2) |
| random | 100 | 4,950 (4,950) | run (99–4,950) | run (~664.4) |
| random | 1000 | 499,500 (499,500) | run (999–499,500) | run (~9,965.8) |
| ascending (reverse of wanted) | 10 | 45 (45) | 45 (worst: 45) | 19 (~33.2) |
| ascending (reverse of wanted) | 100 | 4,950 (4,950) | 4,950 (worst: 4,950) | 356 (~664.4) |
| ascending (reverse of wanted) | 1000 | 499,500 (499,500) | 499,500 (worst: 499,500) | 5,044 (~9,965.8) |
| descending (already in order) | 10 | 45 (45) | 9 (best: 9) | 15 (~33.2) |
| descending (already in order) | 100 | 4,950 (4,950) | 99 (best: 99) | 316 (~664.4) |
| descending (already in order) | 1000 | 499,500 (499,500) | 999 (best: 999) | 4,932 (~9,965.8) |

Selection’s prediction is exact: `n(n-1)/2`. Insertion’s best case is `n-1`;
its worst case is `n(n-1)/2` (often written approximately as `n²`). For
random input, its measured count depends on the shuffled order and falls
between those bounds. Merge sort is estimated by `n log₂ n`; this is a growth
estimate, not an exact comparison count. Its exact counts for sorted and
reverse-sorted inputs also depend on how the uneven subarrays are merged.

## 4. How the work grows

When `n` grows tenfold, selection’s comparison count grows about 100-fold.
Insertion grows about 10-fold in its already-sorted best case and about
100-fold in its reverse-sorted worst case; random input varies with the
ordering but remains between those cases. Merge sort grows by roughly
`10 × log₂(10n)/log₂(n)`: about 20-fold from 10 to 100 and 15-fold from 100
to 1000.

For a leaderboard of 100 entries, insertion sort is a reasonable choice: it
is simple, in-place, and fast for small or nearly ordered input. For one
million entries, I would use merge sort because its `n log n` growth is
substantially better than the quadratic sorts, accepting its temporary-array
memory cost.

## 5. Array-size boundary check

Binary search was designed with a half-open range, so an empty array returns
before dereferencing data, and each unsuccessful iteration strictly reduces
the range. Verify the function for every array length from 0 through 8 with
the test runner, including a missing target and a present target when the
length is nonzero.
