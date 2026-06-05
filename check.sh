#!/bin/bash

# Загрузить модуль
sudo insmod kernel_stack.ko

# Добавить элементы
echo 10 > /sys/kernel/kernel_stack/push
echo 20 > /sys/kernel/kernel_stack/push
echo 30 > /sys/kernel/kernel_stack/push

# Проверить размер
cat /sys/kernel/kernel_stack/size
echo "Вывод: 3"

# Получить вершину без удаления
cat /sys/kernel/kernel_stack/peek
echo "Вывод: 30"

# Удалить и получить элемент
cat /sys/kernel/kernel_stack/pop
echo "Вывод: 30"

# Проверить новый размер
cat /sys/kernel/kernel_stack/size
echo "Вывод: 2"

# Проверить пустоту
cat /sys/kernel/kernel_stack/is_empty
echo "Вывод: 0"

# Очистить стек
echo 1 > /sys/kernel/kernel_stack/clear

# Проверить пустоту
cat /sys/kernel/kernel_stack/is_empty
echo "Вывод: 1"

# Выгрузить модуль
sudo rmmod kernel_stack
