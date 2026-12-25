/*
 * Project  : Tic-Tac-Toe Game using Two-Dimensional Arrays and Functions
 * Course   : 26GE005 Problem Solving Using C - Mini Project
 * Modes    : 1) Two players   2) Player vs Computer
 * Concepts : 2D arrays, functions, pointers, structure, loops,
 *            decision making, input validation
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define SIZE 3          /* board is SIZE x SIZE */
#define EMPTY ' '       /* character for an unused cell */

/* Structure to keep the score of the current session */
struct Score {
    int p1Wins;         /* wins of player 1 (X) */
    int p2Wins;         /* wins of player 2 / computer (O) */
    int draws;          /* number of drawn games */
};

/* ---------- Function prototypes ---------- */
void initBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int  isCellFree(char board[SIZE][SIZE], int row, int col);
int  placeMove(char board[SIZE][SIZE], int cell, char symbol);
int  checkWinner(char board[SIZE][SIZE], char symbol);
int  isBoardFull(char board[SIZE][SIZE]);
int  getPlayerMove(char board[SIZE][SIZE], const char *name);
int  getComputerMove(char board[SIZE][SIZE]);
int  findWinningMove(char board[SIZE][SIZE], char symbol);
int  readInt(void);
int  chooseMode(void);
char playGame(int mode);
void updateScore(struct Score *s, char result);
void showScore(const struct Score *s, int mode);

/* ---------- Board handling ---------- */

/* Fill every cell of the board with a blank */
void initBoard(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

/* Print the board. Empty cells show their number (1-9) as a hint */
void displayBoard(char board[SIZE][SIZE])
{
    int i, j;
    printf("\n");
    for (i = 0; i < SIZE; i++) {
        printf("     ");
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY)
                printf(" %d ", i * SIZE + j + 1);
            else
                printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("     ---+---+---\n");
    }
    printf("\n");
}

/* Return 1 if the cell is inside the board and still empty */
int isCellFree(char board[SIZE][SIZE], int row, int col)
{
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return 0;
    return board[row][col] == EMPTY;
}

/* Put symbol in cell number 1-9. Returns 1 if done, 0 if invalid */
int placeMove(char board[SIZE][SIZE], int cell, char symbol)
{
    int row, col;
    if (cell < 1 || cell > SIZE * SIZE)
        return 0;
    row = (cell - 1) / SIZE;
    col = (cell - 1) % SIZE;
    if (!isCellFree(board, row, col))
        return 0;
    board[row][col] = symbol;
    return 1;
}

/* Return 1 if symbol has a full row, column or diagonal */
int checkWinner(char board[SIZE][SIZE], char symbol)
{
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return 1;                       /* row i */
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return 1;                       /* column i */
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return 1;                           /* main diagonal */
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return 1;                           /* other diagonal */
    return 0;
}

/* Return 1 when no empty cell is left */
int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

/* ---------- Input handling ---------- */

/* Read one line and convert it to an integer; -1 if it is not a number */
int readInt(void)
{
    char line[50];
    char *end;
    long value;

    if (fgets(line, sizeof(line), stdin) == NULL)
        exit(0);                            /* input closed (Ctrl+D) */
    value = strtol(line, &end, 10);
    if (end == line)
        return -1;                          /* nothing numeric typed */
    while (*end == ' ' || *end == '\t')
        end++;
    if (*end != '\n' && *end != '\0')
        return -1;                          /* extra characters like "5abc" */
    return (int)value;
}

/* Ask the player for a valid cell number and return it */
int getPlayerMove(char board[SIZE][SIZE], const char *name)
{
    int cell;
    while (1) {
        printf("%s, enter a cell number (1-9): ", name);
        cell = readInt();
        if (cell < 1 || cell > 9) {
            printf("  Invalid input. Please type a number from 1 to 9.\n");
            continue;
        }
        if (!isCellFree(board, (cell - 1) / SIZE, (cell - 1) % SIZE)) {
            printf("  That cell is already taken. Try another one.\n");
            continue;
        }
        return cell;
    }
}

/* ---------- Computer player ---------- */

/* Find an empty cell where symbol would win next move; 0 if none.
   Each cell is tried temporarily and then restored. */
