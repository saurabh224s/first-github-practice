# DiffCraft: beginner-to-advanced explanation
## Beginner
A diff describes how to turn one text file into another. A space prefix means unchanged, minus means removed, and plus means added.

## Intermediate
The longest common subsequence (LCS) is the largest ordered sequence of lines shared by both files. Lines outside that sequence are additions or removals.

## Advanced
Let L[i][j] be the LCS length of the suffixes starting at old line i and new line j. Matching lines use 1 + L[i+1][j+1]; otherwise choose max(L[i+1][j], L[i][j+1]). Fill from bottom-right, then backtrack to construct the edit stream. This costs O(N*M) time and memory. A cell guard prevents unexpectedly large allocations.

Exercises: add context hunks; add unified line ranges; support optional whitespace normalization; compare the LCS implementation with Myers' algorithm.
