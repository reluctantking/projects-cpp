# Word Play
A spelling game where the player spells a word from a collection of letter tiles. Each letter has a letter score and the word score is the sum of its letter scores.

## Project Structure
```
wordplay
├── guide.md            # Chapter Instructions
├── Makefile            # Build configuration script
│
├── resources/
│   └── dictionary.txt  # line-delimited list of valid scrabble words
│
├── include/            # Public header files (.h)
│
└── src/                # Core source files (.cpp)
    └── main.cpp        # main()
```

## How to Build
In the terminal, navigate to the chapter folder and run ***make***
```shell
cd 0-kickstart
make
```

This will create an executable called ***make_app.exe***. Double-click from File Explorer to run, or run from the terminal directly.
```shell
.\main_app.exe
```

To delete all build files and "reset" the directory, run ***make clean***
```shell
make clean
```

This will delete the ***obj*** directory and ***main_app.exe***

## Chapters
### Chapter 1: Representing Letters
### Chapter 2: Representing Hands
### Chapter 3: Player Input
### Chapter 4: Pretty Print
### Chapter 5: Game State
### Chapter 6: Challenges