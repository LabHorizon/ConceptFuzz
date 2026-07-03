# Corpus Manifest

The corpus contains 300 cases.

| ID | Scenario | Suite | Assumption |
|---:|---|---|---|
| 1 | ETL stream replay | `ranges::input_suite` | input range is multi-pass |
| 2 | parser token boundary | `ranges::input_suite` | iterator and sentinel match |
| 3 | telemetry batch sizing | `ranges::input_suite` | input range is sized |
| 4 | serialization buffer | `container::sequence_suite` | sequence storage is contiguous |
| 5 | compression dictionary | `container::sequence_suite` | sequence exposes `data()` |
| 6 | entity cache | `regular::value_suite` | values are copyable |
| 7 | object pool | `regular::value_suite` | values are default constructible |
| 8 | vector growth policy | `regular::value_suite` | move construction is nothrow |
| 9 | snapshot copy | `exception::value_suite` | copy construction is nothrow |
| 10 | C API bridge | `strings::string_suite` | string-like values expose `c_str()` |
| 11 | request routing | `strings::string_suite` | string-like values are copyable |
| 12 | log enrichment | `strings::string_suite` | append cannot fail |
| 13 | scoring conversion | `numeric::arithmetic_suite` | number converts implicitly to `int` |
| 14 | metric cache | `numeric::arithmetic_suite` | number is copyable |
| 15 | ratio calculation | `numeric::arithmetic_suite` | nonzero division cannot fail |
| 16 | task queue | `callable::invocable_suite` | callable is copyable |
| 17 | callback registry | `callable::invocable_suite` | callable is const-invocable |
| 18 | deferred execution | `callable::invocable_suite` | callable is rvalue-invocable |
| 19 | signal dispatch | `callable::invocable_suite` | invocation is nothrow |
| 20 | arena container | `allocator::allocator_suite` | allocator is always equal |
| 21 | storage reserve | `allocator::allocator_suite` | allocation succeeds |
| 22 | opportunistic cache lock | `concurrency::lockable_suite` | `try_lock` succeeds |
| 23 | critical section guard | `concurrency::lockable_suite` | `lock` does not throw |
| 24 | iterator facade | `iterator::random_access_suite` | random-access means contiguous |
| 25 | CSV chunk reader | `ranges::sized_suite` | sized range is common |
| 26 | temporary transform result | `ranges::lifetime_suite` | temporary range is borrowed |
| 27 | borrowed API sizing | `ranges::lifetime_suite` | lifetime-safe range is sized |
| 28 | retry pipeline | `ranges::input_suite` | input range handles are copyable |
| 29 | record decoder | `ranges::input_suite` | range dereference returns lvalue reference |
| 30 | token iterator facade | `iterator::input_suite` | input iterator dereference returns lvalue reference |
| 31 | multi-pass iterator cache | `iterator::forward_suite` | forward iterator dereference returns real reference |
| 32 | sink adapter logging | `iterator::output_suite` | output iterator is readable |
| 33 | legacy serializer | `regular::value_suite` | value implicitly converts to `int` |
| 34 | undo journal | `exception::value_suite` | copy assignment is nothrow |
| 35 | dedupe index | `exception::value_suite` | equality comparison is nothrow |
| 36 | ordered cache | `exception::value_suite` | less-than comparison is nothrow |
| 37 | path builder | `strings::string_suite` | `push_back` succeeds |
| 38 | hot metric path | `numeric::arithmetic_suite` | division is `noexcept` |
| 39 | callback registry | `callable::invocable_suite` | callable is regular |
| 40 | container move | `allocator::allocator_suite` | allocator state propagates |
| 41 | scope guard | `concurrency::lockable_suite` | `unlock` is `noexcept` |
| 42 | lock registry | `concurrency::lockable_suite` | lockable object is copyable |
| 43 | static lookup table | `compiletime::value_suite` | value is literal |
| 44 | batch builder | `container::sequence_suite` | `push_back` succeeds |
| 45 | container snapshot | `container::sequence_suite` | sequence container is copyable |
| 46 | async iterator escape | `ranges::input_suite` | input range is borrowed |
| 47 | forward cursor adapter | `ranges::forward_suite` | forward range is common |
| 48 | metric snapshot | `numeric::arithmetic_suite` | numeric copy is nothrow |
| 49 | logging adapter | `strings::string_suite` | string data is null-terminated |
| 50 | generic pipeline | `ranges::all_suite` | every configured range is forward |

## Scenario Batch 51-100

