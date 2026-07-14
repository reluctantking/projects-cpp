# Chapter 3: Player Input
Once the PLAYER has a hand of TILES, they can "select" TILES from their HAND to create a WORD. The PLAYER should be able to undo/remove TILES from the WORD as well.

## Task
1. Take the user's input so they can type a word
2. Allow the player to submit the word with ENTER
3. Allow the player to remove letters with BACKSPACE (next module is about visuals, don't worry about removing letters from the screen just yet)

## Extras
1. For a first pass, the ```std::cin``` may seem like an easy approach, but it only submits the user's input once the ENTER key is pressed. That is, it uses "buffered streaming"
For windows, you can use the ```int _getch()``` function from the ```<conio.h>``` library to get user input one key at a time. This allows you to update the visuals based on which key is pressed, or not do anything if the pressed key isn't valid. 
Implement the user input using this function instead. (Hint: lookup windows keycodes since that's what _getch returns)
