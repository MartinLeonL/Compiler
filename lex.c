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
#include <ctype.h>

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

// ----- GLOBAL VARIABLE -----

TokenType tokens[500]; // list of all the tokens
int tokenIndex = 0;

// ----- FUNCTIONS -----

// checks if location in program is a reserved word and returns lexeme
char* isReservedWord(char* program, int* index)
{
    char substring[20]; // buffer for substring
    int len;

    len = strlen("begin");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "begin")==0){
            tokens[tokenIndex++] = beginsym;
            *index += len-1;
            return "begin";
        }
    }

    len = strlen("end");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "end")==0){
            tokens[tokenIndex++] = endsym;
            *index += len-1;
            return "end";
        }
    }

    len = strlen("if");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "if")==0){
            tokens[tokenIndex++] = ifsym;
            *index += len-1;
            return "if";
        }
    }

    len = strlen("fi");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "fi")==0){
            tokens[tokenIndex++] = fisym;
            *index += len-1;
            return "fi";
        }
    }

    len = strlen("then");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "then")==0){
            tokens[tokenIndex++] = thensym;
            *index += len-1;
            return "then";
        }
    }

    len = strlen("while");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "while")==0){
            tokens[tokenIndex++] = whilesym;
            *index += len-1;
            return "while";
        }
    }

    len = strlen("do");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "do")==0){
            tokens[tokenIndex++] = dosym;
            *index += len-1;
            return "do";
        }
    }

    len = strlen("call");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "call")==0){
            tokens[tokenIndex++] = callsym;
            *index += len-1;
            return "call";
        }
    }

    len = strlen("const");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "const")==0){
            tokens[tokenIndex++] = constsym;
            *index += len-1;
            return "const";
        }
    }

    len = strlen("var");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "var")==0){
            tokens[tokenIndex++] = varsym;
            *index += len-1;
            return "var";
        }
    }

    len = strlen("procedure");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "procedure")==0){
            tokens[tokenIndex++] = procsym;
            *index += len-1;
            return "procedure";
        }
    }

    len = strlen("write");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "write")==0){
            tokens[tokenIndex++] = writesym;
            *index += len-1;
            return "write";
        }
    }

    len = strlen("read");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "read")==0){
            tokens[tokenIndex++] = readsym;
            *index += len-1;
            return "read";
        }
    }

    len = strlen("else");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "else")==0){
            tokens[tokenIndex++] = elsesym;
            *index += len-1;
            return "else";
        }
    }

    len = strlen("even");
    if (program[*index+len-1] != '\0'){
        strncpy(substring, program + *index, len);
        substring[len] = '\0';
        if (strcmp(substring, "even")==0){
            tokens[tokenIndex++] = evensym;
            *index += len-1;
            return "even";
        }
    }

    return NULL; // no reserved word found
}

// checks if location in program is a special symbol and returns lexeme
char* isSpecialSymbol(char* program, int* index)
{
    switch(program[*index])
    {
        case '+':
            tokens[tokenIndex] = plussym;
            tokenIndex++;
            return "+";
        case '-':
            tokens[tokenIndex] = minussym;
            tokenIndex++;
            return "-";
        case '*':
            tokens[tokenIndex] = multsym;
            tokenIndex++;
            return "*";
        case '/':
            tokens[tokenIndex] = slashsym;
            tokenIndex++;
            return "/";
        case '=':
            tokens[tokenIndex] = eqsym;
            tokenIndex++;
            return "=";
        case '<':
            if(program[*index+1]!='\0'){
                switch(program[*index+1]){
                    case '>':
                        tokens[tokenIndex] = neqsym;
                        tokenIndex++;
                        (*index)++;
                        return"<>";
                    case '=':
                        tokens[tokenIndex] = leqsym;
                        tokenIndex++;
                        (*index)++;
                        return"<=";
                    default:
                        tokens[tokenIndex] = lessym;
                        tokenIndex++;
                        return "<";
                }
            }else{
                tokens[tokenIndex] = lessym;
                tokenIndex++;
                return "<";
            }
        case '>':
            if(program[*index+1]!='\0'){
                switch(program[*index+1]){
                    case '=':
                        tokens[tokenIndex] = geqsym;
                        tokenIndex++;
                        (*index)++;
                        return">=";
                    default:
                        tokens[tokenIndex] = gtrsym;
                        tokenIndex++;
                        return ">";
                }
            }else{
                tokens[tokenIndex] = gtrsym;
                tokenIndex++;
                return ">";
            }
        case '(':
            tokens[tokenIndex] = lparentsym;
            tokenIndex++;
            return "(";
        case ')':
            tokens[tokenIndex] = rparentsym;
            tokenIndex++;
            return ")";
        case ',':
            tokens[tokenIndex] = commasym;
            tokenIndex++;
            return ",";
        case ';':
            tokens[tokenIndex] = semicolonsym;
            tokenIndex++;
            return ";";
        case '.':
            tokens[tokenIndex] = periodsym;
            tokenIndex++;
            return ".";
        case ':':
            if(program[*index+1]!='\0' && program[*index+1]=='='){
                tokens[tokenIndex] = becomessym;
                tokenIndex++;
                (*index)++;
                return ":=";
            }
    }

    tokens[tokenIndex++] = skipsym;
    char* invalidSymbol = (char*)malloc(2 * sizeof(char));
    invalidSymbol[0] = program[*index];
    invalidSymbol[1] = '\0';
    return invalidSymbol;
}

