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
#include <string.h>

#define MAX_SYMBOL_TABLE_SIZE 500

// ----- ENUMERATION -----

typedef enum {
    skipsym = 1 , // Skip / ignore token
    identsym , // Identifier
    numbersym , // Number
    plussym , // +
    minussym , // -
    multsym , // *
    slashsym , // /
    eqsym , // =
    neqsym , // <>
    lessym , // <
    leqsym , // <=
    gtrsym , // >
    geqsym , // >=
    lparentsym , // (
    rparentsym , // )
    commasym , // ,
    semicolonsym , // ;
    periodsym , // .
    becomessym , // :=
    beginsym , // begin
    endsym , // end
    ifsym , // if
    fisym , // fi
    thensym , // then
    whilesym , // while
    dosym , // do
    callsym , // call
    constsym , // const
    varsym , // var
    procsym , // procedure
    writesym , // write
    readsym , // read
    elsesym , // else
    evensym // even
} TokenType;

// ----- STRUCTURE -----

typedef struct {
    int kind; // const = 1, var = 2, proc = 3
    char name[12]; // name up to 11 chars
    int val; // number (ASCII value)
    int level; // L level
    int addr; // M address
    int mark; // to indicate unavailable or deleted
} symbol;

// ----- GLOBAL VARIABLES -----

symbol symbolTable[MAX_SYMBOL_TABLE_SIZE];
int symbolIndex = 0;
int *instructions;
int instIndex = 0;
int tokens[500];
int tokenIndex = 0;
int currToken;
char lexemes[500][12];
int lexemeIndex = 0;
char currLexeme[12];
int lexLevel = 0;

// ----- FUNCTION PROTOTYPES -----

void emit(int op, int l, int m);
void error(char *msg);
void nextToken();
void addToSymbolTable(int kind, char *name, int val, int level, int addr);
int SYMBOLTABLECHECK(char *string);
void PROGRAM();
void BLOCK();
void CONST_DECLARATION();
int VAR_DECLARATION();
void PROCEDURE_DECLARATION();
void STATEMENT();
void CONDITION();
void EXPRESSION();
void TERM();
void FACTOR();

// ----- HELPER FUNCTIONS -----

void emit(int op, int l, int m)
{
    instIndex += 3;
    instructions = (int*)realloc(instructions, instIndex * sizeof(int));
    instructions[instIndex-3] = op;
    instructions[instIndex-2] = l;
    instructions[instIndex-1] = m;
}

void error(char *msg)
{
    printf("%s", msg);
    FILE *elfFile = fopen("elf.txt", "w");
    fprintf(elfFile, "%s", msg);
    exit(1);
}

void nextToken()
{
    currToken = tokens[tokenIndex];
    tokenIndex++;
    if (currToken == identsym || currToken == numbersym)
    {
        strcpy(currLexeme, (char*)lexemes[lexemeIndex]);
        lexemeIndex++;
    }
}

void addToSymbolTable(int kind, char *name, int val, int level, int addr)
{
    symbolTable[symbolIndex].kind = kind;
    strcpy(symbolTable[symbolIndex].name, name);
    symbolTable[symbolIndex].val = val;
    symbolTable[symbolIndex].level = level;
    symbolTable[symbolIndex].addr = addr;
    symbolTable[symbolIndex].mark = 0;
    symbolIndex++;
}

void markSymbols(int level)
{
    for (int i=0; i<symbolIndex; i++)
    {
        if (symbolTable[i].level == level)
            symbolTable[i].mark = 1;
    }
}

int SYMBOLTABLECHECK(char *string)
{
    for (int i=0; i<MAX_SYMBOL_TABLE_SIZE; i++)
    {
        if (strcmp(symbolTable[i].name, string) == 0 && symbolTable[i].mark == 0)
            return i;
    }
    return -1;
}

// ----- PARSING FUNCTIONS -----

void PROGRAM()
{
    nextToken();
    BLOCK();
    nextToken();
    if (currToken != periodsym)
        error("Error: program must end with period");
    emit(9, 0, 3);
}

void BLOCK()
{
    int jmpInstIndex = instIndex-3;
    CONST_DECLARATION();
    int numVars = VAR_DECLARATION();
    PROCEDURE_DECLARATION();
    instructions[jmpInstIndex+2] = instIndex;
    emit(6, 0, 3+numVars);
    STATEMENT();
}

void CONST_DECLARATION()
{
    if (currToken == constsym)
    {
        do {
            nextToken();
            if (currToken != identsym)
                error("Error: const, var, read, procedure, and call keywords must be followed by identifier");
            if (SYMBOLTABLECHECK(currLexeme) != -1)
                error("Error: symbol name has already been declared");
            
            char constName[12];
            strcpy(constName, currLexeme);

            nextToken();
            if (currToken != eqsym)
                error("Error: constants must be assigned with =");
            
            nextToken();

            if (currToken != numbersym)
                error("Error: constants must be assigned an integer value");
            
            addToSymbolTable(1, constName, atoi(currLexeme), lexLevel, 0);

            nextToken();
        } while (currToken == commasym);

        if (currToken != semicolonsym)
            error("Error: constant and variable declarations must be followed by a semicolon");

        nextToken();
    }
}

