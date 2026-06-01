#include <stdio.h>

// O(n) efficient approach: start from top-right corner
int searchMatrix(int matrix[][100], int n, int key) {
    int row = 0, col = n - 1;

    while (row < n && col >= 0) {
        if (matrix[row][col] == key)
            return 1; // Found
        else if (matrix[row][col] > key)
            col--; // Eliminate column
        else
            row++; // Eliminate row
    }
    return 0; // Not found
}

int main() {
    int n;
    printf("Enter matrix size (n x n): ");
    scanf("%d", &n);

    int matrix[100][100];
    printf("Enter elements (each row sorted, columns sorted):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &matrix[i][j]);

    int key;
    printf("Enter key to search: ");
    scanf("%d", &key);

    if (searchMatrix(matrix, n, key))
        printf("Key %d FOUND in matrix.\n", key);
    else
        printf("Key %d NOT found.\n", key);

    return 0;
}