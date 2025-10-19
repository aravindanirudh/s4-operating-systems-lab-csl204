#include <stdio.h>
void main() {
    int n, at[30], bt[20], ct[30], tat[25], wt[20], i, j;
    float awgwt = 0, avgtat = 0;

    printf("Enter the total number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        at[i] = 0;
    }

    printf("Enter the burst time: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &bt[i]);
    }

    wt[0] = 0;
    for (i = 1; i < n; i++) {
        wt[i] = 0;
        for (j = 0; j < i; j++) {
            wt[i] += bt[j];
        }
    }

    printf("Process   Burst Time   Waiting Time   Turnaround Time\n");

    for (i = 0; i < n; i++) {
        ct[i] = bt[i] + wt[i];
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        printf("\n P[%d]:\t%d\t\t%d\t\t%d\n", i+1, bt[i], wt[i], tat[i]);
    }

    for (i = 0; i < n; i++) {
        awgwt += wt[i];
        avgtat += tat[i];
    }

    awgwt /= n;
    avgtat /= n;

    printf("\nAverage waiting time: %f\n", awgwt);
    printf("Average turnaround time: %f\n", avgtat);
}

