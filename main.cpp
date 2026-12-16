#include <stdio.h>
#include <stdlib.h>

#define MAX_K 15

int Matrix(int board[MAX_K][MAX_K], int row, int col, int K) {
    // столбец выше текущей строки
    for (int i = 0; i < row; i++) {
        if (board[i][col] == 1) return 0;
    }
    // левая верхняя диагональ
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) return 0;
    }
    // правая верхняя диагональ
    for (int i = row - 1, j = col + 1; i >= 0 && j < K; i--, j++) {
        if (board[i][j] == 1) return 0;
    }
    return 1;
}

// рекурсивный перебор по строкам
void MatrixRec(int board[MAX_K][MAX_K], int row, int K, int *count) {
    if (row == K) {
        (*count)++;
        // расстановка
        for (int i = 0; i < K; i++) {
            for (int j = 0; j < K; j++) {
                if (board[i][j] == 1) printf("%3d", j + 1);
            }
        }
        printf("\n");
        return;
    }

    for (int col = 0; col < K; col++) {
        if (Matrix(board, row, col, K)) {
            board[row][col] = 1; // ставим ферзя
            MatrixRec(board, row + 1, K, count);
            board[row][col] = 0; // убираем ферзя
        }
    }
}

void SolveMatrix(int K) {
    int board[MAX_K][MAX_K] = {0};
    int count = 0;
    printf("SolveMatrix\n");
    MatrixRec(board, 0, K, &count);
    printf("var = %d\n\n", count);
}

void QueenKostyukRec(int j, int K, int Q[], int S[], int R[], int L[], int *ch) {
    for (int i = 1; i <= K; i++) {
        // свободна ли строка и обе диагонали
        if (S[i] == 0 && R[j - i + K] == 0 && L[j + i] == 0) {
            // занимаем линии и записываем позицию ферзя
            S[i] = 1;
            R[j - i + K] = 1;
            L[j + i] = 1;
            Q[j] = i;

            if (j == K) {
                (*ch)++;
                for (int k = 1; k <= K; k++) {
                    printf("%3d", Q[k]);
                }
                printf("\n");
            } else {
                QueenKostyukRec(j + 1, K, Q, S, R, L, ch);
            }

            // освобождаем линии для следующих вариантов
            S[i] = 0;
            R[j - i + K] = 0;
            L[j + i] = 0;
        }
    }
}

void QueenKostyuk(int K) {
    int Q[MAX_K + 1] = {0};
    int S[MAX_K + 1] = {0};
    int R[2 * MAX_K + 1] = {0}; // избегаем отрицательных индексов
    int L[2 * MAX_K + 1] = {0};
    int ch = 0;

    printf("QueenKostuk\n");
    QueenKostyukRec(1, K, Q, S, R, L, &ch);
    printf("var = %d\n", ch);
}

int main() {
    int K;
    printf("Enter K: ");
    if (scanf("%d", &K) == 1 && K > 0 && K <= MAX_K) {
        SolveMatrix(K);
        QueenKostyuk(K);
    }
    return 0;
}
