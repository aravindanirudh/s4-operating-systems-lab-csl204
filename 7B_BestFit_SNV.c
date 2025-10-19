#include <stdio.h>
struct process
{
    int id, size, bno, alloc;
} p[10];
struct block
{
    int id, size, frag;
} b[10];
void main()
{
    int n, m, i, j, s, temp;
    printf("Enter the no. of blocks: ");
    scanf("%d", &m);
    printf("Enter the no. of processes: ");
    scanf("%d", &n);
    for (i = 0; i < m; i++)
    {
        b[i].id = i + 1;
        printf("Enter the block size of block %d: ", i + 1);
        scanf("%d", &b[i].size);
        b[i].frag = b[i].size;
    }
    for (i = 0; i < n; i++)
    {
        p[i].id = i + 1;
        p[i].alloc = -1;
        printf("Enter the size of process %d: ", i + 1);
        scanf("%d", &p[i].size);
    }
    // Sorting blocks in ascending order (Best Fit Strategy)
    for (i = 0; i < m - 1; i++)
    {
        for (j = 0; j < m - i - 1; j++)
        {
            if (b[j].size > b[j + 1].size)
            {
                temp = b[j].id;
                b[j].id = b[j + 1].id;
                b[j + 1].id = temp;
                temp = b[j].size;
                b[j].size = b[j + 1].size;
                b[j + 1].size = temp;
                temp = b[j].frag;
                b[j].frag = b[j + 1].frag;
                b[j + 1].frag = temp;
            }
        }
    }
    // Allocating processes to the best fit block
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (p[i].size <= b[j].frag)
            {
                b[j].frag = b[j].frag - p[i].size;
                p[i].bno = b[j].id;
                p[i].alloc = 1;
                if (j != 0)
                {
                    s = j;
                    while (b[s].frag <= b[s - 1].frag && s > 0)
                    {
                        temp = b[s].id;
                        b[s].id = b[s - 1].id;
                        b[s - 1].id = temp;
                        temp = b[s].size;
                        b[s].size = b[s - 1].size;
                        b[s - 1].size = temp;
                        temp = b[s].frag;
                        b[s].frag = b[s - 1].frag;
                        b[s - 1].frag = temp;
                        s--;
                    }
                }
                break;
            }
        }
    }
    // Printing process allocation
    printf("Process ID Allocated Block\n");
    for (i = 0; i < n; i++)
    {
        printf("%d %d\n", p[i].id, p[i].bno);
    }
    // Printing block details
    printf("Block ID Block Size Fragment Size\n");
    for (i = 0; i < m; i++)
    {
        printf("%d %d %d\n", b[i].id, b[i].size, b[i].frag);
    }
    // Printing unallocated processes
    for (i = 0; i < n; i++)
    {
        if (p[i].alloc == -1)
        {
            printf("Process %d not allocated\n", p[i].id);
        }
    }
}