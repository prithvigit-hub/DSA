#include <stdio.h>

#define MAX 10

void toSparse(int mat[MAX][MAX], int r, int c, int sp[101][3]) {
    int i, j, k = 1;
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            if (mat[i][j] != 0) {
                sp[k][0] = i;
                sp[k][1] = j;
                sp[k][2] = mat[i][j];
                k++;
            }
        }
    }
    sp[0][0] = r;
    sp[0][1] = c;
    sp[0][2] = k - 1;
}

void inputMatrix(int sp[101][3], char name) {
    int mat[MAX][MAX], r, c, i, j;
    printf("\nMatrix %c ke rows aur cols daalein: ", name);
    scanf("%d %d", &r, &c);

    printf("Elements daalein (%d x %d):\n", r, c);
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++)
            scanf("%d", &mat[i][j]);

    toSparse(mat, r, c, sp);
}

void displaySparse(int sp[101][3], const char *title) {
    int k;
    printf("\n--- %s (Triplet Form) ---\n", title);
    printf("Row\tCol\tValue\n");
    for (k = 0; k <= sp[0][2]; k++)
        printf("%d\t%d\t%d\n", sp[k][0], sp[k][1], sp[k][2]);
}

void transposeSparse(int a[101][3], int res[101][3]) {
    int col, k, next = 1;
    res[0][0] = a[0][1];
    res[0][1] = a[0][0];
    res[0][2] = a[0][2];

    for (col = 0; col < a[0][1]; col++) {
        for (k = 1; k <= a[0][2]; k++) {
            if (a[k][1] == col) {
                res[next][0] = a[k][1];
                res[next][1] = a[k][0];
                res[next][2] = a[k][2];
                next++;
            }
        }
    }
}

void addSparse(int a[101][3], int b[101][3], int res[101][3]) {
    int i = 1, j = 1, k = 1, cols = a[0][1];
    if (a[0][0] != b[0][0] || a[0][1] != b[0][1]) {
        printf("\nAddition possible nahi hai (size same nahi hai)!\n");
        return;
    }

    while (i <= a[0][2] && j <= b[0][2]) {
        int posA = a[i][0] * cols + a[i][1];
        int posB = b[j][0] * cols + b[j][1];

        if (posA < posB) {
            res[k][0] = a[i][0]; res[k][1] = a[i][1]; res[k][2] = a[i][2];
            i++; k++;
        } else if (posA > posB) {
            res[k][0] = b[j][0]; res[k][1] = b[j][1]; res[k][2] = b[j][2];
            j++; k++;
        } else {
            int sum = a[i][2] + b[j][2];
            if (sum != 0) {
                res[k][0] = a[i][0]; res[k][1] = a[i][1]; res[k][2] = sum;
                k++;
            }
            i++; j++;
        }
    }
    while (i <= a[0][2]) {
        res[k][0] = a[i][0]; res[k][1] = a[i][1]; res[k][2] = a[i][2];
        i++; k++;
    }
    while (j <= b[0][2]) {
        res[k][0] = b[j][0]; res[k][1] = b[j][1]; res[k][2] = b[j][2];
        j++; k++;
    }

    res[0][0] = a[0][0];
    res[0][1] = a[0][1];
    res[0][2] = k - 1;
    displaySparse(res, "A + B");
}

int main() {
    int A[101][3], B[101][3], res[101][3];
    int choice;

    inputMatrix(A, 'A');
    inputMatrix(B, 'B');

    do {
        printf("\n1. Display A & B\n2. Add (A + B)\n3. Transpose A\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            displaySparse(A, "Matrix A");
            displaySparse(B, "Matrix B");
        } else if (choice == 2) {
            addSparse(A, B, res);
        } else if (choice == 3) {
            transposeSparse(A, res);
            displaySparse(res, "Transpose of A");
        }
    } while (choice != 4);

    return 0;
}