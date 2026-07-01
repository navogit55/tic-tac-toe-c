#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 9
#define INF_SCORE 1000000000

char board[MAX_SIZE][MAX_SIZE];
int size;
int player1Score = 0;
int player2Score = 0;

// ---------- Utility ----------
void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int readIntInRange(const char *prompt, int min, int max) {
    char line[128];
    long value;
    char *end;

    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            printf("\nInput stream ended. Exiting game.\n");
            exit(0);
        }

        value = strtol(line, &end, 10);
        while (*end != '\0' && isspace((unsigned char)*end)) {
            end++;
        }

        if (end == line || *end != '\0') {
            printf("Enter a valid number.\n");
            continue;
        }

        if (value < min || value > max) {
            printf("Enter a value between %d and %d.\n", min, max);
            continue;
        }

        return (int)value;
    }
}

char readYesNo(const char *prompt) {
    char line[32];

    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            printf("\nInput stream ended. Exiting game.\n");
            exit(0);
        }

        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace((unsigned char)line[i])) {
                continue;
            }

            char c = (char)tolower((unsigned char)line[i]);
            if (c == 'y' || c == 'n') {
                return c;
            }
            break;
        }

        printf("Enter y or n.\n");
    }
}

void initializeBoard(void) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            board[i][j] = ' ';
        }
    }
}

void showPositionGuide(void) {
    int maxPos = size * size;
    int width = 1;

    while (maxPos >= 10) {
        width++;
        maxPos /= 10;
    }

    printf("\nPosition Guide:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%*d ", width, i * size + j + 1);
        }
        printf("\n");
    }
}

void drawBoard(void) {
    printf("\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf(" %c ", board[i][j]);
            if (j < size - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < size - 1) {
            for (int k = 0; k < size; k++) {
                printf("---");
                if (k < size - 1) {
                    printf("+");
                }
            }
            printf("\n");
        }
    }
}

// ---------- Game Logic ----------
int checkWin(char mark) {
    for (int i = 0; i < size; i++) {
        int row = 1;
        int col = 1;
        for (int j = 0; j < size; j++) {
            if (board[i][j] != mark) {
                row = 0;
            }
            if (board[j][i] != mark) {
                col = 0;
            }
        }
        if (row || col) {
            return 1;
        }
    }

    int d1 = 1;
    int d2 = 1;
    for (int i = 0; i < size; i++) {
        if (board[i][i] != mark) {
            d1 = 0;
        }
        if (board[i][size - i - 1] != mark) {
            d2 = 0;
        }
    }
    return d1 || d2;
}

int isDraw(void) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

// ---------- AI ----------
int evaluateLine(int oCount, int xCount) {
    if (oCount > 0 && xCount > 0) {
        return 0;
    }
    if (oCount == 0 && xCount == 0) {
        return 1;
    }

    int score = 1;
    int pieces = (oCount > 0) ? oCount : xCount;
    for (int i = 0; i < pieces; i++) {
        score *= 10;
    }
    return (oCount > 0) ? score : -score;
}

int evaluateBoard(void) {
    int score = 0;

    for (int i = 0; i < size; i++) {
        int rowO = 0;
        int rowX = 0;
        int colO = 0;
        int colX = 0;

        for (int j = 0; j < size; j++) {
            if (board[i][j] == 'O') {
                rowO++;
            } else if (board[i][j] == 'X') {
                rowX++;
            }

            if (board[j][i] == 'O') {
                colO++;
            } else if (board[j][i] == 'X') {
                colX++;
            }
        }

        score += evaluateLine(rowO, rowX);
        score += evaluateLine(colO, colX);
    }

    int d1O = 0;
    int d1X = 0;
    int d2O = 0;
    int d2X = 0;
    for (int i = 0; i < size; i++) {
        if (board[i][i] == 'O') {
            d1O++;
        } else if (board[i][i] == 'X') {
            d1X++;
        }

        if (board[i][size - i - 1] == 'O') {
            d2O++;
        } else if (board[i][size - i - 1] == 'X') {
            d2X++;
        }
    }

    score += evaluateLine(d1O, d1X);
    score += evaluateLine(d2O, d2X);

    return score;
}

int minimaxExact3x3(int depth, int isMax) {
    if (checkWin('O')) {
        return 100 - depth;
    }
    if (checkWin('X')) {
        return depth - 100;
    }
    if (isDraw()) {
        return 0;
    }

    if (isMax) {
        int best = -INF_SCORE;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    int score = minimaxExact3x3(depth + 1, 0);
                    board[i][j] = ' ';
                    if (score > best) {
                        best = score;
                    }
                }
            }
        }
        return best;
    } else {
        int best = INF_SCORE;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    int score = minimaxExact3x3(depth + 1, 1);
                    board[i][j] = ' ';
                    if (score < best) {
                        best = score;
                    }
                }
            }
        }
        return best;
    }
}

int searchDepthForSize(void) {
    if (size <= 4) {
        return 4;
    }
    if (size <= 6) {
        return 3;
    }
    return 2;
}

