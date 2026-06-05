#ifndef _STACK_H_
#define _STACK_H_

#define DEFAULT_STACK_SIZE 1024

struct stack {
    struct list_head elements;
    int size;
};

struct stack_entry {
    struct list_head list;
    int data;
};

int stack_storage_init(int size);
void stack_storage_destroy(void);

#endif /* _STACK_H_ */
