# Chapter 5: Game State
When the PLAYER play's a TILE, it should be "removed" from the HAND so that it cannot be played again.

## Task
1. Keep track of which tiles are played as the player types to prevent replaying the same tile.
2. Show the played tiles in the player's hand with a visual indicator to show they're unavailable.
3. Restore the un-played tiles if they player removes them from the played word.
4. Make sure the submitted word is in the provided dictionary. If not, don't submit.
5. Tally up the player's word score after submitting the word and display it to the player.
6. Remove the submitted tiles from the player's hand after scoring.
7. Refill the player's hand from the tileBag.
8. Start a new round