int minimaxHeuristic(int depth, int isMax, int alpha, int beta) {
    if (checkWin('O')) {
        return 500000 + depth;
    }
    if (checkWin('X')) {
        return -500000 - depth;
    }
    if (isDraw() || depth == 0) {
        return evaluateBoard();
    }

    if (isMax) {
        int best = -INF_SCORE;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    int score = minimaxHeuristic(depth - 1, 0, alpha, beta);
                    board[i][j] = ' ';

                    if (score > best) {
                        best = score;
                    }
                    if (best > alpha) {
                        alpha = best;
                    }
                    if (beta <= alpha) {
                        return best;
                    }
                }
            }
        }
        return best;
    } else {
        int best = INF_SCORE;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    int score = minimaxHeuristic(depth - 1, 1, alpha, beta);
                    board[i][j] = ' ';

                    if (score < best) {
                        best = score;
                    }
                    if (best < beta) {
                        beta = best;
                    }
                    if (beta <= alpha) {
                        return best;
                    }
                }
            }
        }
        return best;
    }
}

int findImmediateMove(char mark, int *outRow, int *outCol) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = mark;
                if (checkWin(mark)) {
                    board[i][j] = ' ';
                    *outRow = i;
                    *outCol = j;
                    return 1;
                }
                board[i][j] = ' ';
            }
        }
    }
    return 0;
}

int positionalBonus(int row, int col) {
    int center = size / 2;
    int distance = abs(row - center) + abs(col - center);
    return size - distance;
}

void bestMove3x3(void) {
    int bestScore = -INF_SCORE;
    int moveRow = -1;
    int moveCol = -1;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int score = minimaxExact3x3(0, 0);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }

    if (moveRow == -1) {
        for (int i = 0; i < size && moveRow == -1; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    moveRow = i;
                    moveCol = j;
                    break;
                }
            }
        }
    }

    board[moveRow][moveCol] = 'O';
}

void bestMoveLargeBoard(void) {
    int moveRow = -1;
    int moveCol = -1;

    if (findImmediateMove('O', &moveRow, &moveCol)) {
        board[moveRow][moveCol] = 'O';
        return;
    }

    if (findImmediateMove('X', &moveRow, &moveCol)) {
        board[moveRow][moveCol] = 'O';
        return;
    }

    int depth = searchDepthForSize();
    int bestScore = -INF_SCORE;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int score;

                if (checkWin('O')) {
                    score = 500000;
                } else {
                    score = minimaxHeuristic(depth - 1, 0, -INF_SCORE, INF_SCORE);
                }
                board[i][j] = ' ';

                score += positionalBonus(i, j);
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }

    if (moveRow == -1) {
        for (int i = 0; i < size && moveRow == -1; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == ' ') {
                    moveRow = i;
                    moveCol = j;
                    break;
                }
            }
        }
    }

    board[moveRow][moveCol] = 'O';
}

void aiMove(void) {
    if (size == 3) {
        bestMove3x3();
    } else {
        bestMoveLargeBoard();
    }
}

// ---------- Player Move ----------
void playerMove(char mark) {
    int choice;

    while (1) {
        choice = readIntInRange("Enter position: ", 1, size * size);
        int row = (choice - 1) / size;
        int col = (choice - 1) % size;

        if (board[row][col] == ' ') {
            board[row][col] = mark;
            return;
        }

        printf("That position is already taken. Try again.\n");
    }
}

// ---------- Save History ----------
void saveMatchResult(const char *winner, int mode) {
    FILE *file = fopen("history.txt", "a");
    if (file == NULL) {
        printf("Error saving file!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tmInfo = localtime(&now);
    char timestamp[32] = "unknown-time";

    if (tmInfo != NULL) {
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tmInfo);
    }

    fprintf(file, "%s | Board: %dx%d | Mode: %s | Winner: %s\n",
            timestamp, size, size, (mode == 1) ? "PVP" : "PVAI", winner);
    fclose(file);
}

// ---------- MAIN ----------
int main(void) {
    srand((unsigned int)time(NULL));
    char replay;

    printf("Tic-Tac-Toe\n");
    size = readIntInRange("Enter board size (3-9): ", 3, 9);
    int mode = readIntInRange("1. Player vs Player\n2. Player vs AI\nChoose: ", 1, 2);

    do {
        initializeBoard();
        char winner[20] = "Draw";

        while (1) {
            clearScreen();
            printf("Board: %dx%d\n", size, size);
            showPositionGuide();
            drawBoard();

            printf("\nPlayer 1 (X)\n");
            playerMove('X');

            if (checkWin('X')) {
                strcpy(winner, "Player 1");
                player1Score++;
                break;
            }

            if (isDraw()) {
                break;
            }

            clearScreen();
            printf("Board: %dx%d\n", size, size);
            showPositionGuide();
            drawBoard();

            if (mode == 1) {
                printf("\nPlayer 2 (O)\n");
                playerMove('O');
            } else {
                printf("\nAI is thinking...\n");
                aiMove();
            }

            if (checkWin('O')) {
                strcpy(winner, (mode == 1) ? "Player 2" : "AI");
                player2Score++;
                break;
            }

            if (isDraw()) {
                break;
            }
        }

        clearScreen();
        printf("Final board (%dx%d):\n", size, size);
        drawBoard();
        printf("\nWinner: %s\n", winner);
        printf("Score -> P1: %d | P2/AI: %d\n", player1Score, player2Score);

        saveMatchResult(winner, mode);
        replay = readYesNo("Play again? (y/n): ");
    } while (replay == 'y');

    printf("Game history saved in history.txt\n");
    return 0;
}
