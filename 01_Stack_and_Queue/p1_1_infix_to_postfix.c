#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char item) {
    if (top >= MAX - 1) {
        printf("Stack Overflow\n");
    } else {
        stack[++top] = item;
    }
}

char pop(void) {
    if (top == -1) {
        return '\0';
    }
    return stack[top--];
}

int precedence(char symbol) {
    switch (symbol) {
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default:  return 0;
    }
}

void infixToPostfix(const char infix[], char postfix[]) {
    int i = 0, j = 0;
    char item, x;

    push('#');

    while ((item = infix[i++]) != '\0') {
        if (isalnum((unsigned char)item)) {
            postfix[j++] = item;
        } else if (item == '(') {
            push(item);
        } else if (item == ')') {
            while ((x = pop()) != '(' && x != '\0') {
                postfix[j++] = x;
            }
        } else {
            while (precedence(stack[top]) >= precedence(item)) {
                if (item == '^' && stack[top] == '^') {
                    break;
                }
                postfix[j++] = pop();
            }
            push(item);
        }
    }

    while (stack[top] != '#') {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
}

int main(void) {
    char infix[MAX], postfix[MAX];

    printf("Enter a valid Infix Expression: ");
    scanf("%99s", infix);

    infixToPostfix(infix, postfix);
    printf("Equivalent Postfix Expression: %s\n", postfix);

    return 0;
}
