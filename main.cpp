#include <iostream>
#include <conio.h> // For _kbhit() and _getch()
#include <windows.h> // For Sleep()
#include <cstdlib> // For rand() and srand()
#include <ctime> // For time()

using namespace std;

class SnakeGame {
private:
    bool gameOver;
    const int width = 20;
    const int height = 20;
    int x, y, fruitX, fruitY, score;
    int tailX[100], tailY[100];
    int tailLength;
    enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
    Direction dir;
    int speed; // Game speed in milliseconds

public:
    SnakeGame(int gameSpeed = 100) {
        speed = gameSpeed;
        Initialize();
    }

    void Initialize() {
        gameOver = false;
        dir = STOP;
        x = width / 2;
        y = height / 2;
        score = 0;
        tailLength = 0;
        
        // Initialize random seed
        srand(time(0));
        
        // Generate fruit position (ensuring it's not on the snake)
        GenerateFruit();
    }

    void GenerateFruit() {
        bool validPosition = false;
        while (!validPosition) {
            fruitX = rand() % width;
            fruitY = rand() % height;
            
            validPosition = true;
            // Check if fruit is on the head
            if (fruitX == x && fruitY == y) {
                validPosition = false;
            }
            
            // Check if fruit is on the tail
            for (int i = 0; i < tailLength; i++) {
                if (tailX[i] == fruitX && tailY[i] == fruitY) {
                    validPosition = false;
                    break;
                }
            }
        }
    }

    void Draw() {
        system("cls"); // Clear the console screen

        // Top border
        for (int i = 0; i < width + 2; i++)
            cout << "#";
        cout << endl;

        // Play area
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (j == 0)
                    cout << "#"; // Left border
                if (i == y && j == x)
                    cout << "O"; // Snake's head
                else if (i == fruitY && j == fruitX)
                    cout << "F"; // Fruit
                else {
                    bool print = false;
                    for (int k = 0; k < tailLength; k++) {
                        if (tailX[k] == j && tailY[k] == i) {
                            cout << "o"; // Snake's tail
                            print = true;
                        }
                    }
                    if (!print)
                        cout << " ";
                }
                if (j == width - 1)
                    cout << "#"; // Right border
            }
            cout << endl;
        }

        // Bottom border
        for (int i = 0; i < width + 2; i++)
            cout << "#";
        cout << endl;

        // Display score and instructions
        cout << "Score: " << score << endl;
        cout << "Controls: W=Up, S=Down, A=Left, D=Right, X=Exit" << endl;
    }

    void Input() {
        if (_kbhit()) { // Check if a key is pressed
            switch (_getch()) { // Get the pressed key
                case 'a':
                    if (dir != RIGHT) dir = LEFT; // Prevent going back into itself
                    break;
                case 'd':
                    if (dir != LEFT) dir = RIGHT;
                    break;
                case 'w':
                    if (dir != DOWN) dir = UP;
                    break;
                case 's':
                    if (dir != UP) dir = DOWN;
                    break;
                case 'x':
                    gameOver = true;
                    break;
            }
        }
    }

    void Logic() {
        // Move the tail
        if (tailLength > 0) {
            int prevX = tailX[0];
            int prevY = tailY[0];
            tailX[0] = x;
            tailY[0] = y;
            
            for (int i = 1; i < tailLength; i++) {
                int tempX = tailX[i];
                int tempY = tailY[i];
                tailX[i] = prevX;
                tailY[i] = prevY;
                prevX = tempX;
                prevY = tempY;
            }
        }

        // Move the head
        switch (dir) {
            case LEFT:
                x--;
                break;
            case RIGHT:
                x++;
                break;
            case UP:
                y--;
                break;
            case DOWN:
                y++;
                break;
            default:
                break;
        }

        // Check for wall collisions
        if (x >= width || x < 0 || y >= height || y < 0)
            gameOver = true;

        // Check for self-collision
        for (int i = 0; i < tailLength; i++)
            if (tailX[i] == x && tailY[i] == y)
                gameOver = true;

        // Check if the snake eats the fruit
        if (x == fruitX && y == fruitY) {
            score += 10;
            GenerateFruit(); // Use the new method to generate fruit
            if (tailLength < 99) // Prevent array overflow
                tailLength++;
        }
    }

    bool isGameOver() {
        return gameOver;
    }

    int getScore() {
        return score;
    }

    int getSpeed() {
        return speed;
    }
};

int main() {
    char choice;
    int difficulty;

    do {
        // Clear any leftover input
        cin.clear();
        fflush(stdin);

        cout << "Welcome to Snake Game!" << endl;
        cout << "Select difficulty level:" << endl;
        cout << "1. Easy (slow)" << endl;
        cout << "2. Medium" << endl;
        cout << "3. Hard (fast)" << endl;
        cout << "Enter your choice (1-3): ";
        cin >> difficulty;

        int gameSpeed;
        switch (difficulty) {
            case 1:
                gameSpeed = 200; // Slower
                break;
            case 2:
                gameSpeed = 100; // Default
                break;
            case 3:
                gameSpeed = 50; // Faster
                break;
            default:
                gameSpeed = 100; // Default
                cout << "Invalid choice. Using medium difficulty." << endl;
                break;
        }

        SnakeGame game(gameSpeed);

        while (!game.isGameOver()) {
            game.Draw();
            game.Input();
            game.Logic();
            Sleep(game.getSpeed()); // Use the game's speed setting
        }

        system("cls");
        cout << "=================================" << endl;
        cout << "        GAME OVER!" << endl;
        cout << "=================================" << endl;
        cout << "Your final score is: " << game.getScore() << endl;
        cout << "=================================" << endl;

        // Ask user if they want to play again
        cout << "\nDo you want to play again? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    cout << "Exiting the game. Thank you for playing!" << endl;
    Sleep(1000); // Small delay before exit

    return 0;
}