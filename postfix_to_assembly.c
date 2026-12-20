
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS   100
#define MAX_REGS     50
#define TOKEN_LEN    32

typedef struct {
    int regNum[MAX_TOKENS];
    int top;
} RegStack;

void initStack(RegStack *s) { s->top = -1; }
int  isEmpty(RegStack *s)   { return s->top == -1; }

void push(RegStack *s, int reg) {
    if (s->top >= MAX_TOKENS - 1) {
        fprintf(stderr, "Error: register stack overflow.\n");
        exit(EXIT_FAILURE);
    }
    s->regNum[++(s->top)] = reg;
}

int pop(RegStack *s) {
    if (isEmpty(s)) {
        fprintf(stderr, "Error: invalid postfix expression (stack underflow).\n");
        exit(EXIT_FAILURE);
    }
    return s->regNum[(s->top)--];
}

/* ---------- free-register pool ---------- */
int  regInUse[MAX_REGS];   /* 1 = busy, 0 = free                */
int  regHighWater = 0;     /* max simultaneous registers needed */

int allocReg(void) {
    for (int i = 0; i < MAX_REGS; i++) {
        if (!regInUse[i]) {
            regInUse[i] = 1;
            if (i + 1 > regHighWater) regHighWater = i + 1;
            return i;
        }
    }
    fprintf(stderr, "Error: out of registers.\n");
    exit(EXIT_FAILURE);
}

void freeReg(int r) {
    regInUse[r] = 0;
}

int isOperator(const char *tok) {
    return strlen(tok) == 1 &&
           (tok[0] == '+' || tok[0] == '-' || tok[0] == '*' || tok[0] == '/');
}

const char *opMnemonic(char op) {
    switch (op) {
        case '+': return "ADD";
        case '-': return "SUB";
        case '*': return "MUL";
        case '/': return "DIV";
        default : return "???";
    }
}

int main(void) {
    char expr[512];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int  tokenCount = 0;

    printf("Enter a postfix expression (space-separated tokens):\n");
    printf("  e.g.  a b + c *\n> ");

    if (!fgets(expr, sizeof(expr), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    /* strip trailing newline */
    expr[strcspn(expr, "\n")] = '\0';

    /* ---------- tokenize on whitespace ---------- */
    char *tok = strtok(expr, " \t");
    while (tok != NULL) {
        if (tokenCount >= MAX_TOKENS) {
            fprintf(stderr, "Error: expression too long.\n");
            return EXIT_FAILURE;
        }
        strncpy(tokens[tokenCount], tok, TOKEN_LEN - 1);
        tokens[tokenCount][TOKEN_LEN - 1] = '\0';
        tokenCount++;
        tok = strtok(NULL, " \t");
    }

    if (tokenCount == 0) {
        fprintf(stderr, "Error: empty expression.\n");
        return EXIT_FAILURE;
    }

    RegStack rs;
    initStack(&rs);
    memset(regInUse, 0, sizeof(regInUse));

    printf("\nGenerated Assembly Code\n");
    printf("------------------------\n");

    for (int i = 0; i < tokenCount; i++) {
        char *t = tokens[i];

        if (isOperator(t)) {
            int rbNum = pop(&rs);   /* right operand register */
            int raNum = pop(&rs);   /* left  operand register */

            printf("%-5s R%d, R%d, R%d\n", opMnemonic(t[0]), raNum, raNum, rbNum);

            freeReg(rbNum);         /* right-hand register no longer needed */
            push(&rs, raNum);       /* result stays in the left register    */
        } else {
            /* operand: literal number or identifier */
            int r = allocReg();
            printf("MOV   R%d, %s\n", r, t);
            push(&rs, r);
        }
    }

    if (rs.top != 0) {
        fprintf(stderr,
            "\nError: invalid postfix expression "
            "(more than one value left on the stack).\n");
        return EXIT_FAILURE;
    }

    int resultReg = pop(&rs);
    printf("\nFinal result is in register R%d\n", resultReg);
    printf("Peak registers used: %d\n", regHighWater);

    return EXIT_SUCCESS;
}

