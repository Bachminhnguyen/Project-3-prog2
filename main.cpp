#include <SFML/Graphics.hpp>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

struct Tile {
    bool isMine = false;
    bool isRevealed = false;
    bool isFlagged = false;
    int adjacentMines = 0;
};

void setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textRect.position.x + textRect.size.x / 2.0f,
                                textRect.position.y + textRect.size.y / 2.0f));
    text.setPosition(sf::Vector2f(x, y));
}


bool welcomeWindow(int cols, int rows, string &playerName) {
    int width = cols * 32;
    int height = rows * 32 + 100;
 
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(width, height)), "Minesweeper", sf::Style::Close);
 
    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        cout << "Could not load font" << endl;
        return false;
    }
 
    sf::Text welcomeText(font, "WELCOME TO MINESWEEPER!", 24);
    welcomeText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    welcomeText.setFillColor(sf::Color::White);
    setText(welcomeText, width / 2.0f, height / 2.0f - 150);
 
    sf::Text promptText(font, "Enter your name:", 20);
    promptText.setStyle(sf::Text::Bold);
    promptText.setFillColor(sf::Color::White);
    setText(promptText, width / 2.0f, height / 2.0f - 75);
 
    sf::Text nameText(font, "|", 18);
    nameText.setStyle(sf::Text::Bold);
    nameText.setFillColor(sf::Color::Yellow);
    setText(nameText, width / 2.0f, height / 2.0f - 45);
 
    string name = "";
    bool startGame = false;
 
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
 
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
 
            if (event->is<sf::Event::KeyPressed>()) {
                sf::Keyboard::Key key = event->getIf<sf::Event::KeyPressed>()->code;
 
                if (key == sf::Keyboard::Key::Enter) {
                    if (name.length() > 0) {
                        playerName = name;
                        startGame = true;
                        window.close();
                    }
                }
                else if (key == sf::Keyboard::Key::Backspace) {
                    if (name.length() > 0) {
                        name.pop_back();
                    }
                }
            }
 
            if (event->is<sf::Event::TextEntered>()) {
                unsigned int unicode = event->getIf<sf::Event::TextEntered>()->unicode;
 
                if (unicode < 128) {
                    char letter = (char)unicode;
 
                    if (isalpha(letter) && name.length() < 10) {
                        if (name.length() == 0) {
                            name += (char)toupper(letter);
                        }
                        else {
                            name += (char)tolower(letter);
                        }
                    }
                }
            }
 
            nameText.setString(name + "|");
            setText(nameText, width / 2.0f, height / 2.0f - 45);
        }
 
        window.clear(sf::Color::Black);
        window.draw(welcomeText);
        window.draw(promptText);
        window.draw(nameText);
        window.display();
    }
 
    return startGame;
}
void newBoard(vector<vector<Tile>> &board, int rows, int cols, int mines) {
    int placed = 0;
    while (placed < mines) {
        int r = rand() % rows;
        int c = rand() % cols;
        if (!board[r][c].isMine) {
            board[r][c].isMine = true;
            placed++;
        }
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int count = 0;
            for (int nr = r - 1; nr <= r + 1; nr++) {
                for (int nc = c - 1; nc <= c + 1; nc++) {
                    bool onBoard = (nr >= 0 && nr < rows && nc >= 0 && nc < cols);
                    if (onBoard && board[nr][nc].isMine) {
                        count++;
                    }
                }
            }
            if (board[r][c].isMine) {
                count--;
            }
            board[r][c].adjacentMines = count;
        }
    }
}

void drawImage(sf::RenderWindow &window, sf::Texture &texture, float x, float y) {
    sf::Sprite sprite(texture);
    sprite.setPosition(sf::Vector2f(x, y));
    window.draw(sprite);
}


void gameWindow(int cols, int rows, int mines) {
    int width = cols * 32;
    int height = rows * 32 + 100;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(width, height)), "Minesweeper", sf::Style::Close);

    sf::Texture hiddenTexture;
    sf::Texture revealedTexture;
    sf::Texture flagTexture;
    sf::Texture mineTexture;
    if (!hiddenTexture.loadFromFile("files/images/tile_hidden.png")) {
        cout << "Could not load tile_hidden.png" << endl;
    }
    if (!revealedTexture.loadFromFile("files/images/tile_revealed.png")) {
        cout << "Could not load tile_revealed.png" << endl;
    }
    if (!flagTexture.loadFromFile("files/images/flag.png")) {
        cout << "Could not load flag.png" << endl;
    }
    if (!mineTexture.loadFromFile("files/images/mine.png")) {
        cout << "Could not load mine.png" << endl;
    }

    vector<sf::Texture> numberTextures(9);
    for (int i = 1; i <= 8; i++) {
        if (!numberTextures[i].loadFromFile("files/images/number_" + to_string(i) + ".png")) {
            cout << "Could not load number_" << i << ".png" << endl;
        }
    }

    vector<vector<Tile>> board(rows, vector<Tile>(cols));
    newBoard(board, rows, cols, mines);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                int mouseX = event->getIf<sf::Event::MouseButtonPressed>()->position.x;
                int mouseY = event->getIf<sf::Event::MouseButtonPressed>()->position.y;
                sf::Mouse::Button button = event->getIf<sf::Event::MouseButtonPressed>()->button;

                if (mouseY < rows * 32) {
                    int col = mouseX / 32;
                    int row = mouseY / 32;

                    if (button == sf::Mouse::Button::Left) {
                        if (!board[row][col].isFlagged) {
                            board[row][col].isRevealed = true;
                        }
                    }

                    if (button == sf::Mouse::Button::Right) {
                        if (!board[row][col].isRevealed) {
                            board[row][col].isFlagged = !board[row][col].isFlagged;
                        }
                    }
                }
            }
        }

        window.clear(sf::Color::White);

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                float x = c * 32;
                float y = r * 32;

                if (board[r][c].isRevealed) {
                    drawImage(window, revealedTexture, x, y);
                    if (board[r][c].isMine) {
                        drawImage(window, mineTexture, x, y);
                    }
                    else if (board[r][c].adjacentMines > 0) {
                        drawImage(window, numberTextures[board[r][c].adjacentMines], x, y);
                    }
                }
                else {
                    drawImage(window, hiddenTexture, x, y);
                    if (board[r][c].isFlagged) {
                        drawImage(window, flagTexture, x, y);
                    }
                }
            }
        }

        window.display();
    }
}


int main() {
    srand(time(0));

    ifstream configFile("files/config.cfg");
    if (!configFile.is_open()) {
        cout << "Could not open config file" << endl;
        return 1;
    }
    int cols, rows, mines;
    configFile >> cols >> rows >> mines;
    configFile.close();

    string playerName;
    if (welcomeWindow(cols, rows, playerName) == false) {
        return 0;
    }

    gameWindow(cols, rows, mines);
 
    return 0;
}