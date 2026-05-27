#ifndef CONVERSION_H
#define CONVERSION_H

#define MAX_STACK 100

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>


typedef struct {
    char items[100];
    int top;
} Stack;

void init_stack(Stack *s);//Иницилизация стэка
int is_empty(Stack *s);//Проверка стэка
char peek(Stack *s);//Возврат последнего символа из стэка
void push(Stack *s, char c);//Вставка в стэк
char pop(Stack *s);//Удаление и возврат последнего элемента стэка
int get_priority(char op);//ВОзвращает приоритет операнды
int get_associative(char op);//Возвращает 1 при возведении в степень
int append_char(char *postfix, size_t postfix_len, char c, size_t *pos);//добавляет элемент в постфиксную запись

//Функция перевода выражения из инфиксной в постфиксную запись
int infix_to_postfix(const char* infix, char* postfix, size_t postfix_len,
                     char* error_msg, long* num_operations);

//Функция подсчета постфиксной записи
int evaluate_postfix(const char *postfix, double *result,
                     char *error_msg, long *num_operations);

//Проверка синтаксиса выражения
int check_expression_syntax(const char *expression, char *error_msg);

//Функция подсчета инфиксной записи
int evaluate_infix(const char *expression, double *result,
                   char *error_msg, long *num_operations);

//Структура хранения элементов
typedef struct {
    double values[MAX_STACK];
    int top;
} ValueStack;

//Структура хранения операнд
typedef struct {
    char ops[MAX_STACK];
    int top;
} OpStack;

void push_value(ValueStack *s, double value);//Функция добавления элемента в стэк элементов
double pop_value(ValueStack *s);//Удаление и возврат последнего элемента стэка
void push_op(OpStack *s, char op);//Функция добавления элемента в стэк операнд
char pop_op(OpStack *s);//Удаление и возврат последней операнды стэка
int precedence(char op);////Вjзвращает приоритет операнды
double apply_op(double a, double b, char op, long *num_operations);//возвразает резулятат операции

#endif
