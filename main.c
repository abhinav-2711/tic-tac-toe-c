/*
 * Tic-Tac-Toe
 * A terminal game for two players, or one player against the computer.
 * The computer wins if it can, blocks you if it must, and otherwise takes
 * the centre, then a corner, then any free square.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

static char board[SIZE * SIZE];

static const int lines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void reset_board(void) {
    for (int i = 0; i < SIZE * SIZE; i++) {
        board[i] = '1' + i;
    }
}

static void print_board(void) {
    printf("\n");
    for (int r = 0; r < SIZE; r++) {
        printf(" %c | %c | %c \n", board[r * 3], board[r * 3 + 1], board[r * 3 + 2]);
        if (r < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

static int is_free(int pos) {
    return board[pos] != 'X' && board[pos] != 'O';
}

static char winner(void) {
    for (int i = 0; i < 8; i++) {
        char a = board[lines[i][0]];
        if ((a == 'X' || a == 'O') && a == board[lines[i][1]] && a == board[lines[i][2]]) {
            return a;
        }
    }
    return ' ';
}

static int board_full(void) {
    for (int i = 0; i < SIZE * SIZE; i++) {
        if (is_free(i)) {
            return 0;
        }
    }
    return 1;
}

/* Returns a square that completes a line for `mark`, or -1. */
static int find_winning_move(char mark) {
    for (int i = 0; i < 8; i++) {
        int count = 0, empty = -1;
        for (int j = 0; j < 3; j++) {
            int pos = lines[i][j];
            if (board[pos] == mark) {
                count++;
            } else if (is_free(pos)) {
                empty = pos;
            }
        }
        if (count == 2 && empty != -1) {
            return empty;
        }
    }
    return -1;
}

static int computer_move(char me, char opponent) {
    int move = find_winning_move(me);
    if (move != -1) return move;

    move = find_winning_move(opponent);
    if (move != -1) return move;

    if (is_free(4)) return 4;

    int corners[4] = {0, 2, 6, 8};
    int free_corners[4], n = 0;
    for (int i = 0; i < 4; i++) {
        if (is_free(corners[i])) {
            free_corners[n++] = corners[i];
        }
    }
    if (n > 0) return free_corners[rand() % n];

    for (int i = 0; i < SIZE * SIZE; i++) {
        if (is_free(i)) return i;
    }
    return -1;
}

static int ask_human_move(char mark) {
    int choice;
    while (1) {
        printf("Player %c, choose a square (1-9): ", mark);
        if (scanf("%d", &choice) == 1) {
            clear_line();
            if (choice >= 1 && choice <= 9 && is_free(choice - 1)) {
                return choice - 1;
            }
            printf("That square is not available. Try again.\n");
        } else {
            if (feof(stdin)) {
                exit(0);
            }
            clear_line();
            printf("Please enter a number from 1 to 9.\n");
        }
    }
}

static void play_game(int vs_computer) {
    reset_board();
    char current = 'X';

    while (1) {
        print_board();
        int move;
        if (vs_computer && current == 'O') {
            move = computer_move('O', 'X');
            printf("Computer plays square %d.\n", move + 1);
        } else {
            move = ask_human_move(current);
        }
        board[move] = current;

        char w = winner();
        if (w != ' ') {
            print_board();
            if (vs_computer && w == 'O') {
                printf("The computer wins!\n");
            } else if (vs_computer) {
                printf("You win! Well played.\n");
            } else {
                printf("Player %c wins!\n", w);
            }
            return;
        }
        if (board_full()) {
            print_board();
            printf("It's a draw.\n");
            return;
        }
        current = (current == 'X') ? 'O' : 'X';
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    int choice;
    do {
        printf("\n===== Tic-Tac-Toe =====\n");
        printf("1. Two players\n");
        printf("2. Play against the computer\n");
        printf("0. Quit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                break;
            }
            clear_line();
            choice = -1;
        } else {
            clear_line();
        }

        if (choice == 1) {
            play_game(0);
        } else if (choice == 2) {
            play_game(1);
        } else if (choice != 0) {
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    printf("Thanks for playing!\n");
    return 0;
}
