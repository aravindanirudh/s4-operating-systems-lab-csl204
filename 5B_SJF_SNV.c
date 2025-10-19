#include <stdio.h>
void main() {
    int burst_time[20], p[20], waiting_time[20], tat[20], i, j, n, total = 0, pos, temp;
    float avg_waiting_time, avg_tat;

    printf("Please enter the number of processes: ");
    scanf("%d", &n);

    printf("\nEnter burst time for each process:\n");
    for (i = 0; i < n; i++) {
        printf("P%d: ", i+1);
        scanf("%d", &burst_time[i]);
        p[i] = i + 1;
    }

    // Sorting burst time and process number using selection sort
    for (i = 0; i < n; i++) {
        pos = i;
        for (j = i + 1; j < n; j++) {
            if (burst_time[j] < burst_time[pos])
                pos = j;
        }

        temp = burst_time[i];
        burst_time[i] = burst_time[pos];
        burst_time[pos] = temp;

        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    // Calculating waiting time
    waiting_time[0] = 0;
    for (i = 1; i < n; i++) {
        waiting_time[i] = 0;
        for (j = 0; j < i; j++) {
            waiting_time[i] += burst_time[j];
        }
        total += waiting_time[i];
    }

    avg_waiting_time = (float)total / n;
    total = 0;

    // Calculating turnaround time
    for (i = 0; i < n; i++) {
        tat[i] = burst_time[i] + waiting_time[i];
        total += tat[i];
    }

    avg_tat = (float)total / n;

    // Printing results
    printf("\nPROCESS\tBURST TIME\tWAITING TIME\tTURNAROUND TIME\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t\t%d\t\t%d\n", p[i], burst_time[i], waiting_time[i], tat[i]);
    }

    printf("\nAverage waiting time: %.2f\n", avg_waiting_time);
    printf("Average turnaround time: %.2f\n", avg_tat);
}

