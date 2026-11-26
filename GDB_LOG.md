# GDB log

One dated section per week. Paste the commands you used and the output you saw, then explain what it means in your own words. Pasted output with no explanation earns partial credit at most.

## Week 12 (Lab 12)

### The constructor chain

Commands, in the order you typed them, with one line on what each did:

Backtrace inside `Hangman::Hangman` (paste it):

Backtrace inside `Game::Game` (paste it):

Where `finish` returned to:

Order of destructor breakpoints when the program ended:

Construction order and destruction order, as read from the backtraces:

### What a base pointer shows

`print hangman` (paste it):

`print *g` (paste it):

What is different, and why:

`ptype Hangman` and `ptype g` (paste them):

One sentence on what `ptype Hangman` revealed about inheritance:

## Week 14 (Lab 14)

Each partner writes their own section. Put your name here:

### Binary search

Breakpoint, `display low`, `display mid`, `display high`, and the values after three `next` iterations (paste them):

The conditional stop you set (`condition N low > high`) and what it caught:

Loop iterations you counted versus the comparison count the program reported:

### Insertion sort

The `watch comparisons` stops: the counter and the array position after you skipped the first 50 stops with `ignore`:

One count you read in the debugger, and the number the program reported:

#### Reproducible Week 14 commands

Use a Debug build and start GDB with the executable that calls the operation
you want to inspect. Set a breakpoint on the relevant function, continue until
the breakpoint is reached, and then use:

```text
break binary_search_name
run
display low
display mid
display high
next
next
next
```

At the binary-search breakpoint, record the displayed bounds and midpoint
after each `next`. Continue to the end of one search and record whether it
returned an index or `-1`. The loop-termination condition is `low >= high`;
set a conditional breakpoint on the loop test (using its source line) with
`condition N low >= high` to stop when the range is empty. The comparison
counter can exceed the number of loop iterations because each non-matching
midpoint can be checked once for equality and once for ordering.

For insertion sort, break in `insertion_sort` and set `watch comparisons`.
Use `info breakpoints` to get the watchpoint number, then `ignore N 50` to
skip its first 50 changes. At a stop, inspect `comparisons`, `i`,
`position`, and the array. Compare the counter at function return with the
count printed by the program.

**Record your own GDB output here.** No GDB session was available while
preparing this starter implementation, so debugger values and pasted output
are not claimed as observed results.
