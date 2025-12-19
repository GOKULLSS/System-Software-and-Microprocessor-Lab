
//S5R2-26
//Gokul.S
//disk_scheduling.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CYLINDER 199  // You can adjust this if needed

void fcfs(int RQ[], int n, int initial) {
    int head = 0;
    int i;

    printf("\n---- FCFS Disk Scheduling ----\n");

    for (i = 0; i < n; i++) {
        head += abs(RQ[i] - initial);
        initial = RQ[i];
    }

    printf("Total head movement is: %d\n", head);
}

void scan(int RQ[], int n, int initial) {
    int ioq[102];
    int i, j, temp, scan_pos;
    float seek = 0;

    printf("\n---- SCAN Disk Scheduling ----\n");

    // Include head and 0 in the queue
    ioq[0] = initial;
    ioq[1] = 0;
    for (i = 0; i < n; i++) {
        ioq[i + 2] = RQ[i];
    }

    n += 2;

    // Sort
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ioq[j] > ioq[j + 1]) {
                temp = ioq[j];
                ioq[j] = ioq[j + 1];
                ioq[j + 1] = temp;
            }
        }
    }

    // Find head position
    for (i = 0; i < n; i++) {
        if (ioq[i] == initial) {
            scan_pos = i;
            break;
        }
    }

    printf("\nOrder of requests serviced:\n");

    // Move towards 0
    for (i = scan_pos; i >= 0; i--) {
        printf("%d ", ioq[i]);
        if (i > 0)
            seek += abs(ioq[i] - ioq[i - 1]);
    }

    // From 0 to highest
    for (i = scan_pos + 1; i < n; i++) {
        printf("%d ", ioq[i]);
        if (i > scan_pos + 1)
            seek += abs(ioq[i] - ioq[i - 1]);
        else
            seek += abs(ioq[i] - ioq[0]);
    }

    printf("\nTotal seek distance: %.2f\n", seek);
}

void cscan(int RQ[], int n, int initial) {
    int ioq[104];
    int i, j, temp, pos;
    float seek = 0;

    printf("\n---- CSCAN Disk Scheduling ----\n");

    // Include head, 0, and MAX_CYLINDER
    ioq[0] = initial;
    ioq[1] = 0;
    ioq[2] = MAX_CYLINDER;
    for (i = 0; i < n; i++) {
        ioq[i + 3] = RQ[i];
    }

    n += 3;

    // Sort
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ioq[j] > ioq[j + 1]) {
                temp = ioq[j];
                ioq[j] = ioq[j + 1];
                ioq[j + 1] = temp;
            }
        }
    }

    // Locate head
    for (i = 0; i < n; i++) {
        if (ioq[i] == initial) {
            pos = i;
            break;
        }
    }

    printf("\nOrder of requests serviced:\n");

    // Move towards MAX_CYLINDER
    for (i = pos; i < n; i++) {
        printf("%d ", ioq[i]);
        if (i != pos)
            seek += abs(ioq[i] - ioq[i - 1]);
    }

    // Jump to 0
    if (pos != 0) {
        seek += abs(MAX_CYLINDER - 0);
    }

    // From 0 up to before head
    for (i = 0; i < pos; i++) {
        printf("%d ", ioq[i]);
        if (i == 0)
            seek += abs(ioq[i] - 0);
        else
            seek += abs(ioq[i] - ioq[i - 1]);
    }

    printf("\nTotal seek distance: %.2f\n", seek);
}

int main() {
    int choice;
    int n, i;
    int RQ[100];
    int initial;

    printf("Enter the number of requests: ");
    scanf("%d", &n);

    printf("Enter the request sequence: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &RQ[i]);
    }

    printf("Enter the initial head position: ");
    scanf("%d", &initial);

    while (1) {
        printf("\n------ Disk Scheduling Algorithms ------\n");
        printf("1. FCFS\n");
        printf("2. SCAN\n");
        printf("3. CSCAN\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fcfs(RQ, n, initial);
                break;
            case 2:
                scan(RQ, n, initial);
                break;
            case 3:
                cscan(RQ, n, initial);
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
/*           OUTPUT

Enter the number of requests: 7
Enter the request sequence: 82
170
43
140
24
16
190 
Enter the initial head position: 50

------ Disk Scheduling Algorithms ------
1. FCFS
2. SCAN
3. CSCAN
4. Exit
Enter your choice: 1

---- FCFS Disk Scheduling ----
Total head movement is: 642

------ Disk Scheduling Algorithms ------
1. FCFS
2. SCAN
3. CSCAN
4. Exit
Enter your choice: 2

---- SCAN Disk Scheduling ----

Order of requests serviced:
50 43 24 16 0 82 140 170 190 
Total seek distance: 240.00

------ Disk Scheduling Algorithms ------
1. FCFS
2. SCAN
3. CSCAN
4. Exit
Enter your choice: 3

---- CSCAN Disk Scheduling ----

Order of requests serviced:
50 82 140 170 190 199 0 16 24 43 
Total seek distance: 391.00

------ Disk Scheduling Algorithms ------
1. FCFS
2. SCAN
3. CSCAN
4. Exit
Enter your choice: 4
Exiting program.


*/
