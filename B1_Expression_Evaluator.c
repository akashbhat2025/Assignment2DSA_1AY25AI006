#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef enum {
    lparen, rparen, plus, minus, times, divide, mod, eos, operand
} precedence;

int isp[] = {0, 19, 12, 12, 13, 13, 13, 0, 0};
int icp[] = {20, 19, 12, 12, 13, 13, 13, 0, 0};

precedence *op_stack;
int op_top = 0, op_cap = 4;

int val_stack[MAX];
int val_top = -1;

void push_op(precedence item) {
    if (op_top + 1 >= op_cap) {
        int old_cap = op_cap;
        op_cap *= 2;
        precedence *temp = realloc(op_stack, op_cap * sizeof(precedence));
        if (!temp) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        op_stack = temp;
        printf("stack grew from %d to %d\n", old_cap, op_cap);
    }
    op_stack[++op_top] = item;
}

precedence pop_op() {
    return op_stack[op_top--];
}

char get_symbol(precedence p) {
    switch (p) {
        case lparen: return '(';
        case rparen: return ')';
        case plus: return '+';
        case minus: return '-';
        case times: return '*';
        case divide: return '/';
        case mod: return '%';
        default: return '#';
    }
}

precedence get_token(char c) {
    switch (c) {
        case '(': return lparen;
        case ')': return rparen;
        case '+': return plus;
        case '-': return minus;
        case '*': return times;
        case '/': return divide;
        case '%': return mod;
        case '\0': return eos;
        default: return operand;
    }
}

void print_op_stack() {
    printf("[ ");
    for (int i = 1; i <= op_top; i++) {
        printf("%c ", get_symbol(op_stack[i]));
    }
    printf("]");
}

void print_val_stack() {
    printf("[ ");
    for (int i = 0; i <= val_top; i++) {
        printf("%d ", val_stack[i]);
    }
    printf("]");
}

int check_balanced(char *expr) {
    int count = 0;
    for (int i = 0; expr[i] != '\0'; i++) {
        if (expr[i] == '(') count++;
        else if (expr[i] == ')') {
            count--;
            if (count < 0) return 0;
        }
    }
    return count == 0;
}

void infix_to_postfix(char *infix, char *postfix, int show_trace) {
    op_top = 0;
    op_stack[0] = eos;
    int j = 0;

    if (show_trace) printf("\n--- Infix to Postfix Trace ---\n");

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (c == ' ') continue;
        precedence token = get_token(c);

        if (token == operand) {
            postfix[j++] = c;
        } else if (token == rparen) {
            while (op_stack[op_top] != lparen) {
                postfix[j++] = get_symbol(pop_op());
            }
            pop_op();
        } else {
            while (isp[op_stack[op_top]] >= icp[token]) {
                postfix[j++] = get_symbol(pop_op());
            }
            push_op(token);
        }

        if (show_trace) {
            printf("Token: %c\tStack: ", c);
            print_op_stack();
            printf("\n");
        }
    }

    while (op_top > 0) {
        postfix[j++] = get_symbol(pop_op());
        if (show_trace) {
            printf("Token: EOS\tStack: ");
            print_op_stack();
            printf("\n");
        }
    }
    postfix[j] = '\0';
}

void infix_to_prefix(char *infix, char *prefix) {
    char rev[MAX], temp[MAX];
    int len = strlen(infix), k = 0;

    for (int i = len - 1; i >= 0; i--) {
        if (infix[i] == ' ') continue;
        if (infix[i] == '(') rev[k++] = ')';
        else if (infix[i] == ')') rev[k++] = '(';
        else rev[k++] = infix[i];
    }
    rev[k] = '\0';

    int saved_isp = isp[lparen], saved_icp = icp[lparen];
    infix_to_postfix(rev, temp, 0);
    isp[lparen] = saved_isp;
    icp[lparen] = saved_icp;

    int tlen = strlen(temp);
    for (int i = 0; i < tlen; i++) {
        prefix[i] = temp[tlen - 1 - i];
    }
    prefix[tlen] = '\0';
}

int eval_postfix(char *postfix) {
    val_top = -1;
    printf("\n--- Postfix Evaluation Trace ---\n");

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isdigit(c)) {
            val_stack[++val_top] = c - '0';
        } else {
            int b = val_stack[val_top--];
            int a = val_stack[val_top--];
            switch (c) {
                case '+': val_stack[++val_top] = a + b; break;
                case '-': val_stack[++val_top] = a - b; break;
                case '*': val_stack[++val_top] = a * b; break;
                case '/': val_stack[++val_top] = a / b; break;
                case '%': val_stack[++val_top] = a % b; break;
            }
        }
        printf("Token: %c\tStack: ", c);
        print_val_stack();
        printf("\n");
    }
    return val_stack[val_top];
}

int main() {
    char infix[MAX], postfix[MAX], prefix[MAX];
    op_stack = malloc(op_cap * sizeof(precedence));

    printf("Enter infix expression: ");
    fgets(infix, MAX, stdin);
    infix[strcspn(infix, "\n")] = '\0';

    if (!check_balanced(infix)) {
        printf("Error: Unbalanced parentheses! Expression rejected.\n");
        free(op_stack);
        return 1;
    }

    infix_to_postfix(infix, postfix, 1);

    printf("\nPostfix: ");
    for (int i = 0; postfix[i] != '\0'; i++) printf("%c ", postfix[i]);
    printf("\n");

    infix_to_prefix(infix, prefix);
    printf("Prefix : ");
    for (int i = 0; prefix[i] != '\0'; i++) printf("%c ", prefix[i]);
    printf("\n");

    int res = eval_postfix(postfix);
    printf("\nResult: %d\n", res);

    free(op_stack);
    return 0;
}
