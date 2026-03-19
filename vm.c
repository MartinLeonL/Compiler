/*

Author(s): Martin Leon Letelier, Kahlen Hernani

To Compile:
    Scanner:
        gcc -O2 -std=c11 -o lex lex.c
    Parser/Code Generator:
        gcc -O2 -std=c11 -o parsercodegen_complete parsercodegen_complete.c
    Virtual Machine:
        gcc -O2 -std=c11 -o vm vm.c

To Execute (on Eustis):
    ./lex input.txt
    ./parsercodegen_complete
    ./vm elf.txt

where:
    input.txt is the path to the PL/0 source program

*/

#include <stdio.h>
#include <stdlib.h>

// ----- GLOBAL VARIABLE -----

int PAS[500]; // process address space

// ----- STRUCT -----

typedef struct IR{
    int OP; // operation code
    int L; // lexicographical level
    int M; // parameter
} IR;

// ----- FUNCTIONS -----

// finds base L levels down from the current activation record
int base(int BP, int L)
{
    int arb = BP; // activation record base
    while (L > 0){
        arb = PAS[arb]; // follow static link
        L--;
    }
    return arb;
}

// prints the L, M, PC, BP, SP, and the contents of the stack
void print(int L, int M, int PC, int BP, int SP, int bottomOfStack)
{
    // prints L and M
    printf("%d\t%d\t", L, M);

    // prints registers
    printf("%d\t%d\t%d\t", PC, BP, SP);

    // stores all of the AR bases
    int allBP[500];
    int c = 0;
    while (BP<bottomOfStack){
        allBP[c] = BP;
        c++;
        BP = PAS[BP];
    }

    // prints contents of the stack
    for(int i=bottomOfStack; i>=SP; i--){
        for (int k=0; k<c; k++){
            if (i==allBP[k]){
                printf("| ");
                break;
            }
        }
        printf("%d ", PAS[i]);
    }

    // new line
    printf("\n");
}

// ----- MAIN -----

int main(int argc, char* argv[])
{
    // checks if argument count is correct
    if (argc != 2){
        printf("Error... invalid file");
        return 0;
    }

    // opens input file
    FILE* input = fopen(argv[1], "r");

    // reads input file and stores instructions in the process address space
    int i = 499;
    while (fscanf(input, "%d %d %d", &PAS[i], &PAS[i-1], &PAS[i-2]) == 3){
        i -= 3;
    }

    // closes input file
    fclose(input);

    // initializes registers
    int PC = 499; // program counter
    int BP = i; // base pointer
    int SP = i+1; // stack pointer
    IR IR; // instruction register

    // prints labels and initial values
    printf("   \tL\tM\tPC\tBP\tSP\tstack\n");
    printf("Initial values: \t%d\t%d\t%d\n", PC, BP, SP);

    // Fetch-Execute Cycle
    int halt = 0;
    while(!halt){

        // Fetch
        IR.OP = PAS[PC];
        IR.L = PAS[PC-1];
        IR.M = PAS[PC-2];
        PC = PC-3;

        // Execute
        switch(IR.OP)
        {
            case 1: // LIT
                SP = SP-1;
                PAS[SP] = IR.M;
                printf("LIT\t");
                break;
            case 2: // OPR
                switch(IR.M)
                {
                    case 0: // Return from subroutine  and restore AR
                        SP = BP +1;
                        BP = PAS[SP-2];
                        PC = PAS[SP-3];
                        printf("RTN\t");
                        break;
                    case 1: // Addition
                        PAS[SP+1] = PAS[SP+1] + PAS[SP];
                        SP = SP+1;
                        printf("ADD\t");
                        break;
                    case 2: // Subtraction
                        PAS[SP+1] = PAS[SP+1] - PAS[SP];
                        SP = SP+1;
                        printf("SUB\t");
                        break;
                    case 3: // Multiplication
                        PAS[SP+1] = PAS[SP+1] * PAS[SP];
                        SP = SP+1;
                        printf("MUL\t");
                        break;
                    case 4: // Integer division
                        PAS[SP+1] = PAS[SP+1] / PAS[SP];
                        SP = SP+1;
                        printf("DIV\t");
                        break;
                    case 5: // Equality comparison
                        PAS[SP+1] = PAS[SP+1] == PAS[SP];
                        SP = SP+1;
                        printf("EQL\t");
                        break;
                    case 6: // Inequality comparison
                        PAS[SP+1] = PAS[SP+1] != PAS[SP];
                        SP = SP+1;
                        printf("NEQ\t");
                        break;
                    case 7: // Less than comparison
                        PAS[SP+1] = PAS[SP+1] < PAS[SP];
                        SP = SP+1;
                        printf("LSS\t");
                        break;
                    case 8: // Less than or equal comparison
                        PAS[SP+1] = PAS[SP+1] <= PAS[SP];
                        SP = SP+1;
                        printf("LEQ\t");
                        break;
                    case 9: // Greater than comparison
                        PAS[SP+1] = PAS[SP+1] > PAS[SP];
                        SP = SP+1;
                        printf("GTR\t");
                        break;
                    case 10: // Greater or equal comparison
                        SP = SP+1;
                        printf("GEQ\t");
                        break;
                    case 11: // Even check
                        PAS[SP] = (PAS[SP] % 2 == 0);
                        break;
                }
                break;
            case 3: // LOD
                SP = SP-1;
                PAS[SP] = PAS[base(BP, IR.L)-IR.M];
                printf("LOD\t");
                break;
            case 4: // STO
                PAS[base(BP, IR.L)-IR.M] = PAS[SP];
                SP = SP+1;
                printf("STO\t");
                break;
            case 5: // CAL
                PAS[SP-1] = base(BP, IR.L);
                PAS[SP-2] = BP;
                PAS[SP-3] = PC;
                BP = SP-1;
                PC = 499-IR.M;
                printf("CAL\t");
                break;
            case 6: // INC
                SP = SP-IR.M;
                printf("INC\t");
                break;
            case 7: // JMP
                PC = 499-IR.M;
                printf("JMP\t");
                break;
            case 8: // JPC
                if (PAS[SP] == 0)
                    PC = 499-IR.M;
                SP = SP+1;
                printf("JPC\t");
                break;
            case 9: // SYS
                switch(IR.M){
                    case 1: // Output
                        printf("Output result is: %d\n", PAS[SP]);
                        SP = SP-1;
                        break;
                    case 2: // Read an integer
                        SP = SP -1;
                        printf("Please Enter an Integer: ");
                        scanf("%d", &PAS[SP]);
                        break;
                    case 3: // Halt
                        halt = 1;
                        break;
                }
                printf("SYS\t");
                break;
        }

        // prints current state of registers and stack
        print(IR.L, IR.M, PC, BP, SP, i);
    }
}
