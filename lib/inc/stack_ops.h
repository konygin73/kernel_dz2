#ifndef _STACK_OPS_H_
#define _STACK_OPS_H_

int stack_push(int);/* Добавить элемент на вершину стека | int (STACK_OK, ошибка) */
int stack_pop(int*);/* Удалить и вернуть элемент с вершины | int (int* значение) */
int stack_peek(int*);/* Получить значение с вершины без удаления | int (int* значение) */
int stack_is_empty(void);/* Проверить пустоту стека | int (1 - пусто, 0 - не пусто) */
int stack_size(void);/* Получить размер стека | int (количество элементов) или ошибка */
int stack_clear(void);/* Очистить стек | int */

#endif /* _STACK_OPS_H_ */
