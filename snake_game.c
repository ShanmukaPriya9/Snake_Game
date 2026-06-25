#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

Node* head = NULL;
Node* tail = NULL;
int foodX, foodY;
int score = 0;
int gameOver = 0;
int dirX = 1, dirY = 0; 

void resetCursorPosition() { 
    COORD cursorPosition;
    cursorPosition.X = 0;
    cursorPosition.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}
void addHead(int x, int y) {
    Node* newHead = (Node*)malloc(sizeof(Node));
    newHead->x = x;
    newHead->y = y;
    newHead->next = head;
    head = newHead;
    if (tail == NULL) tail = newHead;
}
void removeTail() {
    if (head == tail) return;
    Node* temp = head;
    while (temp->next != tail) {
        temp = temp->next;
    }
    free(tail);
    tail = temp;
    tail->next = NULL;
}
void generateFood() {
    foodX = rand() % WIDTH;
    foodY = rand() % HEIGHT;
}
int checkCollision(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return 1; //With wall
    
    Node* temp = head; //Snake vs snake
    while (temp != NULL) {
        if (temp->x == x && temp->y == y) return 1;
        temp = temp->next;
    }
    return 0;
}
void drawBoard() {
    resetCursorPosition(); 
    for (int i = 0; i < WIDTH + 2; i++) printf("#"); //Top border
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) printf("#"); //Left border
            
            int printed = 0;
            if (i == foodY && j == foodX) {
                printf("@");
                printed = 1;
            } else {
                Node* temp = head;
                while (temp != NULL) {
                    if (temp->x == j && temp->y == i) {
                        if (temp == head) printf("O"); // Head
                        else printf("o"); // Body
                        printed=1;
                        break;
                    } 
                    temp = temp->next;
                }
            }
            if (!printed) printf(" ");
            if (j == WIDTH - 1) printf("#"); //Right border
        }
        printf("\n");
    }
    for (int i = 0; i < WIDTH + 2; i++) printf("#"); //Bottom border
    printf("\n");
    
    printf("Your score: %d\n", score);
}
void updateSnake() {
    int newX = head->x + dirX;
    int newY = head->y + dirY;

    if (checkCollision(newX, newY)) {
        gameOver = 1;
        return;
    }
    addHead(newX, newY);

    if (newX == foodX && newY == foodY) {
        score++;
        generateFood();
    } else {
        removeTail();
    }
}
void input() {  //snake controls
    if (_kbhit()) {
        char ch = _getch();
        if      ((ch == 'w' || ch =='W') && dirY != 1)  { dirX = 0; dirY = -1; }
        else if ((ch == 's' || ch =='S') && dirY != -1) { dirX = 0; dirY = 1; }
        else if ((ch == 'a' || ch =='A') && dirX != 1)  { dirX = -1; dirY = 0; }
        else if ((ch == 'd' || ch =='D') && dirX != -1) { dirX = 1; dirY = 0; }
    }
}
void freeSnake() {
    Node* current = head;
    Node* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
}
void ScoreLog() {
    FILE* file = fopen("Snake scores.txt", "a");
    if (file != NULL) {
        time_t rawTime = time(NULL);
        char* Time = ctime(&rawTime); //Get time from system
        fprintf(file, "Score: %d | on: %s", score, Time);
        fclose(file);
    }
}
int main() {
    srand(time(NULL)); 
    system("cls"); 
    system("color 8f"); //Terminal color
	hideCursor();  
    
    addHead(WIDTH / 2, HEIGHT / 2);
    generateFood();

    while (!gameOver) {
        drawBoard();
        input();
        updateSnake();
        Sleep(50); // Game speed
    }
    printf("\nGame Over! Final Score: %d\n", score);
    freeSnake();
    ScoreLog();
    return 0;
}