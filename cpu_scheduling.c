// S5R2-26  Gokul
#include <stdio.h>
#include <stdlib.h>
struct process
{
    int ID;
    int AT;
    int BT;
    int PT;
    int CT;
    int WT;
    int TAT;
};
void main()
{
    int num, choice;
    double AWT = 0, ATAT = 0;

    printf("Enter number of processes: ");
    scanf("%d", &num);

    struct process pl[num];

    // Input process data
    for (int i = 0; i < num; i++)
    {
        printf("Enter ID, AT, BT for process: ");
        scanf("%d %d %d", &pl[i].ID, &pl[i].AT, &pl[i].BT);
    }

    // Sort by Arrival Time, then by ID
    for (int i = 0; i < num - 1; i++)
    {
        for (int j = 0; j < num - i - 1; j++)
        {
            if (pl[j].AT > pl[j + 1].AT || (pl[j].AT == pl[j + 1].AT && pl[j].ID > pl[j + 1].ID))
            {
                struct process temp = pl[j];
                pl[j] = pl[j + 1];
                pl[j + 1] = temp;
            }
        }
    }
    do
    {
        printf("\n1.FCFS\n2.SJF\n3.Priority\n4.Round Robin\n5.Exit\n");
        printf("Enter your choice:");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
        {
            double AWT = 0, ATAT = 0;
            // FCFS Scheduling Calculations
            pl[0].CT = pl[0].AT + pl[0].BT;
            pl[0].TAT = pl[0].CT - pl[0].AT;
            pl[0].WT = pl[0].TAT - pl[0].BT;

            for (int i = 1; i < num; i++)
            {
                if (pl[i].AT > pl[i - 1].CT)
                    pl[i].CT = pl[i].AT + pl[i].BT; // CPU idle
                else
                    pl[i].CT = pl[i - 1].CT + pl[i].BT;

                pl[i].TAT = pl[i].CT - pl[i].AT;
                pl[i].WT = pl[i].TAT - pl[i].BT;
            }

            // Calculate total WT and TAT
            for (int i = 0; i < num; i++)
            {
                AWT += pl[i].WT;
                ATAT += pl[i].TAT;
            }

            AWT /= num;
            ATAT /= num;

            // Sort back by ID for output
            for (int i = 0; i < num - 1; i++)
            {
                for (int j = 0; j < num - i - 1; j++)
                {
                    if (pl[j].ID > pl[j + 1].ID)
                    {
                        struct process temp = pl[j];
                        pl[j] = pl[j + 1];
                        pl[j + 1] = temp;
                    }
                }
            }

            // Display the results
            printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
            for (int i = 0; i < num; i++)
            {
                printf("%d\t%d\t%d\t%d\t%d\t%d\n", pl[i].ID, pl[i].AT, pl[i].BT, pl[i].CT, pl[i].TAT, pl[i].WT);
            }

            printf("Average Waiting Time: %.2f\n", AWT);
            printf("Average Turnaround Time: %.2f\n", ATAT);
            break;
        }
        case 2:
        {
            double AWT = 0, ATAT = 0;
            int time = 0, count = 0, over = 0;
            while (over < num)
            {
                count = 0;
                for (int i = over; i < num; i++)
                {
                    if (pl[i].AT <= time)
                        count++;
                }
                if (count > 1)
                {
                    for (int i = over; i < over + count; i++)
                    {
                        for (int j = over; j < over + count - 1; j++)
                        {
                            if (pl[j].BT > pl[j + 1].BT)
                            {
                                struct process temp = pl[j];
                                pl[j] = pl[j + 1];
                                pl[j + 1] = temp;
                            }
                        }
                    }
                }
                time = time + pl[over].BT;
                pl[over].CT = time;
                pl[over].TAT = pl[over].CT - pl[over].AT;
                pl[over].WT = pl[over].TAT - pl[over].BT;
                over++;
            }

            for (int i = 0; i < num; i++)
            {
                AWT = AWT + pl[i].WT;
                ATAT = ATAT + pl[i].TAT;
            }
            AWT = AWT / num;
            ATAT = ATAT / num;
            for (int i = 0; i < num - 1; i++)
            {
                for (int j = 0; j < num - i - 1; j++)
                {
                    if (pl[j].ID > pl[j + 1].ID)
                    {
                        struct process temp = pl[j];
                        pl[j] = pl[j + 1];
                        pl[j + 1] = temp;
                    }
                }
            }
            printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
            for (int i = 0; i < num; i++)
                printf("%d\t%d\t%d\t%d\t%d\t%d\n", pl[i].ID, pl[i].AT, pl[i].BT,pl[i].CT, pl[i].TAT, pl[i].WT);
            printf("AWT : %f\n", AWT);
            printf("ATAT : %f\n", ATAT);
            break;
        }
        case 3:
        {
            double AWT = 0, ATAT = 0;
            for (int i = 0; i < num; i++)
            {
                printf("Enter Priority for process %d: ", i + 1);
                scanf("%d", &pl[i].PT);
            }

            int time = 0, count = 0, over = 0;
            while (over < num)
            {
                count = 0;
                for (int i = over; i < num; i++)
                {
                    if (pl[i].AT <= time)
                        count++;
                }
                if (count > 1)
                {
                    for (int i = over; i < over + count; i++)
                    {
                        for (int j = over; j < over + count - 1; j++)
                        {
                            if (pl[j].PT > pl[j + 1].PT)
                            {
                                struct process temp = pl[j];
                                pl[j] = pl[j + 1];
                                pl[j + 1] = temp;
                            }
                        }
                    }
                }
                time = time + pl[over].BT;
                pl[over].CT = time;
                pl[over].TAT = pl[over].CT - pl[over].AT;
                pl[over].WT = pl[over].TAT - pl[over].BT;
                over++;
            }

            for (int i = 0; i < num; i++)
            {
                AWT = AWT + pl[i].WT;
                ATAT = ATAT + pl[i].TAT;
            }
            AWT = AWT / num;
            ATAT = ATAT / num;
            for (int i = 0; i < num - 1; i++)
            {
                for (int j = 0; j < num - i - 1; j++)
                {
                    if (pl[j].ID > pl[j + 1].ID)
                    {
                        struct process temp = pl[j];
                        pl[j] = pl[j + 1];
                        pl[j + 1] = temp;
                    }
                }
            }
            printf("\nID\tAT\tBT\tPT\tCT\tTAT\tWT\n");
            for (int i = 0; i < num; i++)
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", pl[i].ID, pl[i].AT, pl[i].BT, pl[i].PT, pl[i].CT, pl[i].TAT, pl[i].WT);
            printf("AWT : %f\n", AWT);
            printf("ATAT : %f\n", ATAT);
            break;
        }
        case 4:
        {
            int tq;
            printf("Enter Time Quantum: ");
            scanf("%d", &tq);

            int remainingBT[num];
            int completed = 0;
            int time = 0;
            int flag = 0;
            double AWT = 0, ATAT = 0;

            for (int i = 0; i < num; i++)
            {
                remainingBT[i] = pl[i].BT;
                pl[i].CT = 0;
            }

            int done;
            do
            {
                done = 1;
                for (int i = 0; i < num; i++)
                {
                    if (remainingBT[i] > 0 && pl[i].AT <= time)
                    {
                        done = 0;
                        if (remainingBT[i] > tq)
                        {
                            time += tq;
                            remainingBT[i] -= tq;
                        }
                        else
                        {
                            time += remainingBT[i];
                            pl[i].CT = time;
                            pl[i].TAT = pl[i].CT - pl[i].AT;
                            pl[i].WT = pl[i].TAT - pl[i].BT;
                            remainingBT[i] = 0;
                            completed++;
                        }
                    }
                    else if (remainingBT[i] > 0 && pl[i].AT > time)
                    {
                        // If no ready process, jump time to next arrival
                        flag = 0;
                        for (int j = 0; j < num; j++)
                        {
                            if (remainingBT[j] > 0 && pl[j].AT > time)
                            {
                                if (!flag || pl[j].AT < flag)
                                {
                                    flag = pl[j].AT;
                                }
                            }
                        }
                        if (flag)
                            time = flag;
                    }
                }
            } while (!done);

            // Calculate average
            for (int i = 0; i < num; i++)
            {
                AWT += pl[i].WT;
                ATAT += pl[i].TAT;
            }
            AWT /= num;
            ATAT /= num;

            // Sort by ID for output
            for (int i = 0; i < num - 1; i++)
            {
                for (int j = 0; j < num - i - 1; j++)
                {
                    if (pl[j].ID > pl[j + 1].ID)
                    {
                        struct process temp = pl[j];
                        pl[j] = pl[j + 1];
                        pl[j + 1] = temp;
                    }
                }
            }

            printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
            for (int i = 0; i < num; i++)
            {
                printf("%d\t%d\t%d\t%d\t%d\t%d\n", pl[i].ID, pl[i].AT, pl[i].BT, pl[i].CT, pl[i].TAT, pl[i].WT);
            }

            printf("Average Waiting Time: %.2f\n", AWT);
            printf("Average Turnaround Time: %.2f\n", ATAT);
            break;
        }

        case 5:
        {
            break;
        }
        }
    } while (choice <= 4);
}

