
//S5R2-26
//Gokul.S
//FIFO_pagereplacement.c

#include<stdio.h>
void main()
{ 
 int ref[25], fr[5],n,i,k,f, fi=0, faults=0,miss,hit=0;
 float hit_ratio,miss_ratio;
 printf("Enter the length of reference string:\n");
 scanf("%d",&n);
 printf("Enter the reference string:\n");
 for(i=0;i<n;i++)
   scanf("%d",&ref[i]);
 printf("Enter the number of page frames:\n");
 scanf("%d",&f);
 for(i=0;i<f;i++)
   fr[i]= -1;
 for(i=0;i<n;i++)
 {
   miss=1; // page not found
   for(k=0;k<f;k++)
   { 
      if(ref[i]==fr[k])
      {
        miss=0;
        hit++;
        break;
      }
   } 
   if(miss)
   { 
     fr[fi]= ref[i];
     faults++;
     fi = (fi+1) % f;
   }
   printf("\nFrame state after page %d: ", ref[i]);
    for(k = 0; k < f; ++k) 
    {
        if(fr[k] != -1)
            printf("%d ", fr[k]);
        else
            printf("- ");
     }   
 }
 hit_ratio=(float)hit/n;
 miss_ratio=(float)faults/n;
 printf("\n Number of page faults is %d\n",faults);
 printf("\n Number of hits is %d\n",hit);
 printf("\n Hit ratio is %.2f\n",hit_ratio);
 printf("\n MISS ratio is %.2f\n",miss_ratio);
 
}

/*       OUTPUT
Enter the length of reference string:
10
Enter the reference string:
4
7
6
1
7
6
1
2
7
2
Enter the number of page frames:
3

Frame state after page 4: 4 - - 
Frame state after page 7: 4 7 - 
Frame state after page 6: 4 7 6 
Frame state after page 1: 1 7 6 
Frame state after page 7: 1 7 6 
Frame state after page 6: 1 7 6 
Frame state after page 1: 1 7 6 
Frame state after page 2: 1 2 6 
Frame state after page 7: 1 2 7 
Frame state after page 2: 1 2 7 
 Number of page faults is 6

 Number of hits is 4

 Hit ratio is 0.40

 MISS ratio is 0.60

*/
