#include <SFML/Graphics.hpp>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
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

void drawDigit(sf::RenderWindow &window, sf::Texture &digitsTexture, int digit, float x, float y) {
    sf::Sprite sprite(digitsTexture);
    sprite.setTextureRect(sf::IntRect(sf::Vector2i(digit * 21, 0), sf::Vector2i(21, 32)));
    sprite.setPosition(sf::Vector2f(x, y));
    window.draw(sprite);
}

bool buttonClicked(float buttonX, float buttonY, int mouseX, int mouseY) {
    return mouseX >= buttonX && mouseX < buttonX + 64 &&
           mouseY >= buttonY && mouseY < buttonY + 64;
}



void revealTile(vector<vector<Tile>> &board, int row, int col, int rows, int cols) {

    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return;
    }

    if (board[row][col].isRevealed || board[row][col].isFlagged) {
        return;
    }

    board[row][col].isRevealed = true;

    if (!board[row][col].isMine && board[row][col].adjacentMines == 0) {
        for (int r = row -1; r <= row + 1; r++) {
            for (int c = col -1; c <= col + 1; c++) {
                revealTile(board, r, c, rows, cols);
            }

        }
    }





}

void newBoard(vector<vector<Tile>> &board, int rows, int cols, int mines) {

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            board[r][c].isFlagged = false;
            board[r][c].isMine = false;
            board[r][c].isRevealed = false;
            board[r][c].adjacentMines = 0;
        }
    }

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

long long millisecondsSince(chrono::high_resolution_clock::time_point startTime) {
    auto now = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::milliseconds>(now - startTime).count();
}

bool checkWin(vector<vector<Tile>> &board, int rows, int cols) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (!board[r][c].isMine && !board[r][c].isRevealed) {
                return false;
            }
        }
    }
    return true;
}

void drawImage(sf::RenderWindow &window, sf::Texture &texture, float x, float y) {
    sf::Sprite sprite(texture);
    sprite.setPosition(sf::Vector2f(x, y));
    window.draw(sprite);
}



string formatTime(int totalSeconds) {
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    string result = "";
    if (minutes < 10) result += "0";
    result += to_string(minutes) + ":";
    if (seconds < 10) result += "0";
    result += to_string(seconds);
    return result;
}

void readLeaderboard(vector<int> &times, vector<string> &names) {
    times.clear();
    names.clear();
    ifstream file("files/leaderboard.txt");
    string line;
    while (getline(file, line)) {
        if (line.length() > 0 && line[line.length() - 1] == '\r') {
            line.pop_back();
        }
        int comma = line.find(',');
        if (comma == -1) {
            continue;
        }
        string timeText = line.substr(0, comma);
        string name = line.substr(comma + 1);
        while (name.length() > 0 && name[0] == ' ') {
            name.erase(0, 1);
        }
        int colon = timeText.find(':');
        int minutes = stoi(timeText.substr(0, colon));
        int seconds = stoi(timeText.substr(colon + 1));
        times.push_back(minutes * 60 + seconds);
        names.push_back(name);
    }
    file.close();
}

void writeLeaderboard(vector<int> &times, vector<string> &names) {
    ofstream file("files/leaderboard.txt");
    for (int i = 0; i < times.size(); i++) {
        file << formatTime(times[i]) << ", " << names[i] << "\n";
    }
    file.close();
}

int addToLeaderboard(int winSeconds, string playerName) {
    vector<int> times;
    vector<string> names;
    readLeaderboard(times, names);

    int position = times.size();
    for (int i = 0; i < times.size(); i++) {
        if (winSeconds < times[i]) {
            position = i;
            break;
        }
    }

    if (position >= 5) {
        return -1;
    }

    times.insert(times.begin() + position, winSeconds);
    names.insert(names.begin() + position, playerName);

    while (times.size() > 5) {
        times.pop_back();
        names.pop_back();
    }

    writeLeaderboard(times, names);
    return position;
}