/*    OUTPUT

Enter number of processes: 4
Enter ID, AT, BT for process: 0
0
5
Enter ID, AT, BT for process: 1
1
3
Enter ID, AT, BT for process: 2 
2
8
Enter ID, AT, BT for process: 3
3
6

1.FCFS
2.SJF
3.Priority
4.Round Robin
5.Exit
Enter your choice:1

ID	AT	BT	CT	TAT	WT
0	0	5	5	5	0
1	1	3	8	7	4
2	2	8	16	14	6
3	3	6	22	19	13
Average Waiting Time: 5.75
Average Turnaround Time: 11.25

1.FCFS
2.SJF
3.Priority
4.Round Robin
5.Exit
Enter your choice:2

ID	AT	BT	CT	TAT	WT
0	0	5	5	5	0
1	1	3	8	7	4
2	2	8	22	20	12
3	3	6	14	11	5
AWT : 5.250000
ATAT : 10.750000

1.FCFS
2.SJF
3.Priority
4.Round Robin
5.Exit
Enter your choice:3
Enter Priority for process 1: 1
Enter Priority for process 2: 2
Enter Priority for process 3: 1
Enter Priority for process 4: 3

ID	AT	BT	PT	CT	TAT	WT
0	0	5	1	5	5	0
1	1	3	2	16	15	12
2	2	8	1	13	11	3
3	3	6	3	22	19	13
AWT : 7.000000
ATAT : 12.500000

1.FCFS
2.SJF
3.Priority
4.Round Robin
5.Exit
Enter your choice:4
Enter Time Quantum: 3

ID	AT	BT	CT	TAT	WT
0	0	5	14	14	9
1	1	3	6	5	2
2	2	8	22	20	12
3	3	6	20	17	11
Average Waiting Time: 8.50
Average Turnaround Time: 14.00

1.FCFS
2.SJF
3.Priority
4.Round Robin
5.Exit
Enter your choice:5

*/
