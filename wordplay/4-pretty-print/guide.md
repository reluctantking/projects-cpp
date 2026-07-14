# Chapter 4: Pretty Printing
The PLAYER needs to see what they have in their HAND, what LETTERS they're playing, including the SCORE.

## Task
1. Draw the player's hand (LETTER and SCORE) in a pretty ASCII-art format.
2. As the player types letters, show the played tiles in the same way

## Hints
Use ```std::system("cls");``` to clear the Windows console.

## Extras
1. Terminals/Consoles can use a command format called "ASNI" to do things like clear the console, set cursor location, change character/background colors, etc. For example, ```std::cout << "\033[H\033[J";``` will clear the console. Implement your graphics using ANSI for clearing the screen, setting colors, etc.
