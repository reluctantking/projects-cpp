# Chapter 1: Representing Letters
In Word Play, LETTER TILES have an associated LETTER and SCORE.

## Task
1. Define the base structural model for the LETTER TILE.
2. Construct a representation of the TILE BAG: the reserve of LETTER TILES the player will draw their hand from.
3. The TILE BAG should contain the standard tile distribution for a SCRABBLE game. (Google it)

## Hint
<details>
<summary>Expand for shortcuts</summary>

```cpp
std::vector<Tile> tileBag = { {
        // Vowels & 1-Point Consonants
        {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, {'A', 1}, // 9
        {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, {'E', 1}, // 12
        {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, {'I', 1}, // 9
        {'O', 1}, {'O', 1}, {'O', 1}, {'O', 1}, {'O', 1}, {'O', 1}, {'O', 1}, {'O', 1}, // 8
        {'U', 1}, {'U', 1}, {'U', 1}, {'U', 1}, // 4
        {'L', 1}, {'L', 1}, {'L', 1}, {'L', 1}, // 4
        {'N', 1}, {'N', 1}, {'N', 1}, {'N', 1}, {'N', 1}, {'N', 1}, // 6
        {'R', 1}, {'R', 1}, {'R', 1}, {'R', 1}, {'R', 1}, {'R', 1}, // 6
        {'S', 1}, {'S', 1}, {'S', 1}, {'S', 1}, // 4
        {'T', 1}, {'T', 1}, {'T', 1}, {'T', 1}, {'T', 1}, {'T', 1}, // 6

        // 2-Point Letters
        {'D', 2}, {'D', 2}, {'D', 2}, {'D', 2}, // 4
        {'G', 2}, {'G', 2}, {'G', 2}, // 3

        // 3-Point Letters
        {'B', 3}, {'B', 3}, // 2
        {'C', 3}, {'C', 3}, // 2
        {'M', 3}, {'M', 3}, // 2
        {'P', 3}, {'P', 3}, // 2

        // 4-Point Letters
        {'F', 4}, {'F', 4}, // 2
        {'H', 4}, {'H', 4}, // 2
        {'V', 4}, {'V', 4}, // 2
        {'W', 4}, {'W', 4}, // 2
        {'Y', 4}, {'Y', 4}, // 2

        // 5-Point Letters
        {'K', 5}, // 1

        // 8-Point Letters
        {'J', 8}, // 1
        {'X', 8}, // 1

        // 10-Point Letters
        {'Q', 10}, // 1
        {'Z', 10} // 1
    }
};
```
</details>

## Extras
1. What different data structures can you use to represent a LETTER TILE? What are the differences between them?
2. When storing a large number of data structures, some data structures are allocated on the *heap*, others
on the *stack*. What's the difference? Are there cases when one is preferable over the other?
