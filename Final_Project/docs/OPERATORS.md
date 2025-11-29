## Playlist Operator Behavior

- `operator+ (Song)` returns a copy with the song appended. Source playlist unchanged.
- `operator+ (Playlist)` concatenates songs from both playlists into a new playlist. Duplicates remain by design.
- `operator- (Song)` returns a copy with the first matching song removed (if present).
- `operator+= (Song)` / `operator+= (Playlist)` mutate the current playlist by appending.
- `operator-= (Song)` removes the first matching song in-place. No-op if not found.
- `operator==` compares name and ordered song contents for deterministic equality.
- `operator!=` is the logical negation of `operator==`.
- `operator[]` provides bounds-checked access through `MediaContainer::get` (throws `std::out_of_range` on invalid indexes).
- `operator()` acts as a functor that produces a filtered playlist using the provided predicate.
- `operator<<` prints a human-friendly summary including cached duration.