int VAR_DECLARATION()
{
    int numVar = 0;
    if( currToken == varsym){
        do{
            numVar++;
            nextToken();
            if(currToken != identsym)
                error("Error: const, var, read, procedure, and call keywords must be followed by identifier");
            if (SYMBOLTABLECHECK(currLexeme) != -1)
                error("Error: symbol name has already been declared");
            addToSymbolTable(2, currLexeme, 0, lexLevel, numVar+2);
            nextToken();

        } while (currToken == commasym);
        if (currToken != semicolonsym)
            error("Error: constant and variable declarations must be followed by a semicolon");
        nextToken();
    }
    return numVar;
}

void PROCEDURE_DECLARATION()
{
    while (currToken == procsym){
        nextToken();
        if (currToken != identsym)
            error("Error: const, var, read, procedure, and call keywords must be followed by identifier");
        char procedureName[12];
        strcpy(procedureName, currLexeme);
        nextToken();
        if (currToken != semicolonsym)
            error("Error: procedure declaration must be followed by a semicolon");
        nextToken();
        addToSymbolTable(3, procedureName, 0, lexLevel, instIndex);
        emit(7,0,0);
        lexLevel++;
        BLOCK();
        emit(2,0,0);
        nextToken();
        markSymbols(lexLevel);
        lexLevel--;
        if (currToken != semicolonsym)
            error("Error: procedure declaration must be followed by a semicolon");
        nextToken();
    }
}

void STATEMENT()
{
    if(currToken == identsym){
        int symIndex = SYMBOLTABLECHECK(currLexeme);
        if (symIndex == -1)
            error("Error: undeclared identifier");
        if(symbolTable[symIndex].kind != 2)
            error("Error: only variable values may be altered");
        nextToken();
        if(currToken != becomessym)
            error("Error: assignment statements must use :=");
        nextToken();
        EXPRESSION();
        emit(4,0,symbolTable[symIndex].addr);
        return;
    }
    if (currToken == callsym){
        nextToken();
        if (currToken != identsym)
            error("Error: const, var, read, procedure, and call keywords must be followed by identifier");
        int idx = SYMBOLTABLECHECK(currLexeme);
        if (idx == -1)
            error("Error: undeclared identifier");
        if (symbolTable[idx].kind != 3)
            error("Error: call statement may only target procedures");
        emit(5, lexLevel-symbolTable[idx].level, symbolTable[idx].addr);
        nextToken();
        return;
    }
    if(currToken == beginsym){
        do
        {
            nextToken();
            STATEMENT();
        } while (currToken == semicolonsym);
        if (currToken != endsym)
            error("Error: begin must be followed by end");
        return;
    }
    if(currToken == ifsym){
        nextToken();
        CONDITION();
        int jpcIdx = instIndex;
        emit(8,0,0);
        if (currToken != thensym)
            error("Error: if must be followed by then");
        nextToken();
        STATEMENT();

        nextToken();
        if (currToken != elsesym)
            error("Error: if statement must include else clause");
        nextToken();
        STATEMENT();

        nextToken();
        if (currToken != fisym)
            error("Error: else must be followed by fi");
        nextToken();
        instructions[jpcIdx+2] = instIndex;
        return;
    }
    if (currToken == whilesym)
    {
        nextToken();
        int loopIdx = instIndex;
        CONDITION();
        if (currToken != dosym)
            error("Error: while must be followed by do");
        nextToken();
        int jpcIdx = instIndex;
        emit(8, 0, 0);
        STATEMENT();
        emit(7, 0, loopIdx);
        instructions[jpcIdx+2] = instIndex;
        return;
    }
    if (currToken == readsym)
    {
        nextToken();
        if (currToken != identsym)
            error("Error: const, var, read, procedure, and call keywords must be followed by identifier");
        int symIndex = SYMBOLTABLECHECK(currLexeme);
        if (symIndex == -1)
            error("Error: undeclared identifier");
        if (symbolTable[symIndex].kind != 2)
            error("Error: only variable values may be altered");
        nextToken();
        emit(9, 0, 2);
        emit(4, lexLevel-symbolTable[symIndex].level, symbolTable[symIndex].addr);
        return;
    }
    if (currToken == writesym)
    {
        nextToken();
        EXPRESSION();
        emit(9, 0, 1);
        return;
    }
}

