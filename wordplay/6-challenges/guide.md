# Word Play
A spelling game where the player spells a word from a collection of letter tiles. Each letter has a letter score and the word score is the sum of its letter scores.

## Challenge 1: Wildcards
In Scrabble, WILDCARD TILES do not have a LETTER and have a SCORE of 0. They can be used as *any* letter to complete a word, but are not scored.
### Task
Implement WILDCARD TILES.

## Challenge 2: Refresh
After a while, the player may not have any playable words from their HAND. 
### Task
Allow the player to press TAB to reshuffle their HAND back into the TILE BAG and draw a new one.

## Challenge 3: Tile Types
On a Scrabble board, there are different modifiers that play against the LETTER or WORD played on certain spaces. Multipliers to the SCORE of the LETTER on the space, or the WORD the LETTER belongs to. WORD PLAY doesn't have a board, so give certain tiles their own effects. 
### Task
Implement LETTER SCORE multipliers and WORD SCORE multiplier tile types. The TILE graphic should indicate its type and the multiplier should apply when SCORED.