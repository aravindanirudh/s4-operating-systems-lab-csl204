#include<stdio.h>
void main(){
    int n,at[10],bt[10],wt[10],tat[10],tottat=0,totwt=0,
    i,j,p[10],priority[10],temp;
    printf("Enter the number of processes:");
    scanf("%d",&n);
    printf("Enter the burst time and priority of each process:\n");
    for(i=0;i<n;i++){
        printf("P%d:",i+1);
        scanf("%d %d",&bt[i], &priority[i]);
        p[i]=i+1;
        at[i]=0;
    }

    for(i=0;i<n-1;i++){
        for(j=0;j<n-1-i;j++){
            if(priority[j]>priority[j+1]){
            
                temp=priority[j];
                priority[j]=priority[j+1];
                priority[j+1]=temp;
                
                temp=bt[j];
                bt[j]=bt[j+1];
                bt[j+1]=temp;
                
                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }

    wt[0]=0;
    for(i=1;i<n;i++){
        wt[i]=0;
        for(j=0;j<i;j++){
            wt[i]=wt[i]+bt[j];
        }
        totwt=totwt+wt[i];
    }

    tat[0]=bt[0];
    tottat=bt[0];
    for(i=1;i<n;i++){
        tat[i]=wt[i]+bt[i];
        tottat=tottat+tat[i];
    }

    printf("Process\tPriority\tBurstTime\tWaitingTime\tTurnaroundTime\n");
    for(i=0;i<n;i++)
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\n",p[i],priority[i],
        bt[i],wt[i],tat[i]);

    float avgwt=(float)totwt/n;
    float avgtat=(float)tottat/n;
    printf("Average waiting time:%f\nAverage Turnaround time:%f\n",avgwt,avgtat);
}