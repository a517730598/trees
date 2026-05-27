#include <conversion.h>

//Инициализация стэка чисел
void init_vstack(ValueStack *s) {
    s->top = -1;
}

//Инициализация стэка операнд
void init_opstack(OpStack *s) {
    s->top = -1;
}

//Проверка пустоты стэка чисел
int is_vstack_empty(ValueStack *s) {
    return s->top == -1;
}

//Проверка пустоты стэка операнд
int is_opstack_empty(OpStack *s) {
    return s->top == -1;
}

//Функция добавления элемента в стэк чисел
void push_value(ValueStack *s, double value) {
    if (s->top < 99) {
        s->values[++s->top] = value;
        return 1;
    }
    return 0;
}

//Удаление и возврат последнего элемента стэка чисел
double pop_value(ValueStack *s) {
    if (!is_dstack_empty(s)) {
        return s->values[s->top--];
    }
    return 0.0;
}

//Функция добавления элемента в стэк операнд
void push_op(OpStack *s, char op) {
    if (s->top < 99) {
        s->ops[++s->top] = op;
        return 1;
    }
    return 0;
}

//Удаление и возврат последней операнды стэка
char pop_op(OpStack *s) {
    if (!is_dstack_empty(s)) {
        return s->ops[s->top--];
    }
    return 0;
}

//Возвращает приоритет операнды
int precedence(char op) {
        switch (op) {
        case '+': return 1;
        case '-': return 1;
        case '*': return 2;
        case '/': return 2;
        default: return 0;
    }
}

//Возвращает результат операции
double apply_op(double a, double b, char op, long *num_operations) {
    (*num_operations)++;
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default: return 0;
    }
}

//Функция подсчета инфиксной записи
int evaluate_infix(const char *expression, double *result,
                   char *error_msg, long *num_operations) {
    ValueStack vals;
    OpStack ops;
    init_dstack(&vals);
    init_dstack(&ops);
    *num_operations = 0;

    for (int i = 0; expression[i]; i++) {
        if (isspace(expression[i])) continue;

        if (isdigit(expression[i]) || expression[i] == '.') {
            char *endptr;
            double num = strtod(&expression[i], &endptr);
            push_value(&vals, num);
            i = endptr - expression - 1;
            
        } else if (expression[i] == '(') {
            push_op(&ops, '(');
        } else if (expression[i] == ')') {
            while (ops.top >= 0 && ops.ops[ops.top] != '(') {
                if (is_dstack_empty(&vals)) {
                    if (error_msg) sprintf(error_msg,
                        "Error: insufficient operands for the operator");
                    return -1;
                }
                double b = pop_value(&vals);

                if (is_dstack_empty(&vals)) {
                    if (error_msg) sprintf(error_msg,
                        "Error: insufficient operands for the operator");
                    return -1;
                }
                double a = pop_value(&vals);

                if (is_dstack_empty(&ops)) {
                    if (error_msg) sprintf(error_msg, "Error");
                    return -1;
                }
                char op = pop_op(&ops);

                push_value(&vals, apply_op(a, b, op, num_operations));
            }
            if (ops.top < 0) {
                if (error_msg) sprintf(error_msg, "Mismatched parentheses");
                return -1;
            }
            pop_op(&ops);
        } else if (strchr("+-*/", expression[i])) {
            while (ops.top >= 0 && ops.ops[ops.top] != '(' &&
                   precedence(ops.ops[ops.top]) >= precedence(expression[i])) {
                if (is_dstack_empty(&vals)) {
                    if (error_msg) sprintf(error_msg,
                        "Error: insufficient operands for the operator");
                    return -1;
                }
                double b = pop_value(&vals);

                if (is_dstack_empty(&vals)) {
                    if (error_msg) sprintf(error_msg,
                        "Error: insufficient operands for the operator");
                    return -1;
                }
                double a = pop_value(&vals);

                if (is_dstack_empty(&ops)) {
                    if (error_msg) sprintf(error_msg, "Error");
                    return -1;
                }
                char op = pop_op(&ops);

                push_value(&vals, apply_op(a, b, op, num_operations));
            }
            push_op(&ops, expression[i]);
        } else {
            sprintf(error_msg, "Invalid character: %c", expression[i]);
            return -1;
        }
    }

    while (ops.top >= 0) {
        if (is_dstack_empty(&vals)) {
            if (error_msg) sprintf(error_msg,
                "Error: insufficient operands for the operator");
            return -1;
        }
        double b = pop_value(&vals);

        if (is_dstack_empty(&vals)) {
            if (error_msg) sprintf(error_msg,
                "Error: insufficient operands for the operator");
            return -1;
        }
        double a = pop_value(&vals);

        if (is_dstack_empty(&ops)) {
            if (error_msg) sprintf(error_msg, "Error");
            return -1;
        }
        char op = pop_op(&ops);

        push_value(&vals, apply_op(a, b, op, num_operations));
    }

    if (vals.top != 0) {
        if (error_msg) sprintf(error_msg, "Invalid expression");
        return -1;
    }

    *result = pop_value(&vals);
    return 0;
}