The second batch scales the same verified harness across additional realistic
scenario names. These are grouped because they intentionally exercise recurring
assumption classes across different application contexts.

| IDs | Scenario Family | Suite | Assumption |
|---|---|---|---|
| 51-55 | framing, aggregation, pagination, audit, schema scanning | `ranges::input_suite` | input range is common |
| 56-60 | undo, state machines, entity diffing, cache warming, retry | `regular::value_suite` | values are copyable |
| 61-65 | FFI, database binding, metrics labels, logging, plugin boundaries | `strings::string_suite` | string-like values expose `c_str()` |
| 66-70 | ranking, histograms, rollout, quotas, priority scoring | `numeric::arithmetic_suite` | numeric values implicitly convert to `int` |
| 71-75 | task queues, retry callbacks, event dispatch, subscriptions, middleware | `callable::invocable_suite` | callables are copyable |
| 76-80 | arenas, buffers, vectors, indexes, scratch storage | `allocator::allocator_suite` | allocation succeeds |
| 81-85 | memoization, metrics flush, sweepers, update paths, lazy init | `concurrency::lockable_suite` | `try_lock` succeeds |
| 86-90 | wire encoding, checksums, GPU upload, compression, binary writing | `container::sequence_suite` | sequence storage is contiguous |
| 91-95 | registries, lookup tables, dispatch, constants, configuration defaults | `compiletime::value_suite` | values are literal |
| 96-100 | output sinks, stream writers, serializers, debug wrappers, tee adapters | `iterator::output_suite` | output iterator is readable |

## Scenario Batch 101-150

The third batch adds more assumption families that appear in parsers, storage
systems, FFI boundaries, and scheduler code.

| IDs | Scenario Family | Suite | Assumption |
|---|---|---|---|
| 101-105 | CSV, log compaction, batch import, rate limiting, page caching | `ranges::input_suite` | input range is sized |
| 106-110 | lazy transforms, view caches, async scans, deferred parsers, filters | `ranges::lifetime_suite` | temporary range is borrowed |
| 111-115 | packet writing, hashing, binary bridges, storage encoding, FFI | `container::sequence_suite` | sequence exposes `data()` |
| 116-120 | slot maps, parser stacks, recyclers, fixed arrays, deserializers | `regular::value_suite` | values are default constructible |
| 121-125 | membership, reconciliation, dedupe, identity maps, change detection | `exception::value_suite` | equality comparison is `noexcept` |
| 126-130 | URL building, query formatting, rendering, diagnostics, audit trails | `strings::string_suite` | append succeeds |
| 131-135 | percentages, load balancing, normalization, averages, cost models | `numeric::arithmetic_suite` | division succeeds |
| 136-140 | observers, read-only dispatch, subscriptions, replay, metrics hooks | `callable::invocable_suite` | callable is const-invocable |
| 141-145 | small vectors, arena swaps, pool transfer, migration, cache containers | `allocator::allocator_suite` | allocator is always equal |
| 146-150 | guards, critical paths, schedulers, flush coordinators, singleton init | `concurrency::lockable_suite` | `lock` succeeds |

## Scenario Batch 151-200

The fourth batch deepens range and iterator coverage while adding more storage,
copy, movement, and noexcept-callback examples.

| IDs | Scenario Family | Suite | Assumption |
|---|---|---|---|
| 151-155 | replay logs, window joins, peek parsers, validation, sampling | `ranges::input_suite` | input range is forward |
| 156-160 | forward scans, lookahead, checkpointing, zipping, subrange bridging | `ranges::forward_suite` | forward range is common |
| 161-165 | retry, checkpoints, fanout, parsers, diagnostics | `ranges::input_suite` | input range is copyable |
| 166-170 | token buffers, lexers, parsers, traces, reader facades | `iterator::input_suite` | iterator reference is an lvalue |
| 171-175 | forward caches, node traversal, graph walks, adapters, annotations | `iterator::forward_suite` | iterator reference is not a proxy |
| 176-180 | growth planning, ring buffers, compaction, vector-like storage, queues | `regular::value_suite` | move construction is `noexcept` |
| 181-185 | checkpoints, undo buffers, replication, query planning, scheduling | `container::sequence_suite` | sequence container is copyable |
| 186-190 | route tables, templates, labels, request contexts, catalogs | `strings::string_suite` | string-like values are copyable |
| 191-195 | telemetry, ranking, stats, budgets, checkpoints | `numeric::arithmetic_suite` | numeric copy construction is `noexcept` |
| 196-200 | interrupts, cleanup, metrics, schedulers, scope exit | `callable::invocable_suite` | callable invocation is `noexcept` |