// checks if location in program is an identifier and returns lexeme
char* isIdentifier(char* program, int* index, char** identifeir, int* identifierIndex)
{
    int identifierLen = 0;
    char tempString[50];
    // Checks if first character is a letter
    if(isalpha(program[*index])){

        tempString[identifierLen] = program[*index];
        identifierLen++;
        (*index)++;
        int tempIndex = *index;
        // Checks for letters and digits
        while(isalpha(program[*index])||isdigit(program[*index])){
            tempString[identifierLen] = program[*index];
            identifierLen++;
            (*index)++;
            tempIndex=*index;

        }

        // Adds string into identifier
        tempString[identifierLen] = '\0';
        identifeir[*identifierIndex]=malloc(identifierLen+1);
        strcpy(identifeir[*identifierIndex],tempString);

        // Adds Token (skipsym token if identifier is longer than 11 characters)
        if (identifierLen<=11)
            tokens[tokenIndex] = identsym;
        else
            tokens[tokenIndex] = skipsym;
        tokenIndex++;

        (*identifierIndex)++;
        return identifeir[*identifierIndex-1];
    }
    // If first value not a letter terminates
    return NULL;
}

// checks if location in program is a number and returns lexeme
char* isNumber(char* program, int* index, char** identifeir, int* identifierIndex)
{
    int identifierLen = 0;
    char tempString[50];
    if(isdigit(program[*index])){
        while(isdigit(program[*index])){
                // If reserved word end loop

                tempString[identifierLen] = program[*index];
                identifierLen++;
                (*index)++;

            }

        // Adds string into identifier
        tempString[identifierLen] = '\0';
        identifeir[*identifierIndex]=malloc(identifierLen+1);
        strcpy(identifeir[*identifierIndex],tempString);
        // Adds Token (skipsym token if number is longer than 5 characters)
        if (identifierLen<=5)
            tokens[tokenIndex] = numbersym;
        else
            tokens[tokenIndex] = skipsym;
        tokenIndex++;

        (*identifierIndex)++;
        return identifeir[*identifierIndex-1];
    }
    return NULL;
}

// ----- MAIN -----

int main(int argc, char* argv[])
{
    // checks if the argument count is correct
    if (argc != 2){
        printf("ERROR: argument count incorrect");
        return 0;
    }

    // opens file
    FILE* input = fopen(argv[1], "r");

    // prints source program and stores it in a string
    printf("Source Program:\n\n");
    char character;
    char* program = (char*)malloc(0);
    int c = 0;
    while ((character = fgetc(input)) != EOF) {
        printf("%c", character);
        c++;
        program = (char*)realloc(program, c*sizeof(char));
        program[c-1] = character;
    }
    program[c] = '\0';


    // finds lexemes and prints lexeme table
    printf("\nLexeme Table:\n\n");

    char* lexemes[500];
    int lexemesIndex = 0;
    char* identifiers[500];
    int identifierIndex = 0;
    // finds lexemes
    int foundComment = 0;
    int commentIndex;
    int identifierCommentIndex;
    for (int i = 0; i < strlen(program); i++) {

        // ignores whitespaces
        if (program[i] == ' ' || program[i] == '\n' || program[i] == '\t' || program[i] == '\r')
            continue;

        // checks opening comment (keeps track of index)
        if (!foundComment && i>0 && program[i] == '*' && program[i-1] == '/'){
            foundComment = 1;
            commentIndex = tokenIndex;
            lexemesIndex = commentIndex;
            identifierCommentIndex = identifierIndex;
            continue;
        }

        // checks closing comment (returns token index to opening comment)
        if (foundComment && program[i] == '/' && program[i-1] == '*'){
            foundComment = 0;
            tokenIndex = commentIndex;
            lexemesIndex = commentIndex;
            identifierIndex = identifierCommentIndex;
            continue;
        }

        // checks for reserved word
        char* token = isReservedWord(program,&i);
        if(token!=NULL){
            lexemes[lexemesIndex] = token;
            lexemesIndex++;
            continue;
        }

        // checks for number
        token = isNumber(program, &i, identifiers, &identifierIndex);
        if (token != NULL) {
            lexemes[lexemesIndex] = token;
            lexemesIndex++;
            i--;
            continue;
        }

        // checks for identifier
        token = isIdentifier(program, &i, identifiers, &identifierIndex);
        if (token != NULL) {
            lexemes[lexemesIndex] = token;
            lexemesIndex++;
            i--;
            continue;
        }

        // checks for special symbol
        lexemes[lexemesIndex] = isSpecialSymbol(program, &i);
        lexemesIndex++;
    }

    // prints lexeme table
    printf("lexeme\t\ttoken type\n");
    for (int i=0; i<tokenIndex; i++){
        printf("%s\t\t", lexemes[i]);
        if (tokens[i] == skipsym){
            if (isalpha(lexemes[i][0])){
                printf("Identifier too long\n");
            } else if (isdigit(lexemes[i][0])){
                printf("Number too long\n");
            } else {
                printf("Invalid symbol\n");
            }
        } else {
            printf("%d\n", tokens[i]);
        }
    }

    // prints token list and writes it to tokens file
    c = 0;
    FILE *tokensFile = fopen("tokens.txt", "w");
    printf("\nToken List:\n\n");
    for (int i=0; i<tokenIndex; i++){
        printf("%d ", tokens[i]);
        fprintf(tokensFile, "%d ", tokens[i]);
        if (tokens[i] == identsym || tokens[i] == numbersym){
            printf("%s ", identifiers[c]);
            fprintf(tokensFile, "%s ", identifiers[c]);
            c++;
        } else if (tokens[i] == skipsym){
            c++;
            if (strlen(lexemes[i])==1) c--;
        }
        fprintf(tokensFile, "\n");
    }
}