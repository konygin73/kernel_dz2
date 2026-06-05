#include <linux/slab.h>
#include <linux/list.h>
#include <linux/spinlock.h>
#include <linux/errno.h>
#include "kernel_stack.h"
#include "stack.h"
#include "stack_ops.h"

extern struct stack my_stack;
extern int max_elements;
extern bool is_initialized;

int stack_push(int value)
{
    struct stack_entry *new_entry;

    if (!is_initialized) {
        return STACK_INVALID;
    }

    if (my_stack.size >= max_elements) {
        return STACK_NOMEM;
    }

    new_entry = kmalloc(sizeof(struct stack_entry), GFP_KERNEL);
    if (!new_entry) {
        return STACK_NOMEM;
    }

    new_entry->data = value;

    list_add(&new_entry->list, &my_stack.elements);
    my_stack.size++;

    return STACK_OK;
}

int stack_pop(int *value)
{
    struct stack_entry *top_entry;
    int ret = STACK_OK;

    if (!value) {
        return STACK_INVALID;
    }

    if (!is_initialized) {
        return STACK_INVALID;
    }

    if (list_empty(&my_stack.elements)) {
        return STACK_EMPTY;
    }

    top_entry = list_first_entry(&my_stack.elements, struct stack_entry, list);
    *value = top_entry->data;

    list_del(&top_entry->list);
    my_stack.size--;

    kfree(top_entry);
    return ret;
}

int stack_peek(int *value)
{
    struct stack_entry *top_entry;
    int ret = STACK_OK;

    if (!is_initialized) {
        return STACK_INVALID;
    }

    if (list_empty(&my_stack.elements)) {
        return STACK_EMPTY;
    }

    top_entry = list_first_entry(&my_stack.elements, struct stack_entry, list);
    *value = top_entry->data;

    return ret;
}

int stack_is_empty(void)
{
    if (!is_initialized) {
        return STACK_INVALID;
    }

    return my_stack.size == 0;
}

int stack_size(void)
{
    int count;

    if (!is_initialized) {
        return STACK_INVALID;
    }

    count = my_stack.size;

    return count;
}

int stack_clear(void)
{
    struct stack_entry *entry, *tmp;

    if (!is_initialized) {
        return STACK_INVALID;
    }

    list_for_each_entry_safe(entry, tmp, &my_stack.elements, list) {
        list_del(&entry->list);
        kfree(entry);
    }

    my_stack.size = 0;

    pr_info("%s: stack has been cleared\n", MODULE_NAME);

    return STACK_OK;
}

