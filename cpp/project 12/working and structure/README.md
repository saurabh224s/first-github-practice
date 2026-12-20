# WordWeaver — Architecture and Working Structure

`main.cpp` selects a file stream or `std::cin`, calls the library function, and prints the sorted frequency map. `wordweaver.cpp` reads bytes incrementally, builds one normalized token, and increments its count when a delimiter or EOF ends that token. The public header exposes `Frequencies` and `count_words`.

## Complexity
For N input bytes and U distinct words, processing is O(N log U) due to ordered-map updates; storage is O(total bytes across distinct normalized words + U). Input buffering is constant-sized at the application level. `std::map` guarantees alphabetical output without a separate sort.

## Error flow
The CLI returns 2 for incorrect arguments and 1 for file/open/read failures. The library throws on stream read failure. Successful output uses one `word<TAB>count` record per distinct token.
