#pragma once
#include <string>

struct Node
{
    int value;
    Node *next;
};

// Создать пустое множество
Node *F1();

// Проверка на пустоту
bool F2(Node *start);

// Проверка вхождения элемента
bool F3(Node *start, int num);

// Добавление элемента (возвращает новый корень)
Node *F4(Node *start, int num);

// Создание множества из length случайных элементов в диапазоне [min, max]
Node *F5(int length, int min, int max);

// Мощность множества
int F6(Node *start);

// Вывод множества в строку
std::string F7(const Node *start, char del);

// Очистка множества
void F8(Node *start);

// Проверка на подмножество
bool F9(Node *subset, Node *set);

// Проверка на равенство
bool F10(Node *set1, Node *set2);

// Объединение
Node *F11(Node *set1, Node *set2);

// Пересечение
Node *F12(Node *set1, Node *set2);

// Разность
Node *F13(Node *set1, Node *set2);

// Симметрическая разность
Node *F14(Node *set1, Node *set2);