int findWinningMove(char board[SIZE][SIZE], char symbol)
{
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = symbol;
                if (checkWinner(board, symbol)) {
                    board[i][j] = EMPTY;
                    return i * SIZE + j + 1;
                }
                board[i][j] = EMPTY;
            }
        }
    }
    return 0;
}

/* Computer (O) strategy: win > block > centre > corner > any cell */
int getComputerMove(char board[SIZE][SIZE])
{
    int cell, k;
    int corners[4] = {1, 3, 7, 9};

    cell = findWinningMove(board, 'O');     /* 1. win if possible */
    if (cell) return cell;
    cell = findWinningMove(board, 'X');     /* 2. block the human */
    if (cell) return cell;
    if (board[1][1] == EMPTY) return 5;     /* 3. take the centre */
    for (k = 0; k < 4; k++)                 /* 4. take a corner */
        if (board[(corners[k] - 1) / SIZE][(corners[k] - 1) % SIZE] == EMPTY)
            return corners[k];
    for (cell = 1; cell <= 9; cell++)       /* 5. any free cell */
        if (board[(cell - 1) / SIZE][(cell - 1) % SIZE] == EMPTY)
            return cell;
    return 0;
}

/* ---------- Game flow ---------- */

/* Show the menu and return 1 (two players) or 2 (vs computer) */
int chooseMode(void)
{
    int mode;
    while (1) {
        printf("\n===== TIC-TAC-TOE =====\n");
        printf("1. Two Players\n");
        printf("2. Player vs Computer\n");
        printf("Choose mode (1 or 2): ");
        mode = readInt();
        if (mode == 1 || mode == 2)
            return mode;
        printf("Invalid choice. Please enter 1 or 2.\n");
    }
}

/* Play one full game. Returns 'X' or 'O' for the winner, 'D' for a draw */
char playGame(int mode)
{
    char board[SIZE][SIZE];
    char current = 'X';
    int cell;

    initBoard(board);
    while (1) {
        displayBoard(board);
        if (current == 'X') {
            cell = getPlayerMove(board, mode == 1 ? "Player 1 (X)" : "You (X)");
        } else if (mode == 1) {
            cell = getPlayerMove(board, "Player 2 (O)");
        } else {
            cell = getComputerMove(board);
            printf("Computer (O) chooses cell %d\n", cell);
        }
        placeMove(board, cell, current);

        if (checkWinner(board, current)) {
            displayBoard(board);
            return current;
        }
        if (isBoardFull(board)) {
            displayBoard(board);
            return 'D';
        }
        current = (current == 'X') ? 'O' : 'X';   /* switch turn */
    }
}

/* Update the score using a pointer to the structure */
void updateScore(struct Score *s, char result)
{
    if (result == 'X')      s->p1Wins++;
    else if (result == 'O') s->p2Wins++;
    else                    s->draws++;
}

/* Display the scoreboard */
void showScore(const struct Score *s, int mode)
{
    printf("\n----- SCOREBOARD -----\n");
    printf("%-16s : %d\n", mode == 1 ? "Player 1 (X)" : "You (X)", s->p1Wins);
    printf("%-16s : %d\n", mode == 1 ? "Player 2 (O)" : "Computer (O)", s->p2Wins);
    printf("%-16s : %d\n", "Draws", s->draws);
    printf("----------------------\n");
}

int main(void)
{
    struct Score score = {0, 0, 0};
    int mode;
    char result, again;
    char line[50];

    mode = chooseMode();
    do {
        result = playGame(mode);
        if (result == 'D')
            printf("It's a draw!\n");
        else if (result == 'X')
            printf("%s wins!\n", mode == 1 ? "Player 1 (X)" : "You (X)");
        else
            printf("%s wins!\n", mode == 1 ? "Player 2 (O)" : "Computer (O)");

        updateScore(&score, result);
        showScore(&score, mode);

        printf("Play again? (y/n): ");
        if (fgets(line, sizeof(line), stdin) == NULL)
            break;
        again = (char)tolower((unsigned char)line[0]);
    } while (again == 'y');

    printf("Thanks for playing!\n");
    return 0;
}
