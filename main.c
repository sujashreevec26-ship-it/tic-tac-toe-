#include <stdio.h>
#include <stdbool.h>

#define SIZE 3

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n     1   2   3\n");
    for (int i = 0; i < SIZE; i++) {
        printf("  %d  ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
            if (j < SIZE - 1) printf(" | ");
        }
        printf("\n");
        if (i < SIZE - 1) printf("     ---------\n");
    }
    printf("\n");
}

bool isValidMove(char board[SIZE][SIZE], int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ';
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}

bool checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;
    return false;
}

bool isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

char switchPlayer(char player) {
    return (player == 'X') ? 'O' : 'X';
}

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    char board[SIZE][SIZE];
    char player;
    char again;

    do {
        initBoard(board);
        player = 'X';
        bool gameOver = false;

        printf("=== TIC-TAC-TOE ===\n");

        while (!gameOver) {
            printBoard(board);

            int row, col;
            printf("Player %c, enter row and column (1-3): ", player);

            if (scanf("%d %d", &row, &col) != 2) {
                clearInput();
                printf("Invalid input. Enter two numbers.\n");
                continue;
            }

            row--;
            col--;

            if (!isValidMove(board, row, col)) {
                printf("Invalid move. Try again.\n");
                continue;
            }

            makeMove(board, row, col, player);

            if (checkWin(board, player)) {
                printBoard(board);
                printf("Player %c wins!\n", player);
                gameOver = true;
            } else if (isDraw(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                gameOver = true;
            } else {
                player = switchPlayer(player);
            }
        }

        printf("Play again? (y/n): ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}