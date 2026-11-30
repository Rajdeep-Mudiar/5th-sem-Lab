#include <stdio.h>

int max[100][100];
int alloc[100][100];
int need[100][100];
int avail[100];
int n, r;

void input();
void show();
void cal();

int main() {
    printf("\n********** Banker's Algorithm ************\n");

    input();
    show();
    cal();

    return 0;
}

void input() {
    int i, j;

    printf("Enter the no of Processes: ");
    scanf("%d", &n);

    printf("Enter the no of resource instances: ");
    scanf("%d", &r);

    printf("Enter the Max Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter the Allocation Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("Enter the Available Resources:\n");
    for (j = 0; j < r; j++) {
        scanf("%d", &avail[j]);
    }
}

void show() {
    int i, j;

    // Calculate Need Matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    printf("\nProcess\tAllocation\tMax\t\tAvailable\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t", i);

        for (j = 0; j < r; j++) {
            printf("%d ", alloc[i][j]);
        }

        printf("\t\t");

        for (j = 0; j < r; j++) {
            printf("%d ", max[i][j]);
        }

        printf("\t\t");

        if (i == 0) {
            for (j = 0; j < r; j++) {
                printf("%d ", avail[j]);
            }
        }

        printf("\n");
    }

    printf("\nNeed Matrix:\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t", i);

        for (j = 0; j < r; j++) {
            printf("%d ", need[i][j]);
        }

        printf("\n");
    }
}

void cal() {
    int finish[100] = {0};
    int safe[100];
    int work[100];
    int i, j, count = 0, flag;

    // Copy available resources
    for (j = 0; j < r; j++) {
        work[j] = avail[j];
    }

    // Find safe sequence
    while (count < n) {
        flag = 0;

        for (i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int c = 0;

                for (j = 0; j < r; j++) {
                    if (need[i][j] <= work[j]) {
                        c++;
                    }
                }

                if (c == r) {
                    for (j = 0; j < r; j++) {
                        work[j] += alloc[i][j];
                    }

                    safe[count] = i;
                    count++;

                    finish[i] = 1;
                    flag = 1;
                }
            }
        }

        if (flag == 0) {
            break;
        }
    }

    if (count == n) {
        printf("\nThe system is in a safe state.\n");

        printf("Safe Sequence: ");

        for (i = 0; i < n; i++) {
            printf("P%d", safe[i]);

            if (i != n - 1) {
                printf(" -> ");
            }
        }

        printf("\n");
    }
    else {
        printf("\nThe system is in an unsafe state.\n");
    }
}