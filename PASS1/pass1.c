//Gokul S     S5R2-26
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int main()
{
 FILE *fin,*fsym,*flen,*finter;
 char label[20],opcode[20],operand[20],line[100];
 int addr=0,startaddr=0,length=0;
 fin=fopen("input.txt","r");
 if(fin==NULL)
 {
  printf("Error:Cannot, open file\n");
  return 1;
 }
 fsym=fopen("systab.txt","w");
 flen=fopen("length.txt","w");
 finter=fopen("intermediate.txt","w");
 fgets(line,sizeof(line),fin);
 sscanf(line,"%s%s%s",label,opcode,operand);
 if(strcmp(opcode,"START")==0)
 {
  sscanf(operand,"%X",&startaddr);
  addr=startaddr;
  printf("START at address %04X\n",addr);
  fprintf(finter,"%04X\t%s\t%s\t%s\n",addr,label,opcode,operand);
 }
 else
 {
  printf("Warning:START directive missing.Assuming address 0000\n");
  addr=0;
 }
 while(fgets(line,sizeof(line),fin))
 {
  strcpy(label,"-");
  strcpy(opcode,"-");
  strcpy(operand,"-");
  int count=sscanf(line,"%s%s%s",label,opcode,operand);
  if(count==2)
  {
   strcpy(operand,opcode);
   strcpy(opcode,label);
   strcpy(label,"-");
  }
  if(strcmp(opcode,"END")==0)
  {
   fprintf(finter,"%04X\t%s\t%s\t%s\n",addr,label,opcode,operand);
   break;
  }
  fprintf(finter,"%04X\t%s\t%s\t%s\n",addr,label,opcode,operand);
  if(strcmp(label,"-")!=0){
   fprintf(fsym,"%s\t%04X\n",label,addr);
  }
  if(strcmp(opcode,"WORD")==0)
  {
   addr+=3;
  }else if(strcmp(opcode,"RESW")==0)
  {
   addr += 3*atoi(operand);
  }else if(strcmp(opcode,"RESB")==0){
   addr += atoi(operand);
  }else if(strcmp(opcode,"BYTE")==0){
   if(operand[0]=='X')
   {
    addr+=(strlen(operand)-3)/2;
   }else if(operand[0]=='C'){
    addr+=(strlen(operand)-3);
   }
  }else{
   addr+=3;
  }
 }
 length=addr-startaddr;
 printf("Program length = %d(decimal)/%04X(hex)\n",length,length);
 fprintf(flen,"%d",length);
 fclose(fin);
 fclose(fsym);
 fclose(flen);
 fclose(finter);
 printf("Pass 1 Performed Successfully\n");
 return 0;
}
/* 
   input.txt

COPY	START	1000
-	    LDA	    ALPHA
-	    ADD	    ONE
-	    SUB	    TWO
-	    STA	    BETA
ALPHA	BYTE	C'MECCSE'
ONE	    RESB	2
TWO	    WORD	5
BETA	RESW	1
-	    END	    -

   systab.txt

ALPHA	100C
ONE	1012
TWO	1014
BETA	1017

     intermediate.txt

1000	COPY	START	1000
1000	-	LDA	ALPHA
1003	-	ADD	ONE
1006	-	SUB	TWO
1009	-	STA	BETA
100C	ALPHA	BYTE	C'MECCSE'
1012	ONE	RESB	2
1014	TWO	WORD	5
1017	BETA	RESW	1
101A	-	END	-

       length.txt

26


*/