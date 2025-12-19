//S5R2-26
//Gokul.S
//bankers.c

#include<stdio.h>
void main()
{
int n,m,i,j,avl[30],max[30][30],d=0,alloc[30][30];
printf("\n Enter no of processes");
scanf("%d",&n);
printf("\n Enter no of resources");
scanf("%d",&m);
printf("\n Enter the allocation matrix");
for(i=0;i<n;i++)
{
    for(j=0;j<m;j++)
    {
         scanf("%d",&alloc[i][j]);
    }
}
printf("\n ENter max matrix\n");
for(i=0;i<n;i++)
{
    for(j=0;j<m;j++)
    {
         scanf("%d",&max[i][j]);
    }
}
printf("\n ENter available matrix\n");    
for(j=0;j<m;j++)
    {
         scanf("%d",&avl[j]);
    }
    
   printf("\n  the allocation matrix is \n ");
for(i=0;i<n;i++)
{
    for(j=0;j<m;j++)
    {
         printf("%d\t",alloc[i][j]);
    }
    printf("\n");
}

printf("\n max matrix is \n");
for(i=0;i<n;i++)
{
    for(j=0;j<m;j++)
    {
         printf("%d\t",max[i][j]);
    }
    printf("\n");
}


int finish[n],safeseq[n],work[n],need[n][m];
for(i=0;i<m;i++)
      work[i]=avl[i];
for(i=0;i<n;i++)
       finish[i]=0;
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
      need[i][j]=max[i][j]-alloc[i][j];
}


printf("\n Need matrix");
for(i=0;i<n;i++)
{
       printf("\n");
       for(j=0;j<m;j++)
       {
           printf("%d \t",need[i][j]);
           }
            printf("\n");
}

for(int k=0;k<n;k++)  // process count
{
     for(i=0;i<n;i++)
     {
        if(finish[i]==0)
        {
           int flag=0;
          for(j=0;j<m;j++)
          {
                if(need[i][j]>work[j])
                {
                    flag=1;
                    break;
                }
           }
        if(flag==0)
        {
          safeseq[d++]=i;
         for(int a=0;a<m;a++)
              work[a]=work[a]+alloc[i][a];
          finish[i]=1;
        }
     }
   }
}

int c=0;
for(i=0;i<n;i++)
{
     if(finish[i]==1)
     c++;
}

if(c==n)
{
        printf("\n Safe sequence\t");

        for(i=0;i<n;i++)
           printf("P%d\t",safeseq[i]);
        printf("\n");
}
else
{
      printf("Not safe");
}
}

/*    OUTPUt

 Enter no of processes5

 Enter no of resources3

 Enter the allocation matrix0
1
0
2
0
0
3
0
2
2
1
1
0
0
2

 ENter max matrix
7
5
3
3
2
2
9
0
2
4
2
2
5
3
3

 ENter available matrix
3
3
2

  the allocation matrix is 
 0	1	0	
2	0	0	
3	0	2	
2	1	1	
0	0	2	

 max matrix is 
7	5	3	
3	2	2	
9	0	2	
4	2	2	
5	3	3	

 Need matrix
7 	4 	3 	

1 	2 	2 	

6 	0 	0 	

2 	1 	1 	

5 	3 	1 	

 Safe sequence	P1	P3	P4	P0	P2	


*/
