#include <linux/slab.h>
#include <linux/list.h>
#include <linux/errno.h>
#include "kernel_stack.h"
#include "stack.h"
#include "stack_ops.h"

struct stack my_stack;
int max_elements = 0;
bool is_initialized = false;

int stack_storage_init(int size)
{
    if (size <= 0) {
        pr_err("%s: stack_init - invalid size %d\n", MODULE_NAME, size);
        return -EINVAL;
    }

    INIT_LIST_HEAD(&my_stack.elements);
    my_stack.size = 0;
    max_elements = size;
    is_initialized = true;

    return 0;
}

void stack_storage_destroy()
{
    struct stack_entry *entry, *tmp;

    if (!is_initialized) {
        return;
    }

    list_for_each_entry_safe(entry, tmp, &my_stack.elements, list) {
        list_del(&entry->list);
        kfree(entry);
    }

    my_stack.size = 0;
    max_elements = 0;
    is_initialized = false;
}
