#include <iostream>
#include <vector>
#include <random>
#include <conio.h>
#include <cctype>
#include <fstream>
#include <unordered_set>

struct Tile
{
    char x;
    int y;
    int index;
};

std::unordered_set<std::string> loadDictionary()
{
    std::unordered_set<std::string> dictionary;
    std::ifstream file("resources/dictionary.txt");

    std::string dictionaryWord;

    while (file >> dictionaryWord)
    {
        for (char& c : dictionaryWord)
        {
            c = toupper(c);
        }

        dictionary.insert(dictionaryWord);
    }

    return dictionary;
}

const int SIZE = 16;

void playerDraw(std::vector<Tile>& playerBag, std::vector<Tile>& tileBag, std::mt19937& gen);
void genBoard(const std::vector<Tile>& playerBag);
void playerInput(const std::unordered_set<std::string>& dictionary, std::vector<Tile>& playerBag, std::vector<Tile>& usedTiles, std::vector<Tile>& tileBag, std::vector<int>& tileIndex, std::string& word, int& score, int& total, std::mt19937& gen);
void reRoll(std::vector<Tile>& tileBag, std::vector<Tile>& playerBag, std::mt19937& gen);

int main()
{
    std::unordered_set<std::string> dictionary = loadDictionary();

    std::random_device rd;
    std::mt19937 gen(rd());

    std::string word;
    int score = 0;
    int total = 0;

    std::vector<int> tileIndex;

    std::vector<Tile> playerBag;
    std::vector<Tile> usedTiles;
    std::vector<Tile> tileBag = {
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
    };

    playerDraw(playerBag, tileBag, gen);

    while (tileBag.size() > 0)
    {
        std::cout << "\033[H\033[J" << std::endl;

        genBoard(playerBag);

        std::cout << "Current Word: " << word << std::endl;
        std::cout << "Current Score: " << "\033[38;5;226m" << score << "\033[0m" << std::endl;
        std::cout << "Total Score: " << "\033[38;5;226m" << total << "\033[0m" << std::endl;     
        
        playerInput(dictionary, playerBag, usedTiles, tileBag, tileIndex, word, score, total, gen);
    }
    std::cout << "\033[H\033[J" << std::endl;
    std::cout << "Final Score: " << "\033[38; 5; 226m" << total << "\033[0m" << std::endl;
}

void genBoard(const std::vector<Tile>& playerBag)
{        
    int xIndex = 0;
    int yIndex = 0;

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            std::cout << "\033[38;5;136m" << "  _____ " << "\033[0m";
        }
        std::cout << std::endl;

        for (int k = 0; k < 4; k++)
        {
            std::cout << "\033[38;5;136m |     |\033[0m";
        }
        std::cout << std::endl;

        for (int l = 0; l < 4; l++)
        {
            std::cout << "\033[38;5;136m |  \033[97m" << playerBag[xIndex].x << "\033[38;5;136m  |\033[0m";
            xIndex++;
        }
        std::cout << std::endl;

        
        for (int m = 0; m < 4; m++)
        {
            if (playerBag[yIndex].y == 10)
            {
                std::cout << "\033[38;5;136m | \033[38;5;226m" << playerBag[yIndex].y << "\033[38;5;136m  |\033[0m";
            }
            else
            {
                std::cout << "\033[38;5;136m |  \033[38;5;226m" << playerBag[yIndex].y << "\033[38;5;136m  |\033[0m";
            }
            yIndex++;
        }
        std::cout << std::endl;

        for (int n = 0; n < 4; n++)
        {
            std::cout << "\033[38;5;136m |_____|\033[0m";
        }
        std::cout << std::endl << std::endl;
    }
}

void playerInput(const std::unordered_set<std::string>& dictionary, std::vector<Tile>& playerBag, std::vector<Tile>& usedTiles, std::vector<Tile>& tileBag, std::vector<int>& tileIndex, std::string& word, int& score, int& total, std::mt19937& gen)
{
    char key = static_cast<char>(toupper(_getch()));

    if (key == '\t') // Tab
    {
        if (usedTiles.empty())
        {
            reRoll(tileBag, playerBag, gen);
        }
        else
        {
            return;
        }
    }

    if (key == '\r') // Enter
    {
        if (dictionary.contains(word))
        {
            std::cout << "\033[38;5;118m" <<  "Valid Word!" << "\033[0m\n" << std::endl;
            total += score;
            score = 0;
            system("pause");
        }
        else
        {
            std::cout << "\033[38;5;196m" << "Invalid Word!" << "\033[0m\n" << std::endl;
            system("pause");
            return;
        }
        
        
        word.clear();
        usedTiles.clear();
        tileIndex.clear();

        playerDraw(playerBag, tileBag, gen);
        return;
    }

    if (key == '\b') // Backspace
    {
        if (!usedTiles.empty())
        {
            word.pop_back();

            score -= usedTiles[usedTiles.size() - 1].y;

            playerBag[tileIndex.back()] = usedTiles.back();

            usedTiles.pop_back();
            tileIndex.pop_back();

            std::cout << "\b \b";
        }
    }

    for (int a = 0; a < playerBag.size(); a++)
    {
        if (key == playerBag[a].x)
        {
            tileIndex.push_back(playerBag[a].index);

            word += key;
            score += playerBag[a].y;

            usedTiles.push_back(playerBag[a]);
            playerBag[a].x = '-';
            playerBag[a].y = 0;
            break;
        }
    }
}

void playerDraw(std::vector<Tile>& playerBag, std::vector<Tile>& tileBag, std::mt19937& gen)
{
    if (tileBag.empty())
    {
        return;
    }

    for (int i = 0; i < playerBag.size(); i++)
    {
        if (playerBag[i].x == '-' && !tileBag.empty()) // Redraw
        {
            std::uniform_int_distribution<> dist(0, tileBag.size() - 1);
            int randomNumber = dist(gen);

            int oldIndex = playerBag[i].index;

            playerBag[i] = tileBag[randomNumber];

            playerBag[i].index = oldIndex;

            tileBag.erase(tileBag.begin() + randomNumber);
        }
    }
    while (playerBag.size() < SIZE) // Player Initial Draws
    {
        std::uniform_int_distribution<> dist(0, tileBag.size() - 1);
        int randomNumber = dist(gen);

        Tile newTile = tileBag[randomNumber];

        newTile.index = playerBag.size();

        playerBag.push_back(newTile);
        tileBag.erase(tileBag.begin() + randomNumber);
    }
}

void reRoll(std::vector<Tile>& tileBag, std::vector<Tile>& playerBag, std::mt19937& gen)
{
    for (int i = 0; i < SIZE; i++)
    {
        std::uniform_int_distribution<> dist(0, tileBag.size() - 1);
        int randomNumber = dist(gen);

        tileBag.push_back(playerBag[i]);

        playerBag[i] = tileBag[randomNumber];
        playerBag[i].index = i;

        tileBag.erase(tileBag.begin() + randomNumber);
    }
}