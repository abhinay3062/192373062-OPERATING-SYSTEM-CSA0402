#include <stdio.h>

int main() {
    int n, i, j, temp;
    float avg_wait = 0, avg_tat = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int pid[n], bt[n], wt[n], tat[n];

    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Burst Time for Process %d: ", pid[i]);
        scanf("%d", &bt[i]);
    }

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (bt[i] > bt[j]) {
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    wt[0] = 0; 
    for (i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    for (i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
    }

    for (i = 0; i < n; i++) {
        avg_wait += wt[i];
        avg_tat += tat[i];
    }

    avg_wait /= n;
    avg_tat /= n;

    printf("\n------------------------------------------------------\n");
    printf("Process\tBurst Time\tWaiting Time\tTurnaround Time\n");
    printf("------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n", pid[i], bt[i], wt[i], tat[i]);
    }

    printf("------------------------------------------------------\n");
    printf("Average Waiting Time: %.2f\n", avg_wait);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}

