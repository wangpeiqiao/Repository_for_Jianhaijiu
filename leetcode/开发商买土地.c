#include "stdio.h"
#include "math.h"
#include "limits.h"

int min(int a, int b) {
    return a > b ? b : a;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    int matrix[100][100] = {0};
    int sum_line[100] = {0};
    int sum_col[100] = {0};
    int sum = 0;
    int res = INT_MAX;
    int i = 0, j = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &matrix[i][j]);
            sum_line[i] += matrix[i][j];
        }
        sum += sum_line[i];
        if (i > 0) {
            sum_line[i] += sum_line[i - 1];
        }
    }

    for (j = 0; j < m; j++) {
        for (i = 0; i < n; i++) {
            sum_col[j] += matrix[i][j];
        }
        if (j > 0) {
            sum_col[j] += sum_col[j - 1];
        }
        res = min(abs(sum - sum_col[j] - sum_col[j]), res);
    }

    for (i = 0; i < n; i++) {
        res = min(abs(sum - sum_line[i] - sum_line[i]), res);
    }
    printf("%d\n", res);
    return 0;
}