#include <linux/kobject.h>
#include <linux/string.h>
#include <linux/sysfs.h>
#include "kernel_stack.h"
#include "stack.h"
#include "stack_ops.h"

static struct kobject *kstack_kobj;

static ssize_t push_store(struct kobject *kobj, struct kobj_attribute *attr,
                          const char *buf, size_t count)
{
    int ret;
    int value;

    ret = kstrtoint(buf, 10, &value);
    if (ret) {
        pr_err("%s: sysfs push - invalid integer input\n", MODULE_NAME);
        return ret;
    }

    ret = stack_push(value);
    if (ret) {
        pr_warn("%s: sysfs push failed (err: %d)\n", MODULE_NAME, ret);
        return ret;
    }

    return count;
}
static struct kobj_attribute push_attr = __ATTR_WO(push);

static ssize_t pop_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    int ret;
    int value;

    ret = stack_pop(&value);
    if (ret) {
        return sprintf(buf, "Error stack: %d\n", ret);
    }

    return sprintf(buf, "%d\n", value);
}
static struct kobj_attribute pop_attr = __ATTR_RO(pop);

static ssize_t peek_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    int ret;
    int value;

    ret = stack_peek(&value);
    if (ret) {
        return sprintf(buf, "Error stack: %d\n", ret);
    }

    return sprintf(buf, "%d\n", value);
}
static struct kobj_attribute peek_attr = __ATTR_RO(peek);

static ssize_t is_empty_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    int ret;

    ret = stack_is_empty();
    return sprintf(buf, "%d\n", ret);
}
static struct kobj_attribute is_empty_attr = __ATTR_RO(is_empty);

static ssize_t size_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    int ret;

    ret = stack_size();
    return sprintf(buf, "%d\n", ret);
}
static struct kobj_attribute size_attr = __ATTR_RO(size);

static ssize_t clear_store(struct kobject *kobj, struct kobj_attribute *attr,
                          const char *buf, size_t count)
{
    int ret;

    ret = stack_clear();
    if (ret) {
        pr_warn("%s: sysfs push failed (err: %d)\n", MODULE_NAME, ret);
        return ret;
    }

    return count;
}
static struct kobj_attribute clear_attr = __ATTR_WO(clear);

static struct attribute *kstack_attrs[] = {
    &push_attr.attr,
    &pop_attr.attr,
    &peek_attr.attr,
    &is_empty_attr.attr,
    &size_attr.attr,
    &clear_attr.attr,
    NULL,
};

static const struct attribute_group kstack_attr_group = {
    .attrs = kstack_attrs,
};

int sysfs_interface_init()
{
    int ret;

    // /sys/kernel/kernel_stack
    kstack_kobj = kobject_create_and_add(SYSFS_DIR_NAME, kernel_kobj);
    if (!kstack_kobj) {
        return -ENOMEM;
    }

    ret = sysfs_create_group(kstack_kobj, &kstack_attr_group);
    if (ret) {
        kobject_put(kstack_kobj);
        return ret;
    }

    return 0;
}

void sysfs_interface_exit()
{
    if (kstack_kobj) {
        sysfs_remove_group(kstack_kobj, &kstack_attr_group);
        kobject_put(kstack_kobj);
    }
}
