#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "kernel_stack.h"
#include "stack.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Konygin");
MODULE_DESCRIPTION("Stack with sysfs interface");
MODULE_VERSION("1.0.0");

static int stack_size = DEFAULT_STACK_SIZE;
module_param(stack_size, int, 0444);
MODULE_PARM_DESC(stack_size, "stack size");

static int __init kernel_stack_init(void)
{
    int ret;

    pr_info("%s: initializing module\n", MODULE_NAME);

    ret = stack_storage_init(stack_size);
    if (ret) {
        pr_err("%s: failed to initialize stack storage (err: %d)\n", MODULE_NAME, ret);
        return ret;
    }

    ret = sysfs_interface_init();
    if (ret) {
        pr_err("%s: failed to initialize sysfs interface (err: %d)\n", MODULE_NAME, ret);
        stack_storage_destroy();
        return ret;
    }

    pr_info("%s: module successfully loaded with stack size %d\n", MODULE_NAME, stack_size);
    return 0;
}

static void __exit kernel_stack_exit(void)
{
    pr_info("%s: unloading interface\n", MODULE_NAME);
    sysfs_interface_exit();

    pr_info("%s: unloading storage\n", MODULE_NAME);
    stack_storage_destroy();

    pr_info("%s: module successfully unloaded\n", MODULE_NAME);
}

module_init(kernel_stack_init);
module_exit(kernel_stack_exit);
