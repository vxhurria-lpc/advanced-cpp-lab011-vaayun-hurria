# Map Analysis Laboratory

## Core goal
Students must implement a dictionary-like `Map` structure that stores key-value pairs and supports lookup, insertion, deletion, and updates.

## Required operations
Students must implement the following behavior:

- insert a new key-value pair;
- reject duplicate keys;
- find whether a key exists;
- update an existing value;
- remove an existing key;
- retrieve a value by key;
- list keys and values;
- maintain sorted order if appropriate for the design.

## Analysis expectations
Students should discuss:

- average-case time complexity of insertion, lookup, and deletion;
- best-case and worst-case behavior;
- why duplicate-key handling matters;
- the difference between a search by key and scanning all entries;
- trade-offs between sorted vectors and hash-based maps;
- memory overhead and performance of `keys()` and `values()`.

## Big-O focus
Students should explain the Big-O of:

- `insert`
- `contains`
- `update`
- `erase`
- `at`
- `keys`
- `values`

The expected design is a clear, well-explained mapping abstraction that makes trade-offs explicit.

## Analysis of the Map

My `Map` keeps its entries in a `std::vector<KeyValuePair>`, ordered alphabetically by key, with each key appearing only once. New keys are inserted directly into their sorted position, and `findIndex` locates keys with binary search. Below, **n** is the number of entries in the map.

### Big-Oh for Each Function

| Function | Best | Average | Worst | Explanation |
|---|---|---|---|---|
| `contains` | O(1) | O(log n) | O(log n) | Uses binary search through `findIndex` |
| `at` | O(1) | O(log n) | O(log n) | Binary search, then hands back the value |
| `update` | O(1) | O(log n) | O(log n) | Binary search, then changes the value where it sits |
| `insert` | O(log n) | O(n) | O(n) | Finds the right spot quickly, but entries after it must slide over |
| `erase` | O(log n) | O(n) | O(n) | Finds the key quickly, then entries after it slide back to fill the gap |
| `keys` / `values` | O(n) | O(n) | O(n) | Copies every key or value into a new vector |

A lookup finishes in O(1) only if the key happens to be the very first one binary search checks. `insert` and `erase` are cheapest at the end of the vector, where no entries need to move. Usually, though, about half the entries have to slide, which makes those two operations O(n). Comparing two keys also depends on how long the strings are, but for short keys that cost barely matters.

### Looking Up a Key vs. Checking Every Entry

Without sorting, the only way to find a key is to check the entries one by one until it turns up. That takes O(n), because in the worst case every entry gets checked. Since my map keeps its keys in order, it can use binary search instead: look at the middle key, rule out the half that can't contain the target, and repeat. That brings lookups down to O(log n). With 1,000 entries, binary search needs about 10 comparisons, while checking one by one could take 1,000.

### Handling Duplicate Keys

The whole point of a map is that each key points to exactly one value. If the same key could be stored twice, `at` wouldn't know which value to return, `size()` would count the key twice, and `erase` could leave an old copy behind. That's why `insert` refuses a key that already exists: it returns `false` without touching the stored value. To change a value, you use `update` or the non-const `at` instead.

### Sorted Vector Compared to a Hash Map

| | My Sorted Vector | Hash Map (like `std::unordered_map`) |
|---|---|---|
| Finding a key | O(log n), every time | O(1) on average, but O(n) if many keys collide |
| Adding / removing | O(n), because entries shift | O(1) on average |
| Order of keys | Always alphabetical | Unordered |
| Memory use | Tight; only the entries themselves | More, because of empty buckets and per-entry overhead |

My design works best when the map is searched far more often than it's changed, when the keys need to come out in order, or when memory is limited. A hash map is the better pick when entries are added and removed constantly and key order doesn't matter.

### What `keys()` and `values()` Cost

Each call creates a fresh vector and fills it with one item per entry. That's O(n) time and O(n) extra memory, and `keys()` has to copy every string as well. A nice side effect of keeping the map sorted is that `keys()` returns the keys in alphabetical order with no extra work. A hash map would need an O(n log n) sort to do the same.