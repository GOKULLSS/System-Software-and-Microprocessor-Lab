//Gokul S     S5R2-26


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char Opcode[50],Label[50],Operand[50];
int LOCCTR,SA,Length;
FILE *f1, *f2, *f3, *f4;
int searchSymtab(char* label) 
{
    char symLabel[50];
    int symLoc;
    rewind(f2);  
    while (fscanf(f2, "%s %x", symLabel, &symLoc) != EOF) {
        if (strcmp(symLabel, label) == 0)
            return 1;  
    }
    return 0;
}

void writeSymtab(char* label, int loc) 
{
    fprintf(f2, "%s\t%x\n", label, loc);
}


int checkOptab(char* opcode) 
{
    char optabOpcode[50], optabCode[50];
    rewind(f4);  
    while (fscanf(f4, "%s %s", optabOpcode, optabCode) != EOF) {
        if (strcmp(opcode, optabOpcode) == 0)
            return 1;  
    }
    return 0; 
}

void main() 
{
    f1 = fopen("Input.txt", "r");
    f2 = fopen("Symtab.txt", "w+");  
    f3 = fopen("Intermediatefile.txt", "w");
    f4 = fopen("Optab.txt", "r");
    fscanf(f1, "%s %s %s", Label, Opcode, Operand);
    if (strcmp(Opcode, "START") == 0) {
        SA = strtol(Operand, NULL, 16); 
        LOCCTR = SA;
        fprintf(f3, "%s\t%s\t%s\n", Label, Opcode, Operand);
        fscanf(f1, "%s %s %s", Label, Opcode, Operand);  
    } else {
        LOCCTR = 0;  
    }
    
    while (strcmp(Opcode, "END") != 0) 
    {
        fprintf(f3,"%x\t",LOCCTR);
        if (Opcode[0] != ';') 
        {  
            if (strcmp(Label, "-") != 0) 
            {  
                if (searchSymtab(Label)) 
                {
                    printf("Error: Duplicate symbol %s\n", Label);
                    fclose(f1); fclose(f2); fclose(f3); fclose(f4);
                    exit(1);  
                } else {
                    writeSymtab(Label, LOCCTR);  
                }
            }
            if (!checkOptab(Opcode)) 
            {
                if (strcmp(Opcode, "WORD") != 0 && strcmp(Opcode, "RESW") != 0 &&
                    strcmp(Opcode, "RESB") != 0 && strcmp(Opcode, "BYTE") != 0) 
                {
                    printf("Error: Invalid opcode '%s'\n", Opcode);
                    fclose(f1); fclose(f2); fclose(f3); fclose(f4);
                    exit(1); 
                }
            }
            if (strcmp(Opcode, "WORD") == 0) 
            {
                LOCCTR += 3;
            } 
            else if (strcmp(Opcode, "RESW") == 0) 
            {
                LOCCTR += 3 * atoi(Operand);  
            } 
            else if (strcmp(Opcode, "RESB") == 0) 
            {
                LOCCTR += atoi(Operand);  
            } 
            else if (strcmp(Opcode, "BYTE") == 0) 
            {
                if (Operand[0] == 'C') 
                {
                    Length = strlen(Operand) - 3;  
                    LOCCTR += Length;
                } 
                else if (Operand[0] == 'X') 
                {
                    Length = (strlen(Operand) - 3) / 2;  
                    LOCCTR += Length;
                }
            } 
            else 
            {
                LOCCTR += 3;  
            }
        }
        fprintf(f3, "%s\t%s\t%s\n",Label, Opcode, Operand);
        fscanf(f1, "%s %s %s", Label, Opcode, Operand);
    }
    fprintf(f3, "%x\t%s\t%s\t%s\n", LOCCTR, Label, Opcode, Operand);
    Length = LOCCTR - SA;
    fprintf(f3, "%d", Length);
    printf("\nThe length of the program is %d\n", Length);
    fclose(f1);
    fclose(f2);
    fclose(f3);
    fclose(f4);
}