void leaderboardWindow(int cols, int rows, int newRecord) {
    int width = cols * 16;
    int height = rows * 16 + 50;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(width, height)), "Minesweeper", sf::Style::Close);

    sf::Font font;
    if (!font.openFromFile("files/font.ttf")) {
        cout << "Could not load font" << endl;
        return;
    }

    vector<int> times;
    vector<string> names;
    readLeaderboard(times, names);
    string content = "";
    for (int i = 0; i < times.size(); i++) {
        content += to_string(i + 1) + ".\t" + formatTime(times[i]) + "\t" + names[i];
        if (i == newRecord) {
            content += "*";
        }
        content += "\n\n";
    }

    sf::Text titleText(font, "LEADERBOARD", 20);
    titleText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    titleText.setFillColor(sf::Color::White);
    setText(titleText, width / 2.0f, height / 2.0f - 120);

    sf::Text contentText(font, content, 18);
    contentText.setStyle(sf::Text::Bold);
    contentText.setFillColor(sf::Color::White);
    setText(contentText, width / 2.0f, height / 2.0f + 20);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.clear(sf::Color::Blue);
        window.draw(titleText);
        window.draw(contentText);
        window.display();
    }
}

void gameWindow(int cols, int rows, int mines, string playerName) {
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

    sf::Texture faceHappyTexture;
    sf::Texture faceWinTexture;
    sf::Texture faceLoseTexture;
    sf::Texture debugTexture;
    sf::Texture pauseTexture;
    sf::Texture playTexture;
    sf::Texture leaderboardTexture;
    sf::Texture digitsTexture;
    if (!faceHappyTexture.loadFromFile("files/images/face_happy.png")) {
        cout << "Could not load face_happy.png" << endl;
    }
    if (!faceWinTexture.loadFromFile("files/images/face_win.png")) {
        cout << "Could not load face_win.png" << endl;
    }
    if (!faceLoseTexture.loadFromFile("files/images/face_lose.png")) {
        cout << "Could not load face_lose.png" << endl;
    }
    if (!debugTexture.loadFromFile("files/images/debug.png")) {
        cout << "Could not load debug.png" << endl;
    }
    if (!pauseTexture.loadFromFile("files/images/pause.png")) {
        cout << "Could not load pause.png" << endl;
    }
    if (!playTexture.loadFromFile("files/images/play.png")) {
        cout << "Could not load play.png" << endl;
    }
    if (!leaderboardTexture.loadFromFile("files/images/leaderboard.png")) {
        cout << "Could not load leaderboard.png" << endl;
    }
    if (!digitsTexture.loadFromFile("files/images/digits.png")) {
        cout << "Could not load digits.png" << endl;
    }


    float buttonY = 32 * (rows + 0.5f);
    float faceX = (cols / 2.0f) * 32 - 32;
    float debugX = cols * 32 - 304;
    float pauseX = cols * 32 - 240;
    float leaderboardX = cols * 32 - 176;
    float counterY = 32 * (rows + 0.5f) + 16;



    vector<vector<Tile>> board(rows, vector<Tile>(cols));
    newBoard(board, rows, cols, mines);

    int flagsPlaced = 0;
    bool debugMode = false;
    bool gameWon = false;
    bool gameLost = false;
    bool paused = false;

    auto startTime = chrono::high_resolution_clock::now();
    long long savedMilliseconds = 0;
    bool timerRunning = true;

    // Leaderboard
    bool showLeaderboard = false;
    int newRecord = -1;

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
                    bool gameOver = gameWon || gameLost;

                    if (button == sf::Mouse::Button::Left && !gameOver && !paused) {
                        if (!board[row][col].isFlagged && !board[row][col].isRevealed) {
                            if (board[row][col].isMine) {
                                board[row][col].isRevealed = true;
                                gameLost = true;
                                debugMode = false;
                                savedMilliseconds += millisecondsSince(startTime);
                                timerRunning = false;
                            }
                            else {
                                revealTile(board, row, col, rows, cols);

                                if (checkWin(board, rows, cols)) {
                                    gameWon = true;
                                    debugMode = false;
                                    savedMilliseconds += millisecondsSince(startTime);
                                    timerRunning = false;
                                    for (int r = 0; r < rows; r++) {
                                        for (int c = 0; c < cols; c++) {
                                            if (board[r][c].isMine) {
                                                board[r][c].isFlagged = true;
                                            }
                                        }
                                    }
                                    flagsPlaced = mines;

                                    int winSeconds = savedMilliseconds / 1000;
                                    int position = addToLeaderboard(winSeconds, playerName);
                                    if (position != -1) {
                                        newRecord = position;
                                    }
                                    showLeaderboard = true;
                                }
                            }
                        }
                    }

                    if (button == sf::Mouse::Button::Right && !gameOver && !paused) {
                        if (!board[row][col].isRevealed) {
                            if (board[row][col].isFlagged) {
                                board[row][col].isFlagged = false;
                                flagsPlaced--;
                            }
                            else {
                                board[row][col].isFlagged = true;
                                flagsPlaced++;
                            }
                        }
                    }
                }

                else if (button == sf::Mouse::Button::Left) {
                    bool gameOver = gameWon || gameLost;

                    if (buttonClicked(faceX, buttonY, mouseX, mouseY)) {
                        newBoard(board, rows, cols, mines);
                        flagsPlaced = 0;
                        debugMode = false;
                        gameWon = false;
                        gameLost = false;
                        paused = false;
                        savedMilliseconds = 0;
                        startTime = chrono::high_resolution_clock::now();
                        timerRunning = true;
                    }

                    if (buttonClicked(debugX, buttonY, mouseX, mouseY) && !gameOver && !paused) {
                        debugMode = !debugMode;
                    }

                    if (buttonClicked(leaderboardX, buttonY, mouseX, mouseY)) {
                        showLeaderboard = true;
                    }

                    if (buttonClicked(pauseX, buttonY, mouseX, mouseY) && !gameOver) {
                        if (!paused) {
                            paused = true;
                            savedMilliseconds += millisecondsSince(startTime);
                            timerRunning = false;
                        }
                        else {
                            paused = false;
                            startTime = chrono::high_resolution_clock::now();
                            timerRunning = true;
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

                if (paused || showLeaderboard) {
                    drawImage(window, revealedTexture, x, y);
                }
                else if (board[r][c].isRevealed) {
                    drawImage(window, revealedTexture, x, y);
                    if (board[r][c].isMine) {
                        drawImage(window, mineTexture, x, y);
                    }
                    else if (board[r][c].adjacentMines > 0) {
                        drawImage(window, numberTextures[board[r][c].adjacentMines], x, y);
                    }
                }
                else if (gameLost && board[r][c].isMine) {
                    drawImage(window, revealedTexture, x, y);
                    drawImage(window, mineTexture, x, y);
                }
                else {
                    drawImage(window, hiddenTexture, x, y);
                    if (board[r][c].isFlagged) {
                        drawImage(window, flagTexture, x, y);
                    }
                    if (debugMode && board[r][c].isMine) {
                        drawImage(window, mineTexture, x, y);
                    }
                }
            }
        }

        if (gameWon) {
            drawImage(window, faceWinTexture, faceX, buttonY);
        }
        else if (gameLost) {
            drawImage(window, faceLoseTexture, faceX, buttonY);
        }
        else {
            drawImage(window, faceHappyTexture, faceX, buttonY);
        }
        drawImage(window, debugTexture, debugX, buttonY);
        if (paused) {
            drawImage(window, playTexture, pauseX, buttonY);
        }
        else {
            drawImage(window, pauseTexture, pauseX, buttonY);
        }
        drawImage(window, leaderboardTexture, leaderboardX, buttonY);

        int counter = mines - flagsPlaced;
        if (counter < 0) {
            drawDigit(window, digitsTexture, 10, 12, counterY);
            counter = -counter;
        }
        drawDigit(window, digitsTexture, counter / 100 % 10, 33, counterY);
        drawDigit(window, digitsTexture, counter / 10 % 10, 54, counterY);
        drawDigit(window, digitsTexture, counter % 10, 75, counterY);

        // Timer: minutes and seconds
        long long totalMilliseconds = savedMilliseconds;
        if (timerRunning) {
            totalMilliseconds += millisecondsSince(startTime);
        }
        int totalSeconds = totalMilliseconds / 1000;
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        float minutesX = cols * 32 - 97;
        float secondsX = cols * 32 - 54;
        drawDigit(window, digitsTexture, minutes / 10 % 10, minutesX, counterY);
        drawDigit(window, digitsTexture, minutes % 10, minutesX + 21, counterY);
        drawDigit(window, digitsTexture, seconds / 10, secondsX, counterY);
        drawDigit(window, digitsTexture, seconds % 10, secondsX + 21, counterY);

        window.display();

        if (showLeaderboard) {
            bool wasRunning = timerRunning;
            if (timerRunning) {
                savedMilliseconds += millisecondsSince(startTime);
                timerRunning = false;
            }

            leaderboardWindow(cols, rows, newRecord);

            if (wasRunning) {
                startTime = chrono::high_resolution_clock::now();
                timerRunning = true;
            }
            showLeaderboard = false;

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
            }
        }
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

    gameWindow(cols, rows, mines, playerName);
 
    return 0;
}