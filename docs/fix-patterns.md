# Fix Patterns

`examples/fix_patterns.cpp` shows the core fix patterns for the library's
central message:

> Your constraints compile, but your assumptions are stronger than your concepts.

## Bug: Consume An Input Range Twice

```cpp
template <std::ranges::input_range range>
int buggy_sum_twice(range &xs) {
    return sum_once(xs) + sum_once(xs);
}
```

ConceptFuzz++ reports `single_pass_input_range<>` because an input range is not
required to be reusable.

## Fix 1: Only Consume Once

```cpp
template <std::ranges::input_range range>
int sum_once(range &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}
```

This stays valid for `input_range`.

## Fix 2: Strengthen The Constraint

```cpp
template <std::ranges::forward_range range>
int fixed_sum_twice(range &xs) {
    return sum_once(xs) + sum_once(xs);
}
```

This is valid when the algorithm really needs multi-pass traversal.

## Demo

Run:

```sh
./build/debug/conceptfuzzpp_fix_patterns
```

Expected shape:

```txt
buggy: input range consumed twice: 10/11 passed
fixed: input range consumed once: 11/11 passed
fixed: multi-pass algorithm requires forward_range: 2/2 passed
```
