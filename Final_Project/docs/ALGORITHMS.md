## Playlist Algorithms Complexity

| Operation                                  | Implementation detail                        | Time complexity | Space complexity |
|--------------------------------------------|----------------------------------------------|-----------------|------------------|
| `shuffle` (preserve)                       | Copy to `std::vector`, `std::shuffle`        | O(n)            | O(n)             |
| `shuffleInPlace`                           | Vector copy, shuffle, rebuild list           | O(n)            | O(n)             |
| `sortBy*`                                  | Copy to vector, `std::sort` w/ comparator    | O(n log n)      | O(n)             |
| `searchBy*`                                | Single pass with predicate                   | O(n)            | O(1)             |
| `filter*` / `filter`                       | Iterate + predicate checks                   | O(n · m)        | O(n)             |
| `totalDuration`                            | Linear accumulate                            | O(n)            | O(1)             |
| `countByGenre`                             | Linear map increment                         | O(n)            | O(g)             |
| `averageDuration`                          | Delegates to `totalDuration`                 | O(n)            | O(1)             |
| `longestSong` / `shortestSong`             | Linear scan w/ comparator                    | O(n)            | O(1)             |

*n = number of songs, m = number of predicates passed to `filter`, g = unique genres.*

