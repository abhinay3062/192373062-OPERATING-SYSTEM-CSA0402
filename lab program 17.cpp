#include <stdio.h>

int main() {
    int n, m, i, j, k;

    printf("Enter number of processes and resources: ");
    scanf("%d %d", &n, &m);

    int alloc[n][m], max[n][m], avail[m];
    int need[n][m], finish[n], seq[n];

    printf("Enter Allocation matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("Enter Max matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("Enter Available resources:\n");
    for (j = 0; j < m; j++)
        scanf("%d", &avail[j]);

    for (i = 0; i < n; i++) {
        finish[i] = 0;
        for (j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    }

    int cnt = 0;
    while (cnt < n) {
        int progressed = 0;

        for (i = 0; i < n; i++) {
            if (finish[i]) continue;

            
            for (j = 0; j < m; j++)
                if (need[i][j] > avail[j]) break;

            if (j == m) {
               
                for (k = 0; k < m; k++)
                    avail[k] += alloc[i][k];

                finish[i] = 1;
                seq[cnt++] = i;
                progressed = 1;
            }
        }

        if (!progressed) break;
    }

    if (cnt == n) {
        printf("\nSystem is in a SAFE state.\nSafe sequence: ");
        for (i = 0; i < n; i++) {
            printf("P%d", seq[i]);
            if (i != n - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("\nSystem is NOT in a safe state (deadlock possible).\n");
        printf("Processes that could finish: %d out of %d\n", cnt, n);
    }

    return 0;
}

