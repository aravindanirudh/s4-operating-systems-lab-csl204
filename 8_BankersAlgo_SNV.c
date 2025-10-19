#include <stdio.h>
int main() {
    int n, m, i, j, k;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    printf("Enter the number of resources: ");
    scanf("%d", &m);

    // Allocation Matrix
    int alloc[n][m];
    printf("Enter the allocation matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);
    }

    // Maximum Matrix
    int max[n][m];
    printf("Enter the maximum matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            scanf("%d", &max[i][j]);
    }

    // Maximum available resources
    int max_res[m];
    printf("Enter the maximum amount of each resource:\n");
    for (j = 0; j < m; j++)
        scanf("%d", &max_res[j]);

    // Calculating available resources
    int avail[m];
    for (j = 0; j < m; j++) {
        int total_allocated = 0;
        for (i = 0; i < n; i++)
            total_allocated += alloc[i][j];
        avail[j] = max_res[j] - total_allocated;
    }

    int need[n][m];
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    printf("\n");

    printf("Processes\tAllocation\tMaximum\t\tAvailable\tNeed\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t", i);
        for (j = 0; j < m; j++)
            printf("%d ", alloc[i][j]);
        printf("\t\t");
        for (j = 0; j < m; j++)
            printf("%d ", max[i][j]);
        printf("\t\t");
        if (i == 0) {
            for (j = 0; j < m; j++)
                printf("%d ", avail[j]);
        }
        printf("\t\t");
        for (j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    int f[n], ans[n], ind = 0;
    for (k = 0; k < n; k++)
        f[k] = 0;
    int y = 0;
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            if (f[i] == 0) {
                int flag = 0;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }

                if (flag == 0) {
                    ans[ind++] = i;
                    for (y = 0; y < m; y++)
                        avail[y] += alloc[i][y];
                    f[i] = 1;
                }
            }
        }
    }
    int flag = 1;
    for (i = 0; i < n; i++) {
        if (f[i] == 0) {
            flag = 0;
            printf("\nThe system is not in a safe state.\n");
            break;
        }
    }
    if (flag == 1) {
        printf("\nFollowing is the safe sequence:\n");
        for (i = 0; i < n - 1; i++)
            printf("P%d -> ", ans[i]);
        printf("P%d\n", ans[n - 1]);
    }
    return 0;
}

