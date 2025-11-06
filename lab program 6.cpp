#include <stdio.h>

struct Process {
    int pid;        
    int bt;         
    int pr;        
    int rt;         
    int wt;         
    int tat;       
    int completed;  
};

int main() {
    int n, time = 0, completed = 0, i, highest;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nEnter Burst Time for Process %d: ", p[i].pid);
        scanf("%d", &p[i].bt);
        printf("Enter Priority for Process %d (Higher number = Higher priority): ", p[i].pid);
        scanf("%d", &p[i].pr);

        p[i].rt = p[i].bt;  
        p[i].completed = 0;
    }

    printf("\n--- Preemptive Priority Scheduling ---\n");

    while (completed != n) {
        highest = -1;
        int max_pr = -1;

       
        for (i = 0; i < n; i++) {
            if (p[i].rt > 0 && p[i].pr > max_pr) {
                max_pr = p[i].pr;
                highest = i;
            }
        }

       \
        if (highest != -1) {
            p[highest].rt--;
            time++;

            if (p[highest].rt == 0) {
                p[highest].completed = 1;
                completed++;

                p[highest].tat = time;                 
                p[highest].wt = p[highest].tat - p[highest].bt;  

                avg_wt += p[highest].wt;
                avg_tat += p[highest].tat;
            }
        } else {
            time++; 
        }
    }

    avg_wt /= n;
    avg_tat /= n;

    printf("\n-------------------------------------------------------------\n");
    printf("Process\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    printf("-------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].pr, p[i].bt, p[i].wt, p[i].tat);
    }

    printf("-------------------------------------------------------------\n");
    printf("Average Waiting Time: %.2f\n", avg_wt);
    printf("Average Turnaround Time: %.2f\n", avg_tat);

    return 0;
}