void CONDITION()
{
    if (currToken == evensym)
    {
        nextToken();
        EXPRESSION();
        emit(2, 0, 11);
    }
    else
    {
        EXPRESSION();
        if (currToken == eqsym){
            nextToken();
            EXPRESSION();
            emit(2,0,5);
        } else if (currToken == neqsym){
            nextToken();
            EXPRESSION();
            emit(2,0,6);
        } else if (currToken == lessym){
            nextToken();
            EXPRESSION();
            emit(2,0,7);
        } else if (currToken == leqsym){
            nextToken();
            EXPRESSION();
            emit(2,0,8);
        } else if (currToken == gtrsym){
            nextToken();
            EXPRESSION();
            emit(2,0,9);
        } else if (currToken == geqsym){
            nextToken();
            EXPRESSION();
            emit(2,0,10);
        } else {
            error("Error: condition must contain comparison operator");
        }
    }
}

void EXPRESSION()
{
    TERM();
    while (currToken == plussym || currToken == minussym)
    {
        if (currToken == plussym)
        {
            nextToken();
            TERM();
            emit(2, 0, 1);
        }
        else
        {
            nextToken();
            TERM();
            emit(2, 0, 2);
        }
    }
}

void TERM()
{
    FACTOR();
    while (currToken == multsym || currToken == slashsym)
    {
        if (currToken == multsym)
        {
            nextToken();
            FACTOR();
            emit(2, 0, 3);
        }
        else
        {
            nextToken();
            FACTOR();
            emit(2, 0, 4);
        }
    }
}

void FACTOR()
{
    if (currToken == identsym){
        int symIdx = SYMBOLTABLECHECK(currLexeme);
        if (symIdx == -1)
            error("Error: undeclared identifier");
        if (symbolTable[symIdx].kind == 1)
            emit(1,0,symbolTable[symIdx].val);
        else
            emit(3, lexLevel-symbolTable[symIdx].level, symbolTable[symIdx].addr);
        nextToken();
    } else if (currToken == numbersym){
        emit(1,0,atoi(currLexeme));
        nextToken();
    } else if (currToken == lparentsym){
        nextToken();
        EXPRESSION();
        if (currToken != rparentsym)
            error("Error: right parenthesis must follow left parenthesis");
        nextToken();
    } else 
        error(" Error: arithmetic equations must contain operands, parentheses, numbers, or symbols");
}

// ----- MAIN -----

int main()
{
    // reads in tokens and adds them to tokens and lexemes arrays
    FILE *tokensFile = fopen("tokens.txt", "r");
    char line[15];
    while (fgets(line, sizeof(line), tokensFile))
    {
        int token;
        char lexeme[12];
        int amt = sscanf(line, "%d %s", &token, lexeme);
        tokens[tokenIndex] = token;
        tokenIndex++;
        if (amt == 2)
        {
            strcpy((char*)lexemes[lexemeIndex], lexeme);
            lexemeIndex++;
        }
        // checks for skipsym to add empty lexeme
        else if (token == skipsym)
            error("Error: Scanning error detected by lexer (skipsym present)");
    }

    
    // resets token and lexeme indexes
    tokenIndex = 0;
    lexemeIndex = 0;

    // initial placeholder JMP
    emit(7, 0, 0);

    // parsing
    PROGRAM();

    // prints assembly code and writes elf file

    FILE *elfFile = fopen("elf.txt", "w");

    for(int i=0; i<symbolIndex; i++)
        symbolTable[i].mark = 1;
    
    printf("\nAssembly Code:\n\n");

    printf("%4s\t%3s\t%1s\t%1s\n", "Line", "OP", "L", "M");

    char opCode[4];

    for(int i=0; i<instIndex; i+=3){

        if(instructions[i] == 1)
            strcpy(opCode, "LIT");
        else if (instructions[i] == 2)
            strcpy(opCode, "OPR");
        else if (instructions[i] == 3)
            strcpy(opCode, "LOD");
        else if (instructions[i] == 4)
            strcpy(opCode, "STO");
        else if (instructions[i] == 5)
            strcpy(opCode, "CAL");
        else if (instructions[i] == 6)
            strcpy(opCode, "INC");
        else if (instructions[i] == 7)
            strcpy(opCode, "JMP");
        else if (instructions[i] == 8)
            strcpy(opCode, "JPC");
        else if (instructions[i] == 9)
            strcpy(opCode, "SYS");
        
        printf("%3d\t%3s\t%1d\t%1d\n", i/3, opCode, instructions[i+1], instructions[i+2]);
        fprintf(elfFile, "%d %d %d\n", instructions[i], instructions[i+1], instructions[i+2]);
    }

    // prints symbol table

    printf("\nSymobl Table:\n\n");

    printf("Kind | Name\t| Value | Level | Address | Mark\n");

    printf("---------------------------------------------------\n");

    for(int i=0; i<symbolIndex; i++)
    {
        printf("%5d|%11s| %5d | %5d | %7d | %4d\n", symbolTable[i].kind, symbolTable[i].name, symbolTable[i].val, symbolTable[i].level, symbolTable[i].addr, symbolTable[i].mark);
    }

    
}