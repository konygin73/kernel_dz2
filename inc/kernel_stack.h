#ifndef _KERNEL_STACK_H_
#define _KERNEL_STACK_H_

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/types.h>

#define MODULE_NAME "kernel_stack"
#define SYSFS_DIR_NAME "kernel_stack"
#define STACK_OK          0      /* Операция успешна */
#define STACK_EMPTY      -1      /* Стек пуст */
#define STACK_NOMEM      -2      /* Нет памяти */
#define STACK_INVALID    -3      /* Неверный параметр */
#define DEFAULT_STACK_SIZE 1024

int sysfs_interface_init(void);
void sysfs_interface_exit(void);

#endif /* _KERNEL_STACK_H_ */
