
//Macro

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

char *my_itoa(int num,char *str)
{
	if(str==NULL)
 	{
 		return NULL;
 	}
 sprintf(str,"%d",num);
 return str;
}
int main()
{
	FILE *f1,*f2,*f3,*f4;
	int len,i,pos=1;
	char arg[20],opcode[20],operand[20],la[20],name[20],opcode1[20],operand1[20],pos1[10],pos2[10];
	f1=fopen("inputmacro.txt","r");
	f2=fopen("namtab.txt","w+");
	f3=fopen("deftab.txt","w+");
	f4=fopen("argtab.txt","w+");
	fscanf(f1,"%s%s%s",la,opcode,operand);
	while (strcmp(opcode,"END")!=0)
	{
		if(strcmp(opcode,"MACRO")==0)
 		{
 			fprintf(f2,"%s\n",la);
 			printf("%s",la);
 			fseek(f2,SEEK_SET,0);
			fprintf(f3,"%s\t%s\n",la,operand);
			fscanf(f1,"%s%s%s",la,opcode,operand);
			while (strcmp(opcode,"MEND")!=0)
			{
				if(operand[0] == '&')
				{
					my_itoa(pos,pos1);
					strcpy(pos2,"?");
					strcpy(operand,strcat(pos2,pos1));
					pos=pos+1;
				}
			fprintf(f3,"%s\t%s\n",opcode,operand);
			fscanf(f1,"%s%s%s",la,opcode,operand);
			}
			fprintf(f3,"%s",opcode);
		}
		else
		{
			fscanf(f2,"%s",name);
			if(strcmp(opcode,name)==0)
			{
				len=strlen(operand);
				for(i=0;i<len;i++)
				{
					if (operand[i]!=',')
					{	
						fprintf(f4,"%c",operand[i]);
					}
					else
					{
						fprintf(f4,"\n");
					}
				}
				fseek(f3,SEEK_SET,0);
				fseek(f4,SEEK_SET,0);
				fscanf (f3,"%s%s",opcode1,operand1);
				fscanf (f3,"%s%s",opcode1,operand1);
				while (strcmp(opcode1,"MEND")!=0)
				{
					if ((operand[0]=='?'))
					{
						fscanf(f4,"%s",arg);
					}
					else
					{
						fscanf(f3,"%s%s",opcode1,operand1);
					}
				}
			}
		}	
		fscanf(f1,"%s%s%s",la,opcode,operand);
	}
	close(f1);
	fclose(f2);
	fclose(f3);
	close(f4);
	printf("\nmacro deftab has been created");
	return 0;
}


/*


//input



EX1		MACRO		&A,&B
-		LDA		&A
-		STA		&B
-		MEND		-
SAMPLE		START		1000
-		EX1		N1,N2
N1		RESW		1
N2		RESW		1
-		END		-


//OUTPUT



NAMETAB.TXT

EX1


ARGTAB.TXT

N1
N2


DEFTAB.TXT

EX1	&A,&B
LDA	?1
STA	?2
MEND


*/