## Scenario Batch 201-250

The fifth batch adds more parser, storage, ordering, numeric, callable,
allocator, concurrency, and compile-time examples.

| IDs | Scenario Family | Suite | Assumption |
|---|---|---|---|
| 201-205 | multipart parsing, loading, row scanning, protocols, diffing | `ranges::input_suite` | input range is common |
| 206-210 | temporary slices, borrowed cursors, view handoff, facades, windows | `ranges::lifetime_suite` | lifetime-safe range is sized |
| 211-215 | row collection, buffers, packets, worklists, token collection | `container::sequence_suite` | `push_back` succeeds |
| 216-220 | priority caches, sorting, leaderboards, merging, heaps | `exception::value_suite` | less-than comparison is `noexcept` |
| 221-225 | path normalization, CSV writing, headers, formatting, trace keys | `strings::string_suite` | `push_back` succeeds |
| 226-230 | analytics, scoring, bucketizing, throttling, histograms | `numeric::arithmetic_suite` | numeric value converts implicitly to `int` |
| 231-235 | deferred tasks, continuations, pipelines, one-shot events, futures | `callable::invocable_suite` | callable is rvalue-invocable |
| 236-240 | container move, arena handoff, buffers, node tables, scratch vectors | `allocator::allocator_suite` | allocator propagates on move assignment |
| 241-245 | cleanup, scope release, lock wrappers, transactions, shutdown | `concurrency::lockable_suite` | `unlock` is `noexcept` |
| 246-250 | constexpr parsing, routing, defaults, registries, type switches | `compiletime::value_suite` | values are literal |

## Scenario Batch 251-300

The sixth batch deepens broad range, reference, iterator, conversion,
assignment, C interop, noexcept, callable regularity, and copied-lock coverage.

| IDs | Scenario Family | Suite | Assumption |
|---|---|---|---|
| 251-255 | adapters, pipelines, dataflow, scans, reports | `ranges::all_suite` | every configured range is forward |
| 256-260 | decoders, callbacks, record views, schema maps, annotations | `ranges::input_suite` | range dereference returns an lvalue |
| 261-265 | spans, memory maps, slices, binary search, index facades | `iterator::random_access_suite` | random-access iterator is contiguous |
| 266-270 | logging sinks, progress wrappers, byte counters, debug tees, audit writers | `iterator::output_suite` | output iterator is readable |
| 271-275 | serializers, protocols, metrics, hash seeds, legacy APIs | `regular::value_suite` | value converts implicitly to `int` |
| 276-280 | undo, journals, snapshots, rollback, checkpoints | `exception::value_suite` | copy assignment is `noexcept` |
| 281-285 | native plugins, syslog, database drivers, filesystems, FFI callbacks | `strings::string_suite` | string-like value exposes `c_str()` |
| 286-290 | hot loops, pricing, risk, rates, statistics | `numeric::arithmetic_suite` | division is `noexcept` |
| 291-295 | plugins, schedulers, middleware, retry planning, event tables | `callable::invocable_suite` | callable is regular |
| 296-300 | lock tables, striped locks, registry snapshots, guard pools, lock maps | `concurrency::lockable_suite` | lockable object is copyable |

## Friendly Baseline Runner

`friendly_baselines.cpp` is separate from the 300-case aggregate runner. It
contains 8 proof-oriented examples that first pass ordinary STL-style baselines
and then run ConceptFuzz++ checks:

| Scenario | Friendly Baseline | Adversarial Assumption |
|---|---|---|
| replay sum | `std::vector<int>` | input range can be traversed twice |
| label append | `std::string` | append cannot fail |
| ratio | `int` | wrapped division succeeds |
| reserve | `std::allocator<int>` | allocation succeeds |
| optimistic flush | `std::mutex` | `try_lock` succeeds and unlock is safe |
| upload | `std::vector<int>` | sequence storage is contiguous |
| callback queue | `std::function<int(int)>` | callable is copyable |
| zero value | `int` | value is default constructible |

## Downstream Consumer

`downstream/` is a separate CMake project used by
`tools/downstream_corpus_smoke.sh`. It consumes the installed package with
`find_package(conceptfuzzpp CONFIG REQUIRED)` and currently reports:

```txt
5 cases, 27/32 models passed, 5 failures
```

The downstream cases cover vector replay, C string interop, allocator
allocation, copied callables, and contiguous byte upload.
