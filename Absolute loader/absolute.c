//Gokul S S5R23-26
//run in command prompt

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

FILE *iptr, *outptr;
char record[100];
char starting_address[100];
char program_name[100];
char end_address[100];
char name[100];
int recordpointer;
int size = 0;
int flag;

void writeoutputfile();
void err();

int main() {
    iptr = fopen("absinput.txt", "r");
    outptr = fopen("outputfile.txt", "w");

    if (iptr == NULL) {
        printf("File not open\n");
        return 1; 
    }

    printf("Enter the program name: ");
    scanf("%s", name);
    fgets(record, sizeof(record) / sizeof(char), iptr);
    if (record[0] == 'H') {  
            int i = 2;
            size = 0;
            while (record[i] != '^' && record[i] != '\0') {  
                size++;
                i++;
            }
            strncpy(program_name, record + 2, size);
            program_name[size] = '\0';

            if (strcmp(program_name, name) != 0) {  
            		flag=1;
                err();
            }
        }
    while (record[0] != 'E') {  
        
        if(flag!=1)
        {
        if (record[0] == 'T') {  
            strncpy(starting_address, record + 2, 6);
            recordpointer = 12;
            writeoutputfile();
        }
        
        }

        fgets(record, sizeof(record) / sizeof(char), iptr);  
    }
    if (record[0] == 'E')
    {
    	 
    	 strncpy(end_address, record + 2, 6);
    	 printf("\n Jump to the address %s \n",end_address);
    	 
    }

    fclose(iptr);
    fclose(outptr);

    return 0;
}

void err() {
    printf("Invalid Program name\n");
}

void writeoutputfile() {
    char objectcode[20];
    int address = strtol(starting_address, NULL, 16);  

    while (record[recordpointer] != '\0') {
       
        fprintf(outptr, "%X\t", address);  
        strncpy(objectcode, record + recordpointer, 6);
        objectcode[6] = '\0'; 
        fprintf(outptr, "%s\n", objectcode);
        
        recordpointer += 7;  
        address += 3;  

        if (record[recordpointer] == '^') {
            recordpointer++; 
        }
    }
    
}/*
   command prompt

>gcc absolute.c -o absolute.exe
>absolute

Enter the program name: COPY
Jump to the address 001000


    absinput.txt

H^COPY^001000^001077
T^001000^10^172020^692020^4B1036^032026^290000^332000^401050^3F2FEC^032010
E^001000

    outputfile.txt

1000	172020
1003	692020
1006	4B1036
1009	032026
100C	290000
100F	332000
1012	401050
1015	3F2FEC
1018	032010

*/