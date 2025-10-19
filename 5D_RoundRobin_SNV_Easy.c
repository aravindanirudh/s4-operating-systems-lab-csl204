#include <stdio.h>
void main(){
    int quant,i,j,bt[20],ct=0,wt[20],tat[20],remain[20],at[20],n,complete=0;
    float totwt=0,tottat=0;
    printf("Enter the no of processses: ");
    scanf("%d",&n);
    printf("Enter the burst time and arrival time of each process: \n");
    for(i=0;i<n;i++){
        printf("P%d: ",i);
        scanf("%d %d",&bt[i],&at[i]);
        remain[i] = bt[i];
    }
    printf("Enter the time quantum: ");
    scanf("%d",&quant);
    
    printf("Process\t\tBurstTime\t\tTurnAroundTime\t\tWaitingTime\n");
    while(complete<n){
        for(i=0;i<n;i++){
            if(remain[i]>0 && at[i]<=ct){
                if( remain[i]<=quant){
                    ct += remain[i];
                    remain[i]=0;
                    tat[i] = ct - at[i];
                    wt[i] = tat[i] - bt[i];
                    complete++;
                    printf("P%d\t\t%d\t\t%d\t\t%d\n",i+1,bt[i],tat[i],wt[i]);
                    totwt += wt[i];
                    tottat += tat[i];
                }else{
                    ct += quant;
                    remain[i] -= quant;
                }
            }
        }
    }
    printf("Average Turn Around Time: %f\n", tottat/n);
    printf("Average Waiting Time: %f\n", totwt/n);
}