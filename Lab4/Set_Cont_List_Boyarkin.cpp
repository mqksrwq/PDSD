#include <iostream>
#include <ctime>
#include <cstdlib>
#include "SetLab4_Boyarkin.h"

using namespace std;

void printSection(const string &title)
{
    cout << "\n========================================" << endl;
    cout << " " << title << endl;
    cout << "========================================" << endl;
}

int randomInRange(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "=== БОЯРКИН МАКСИМ - 24ВП1 - ВАРИАНТ 4  ===" << endl;

    printSection("1. Создание множества A");
    int sizeA = randomInRange(6, 9);
    Set setA(sizeA, 10, 99, 4);
    cout << "Множество A: " << setA.F7(', ') << endl;
    cout << "Мощность |A|: " << setA.F6() << endl;

    printSection("2. Создание множества B");
    int sizeB = randomInRange(6, 9);
    Set setB(sizeB, 10, 99, 7);
    cout << "Множество B: " << setB.F7(', ') << endl;
    cout << "Мощность |B|: " << setB.F6() << endl;

    printSection("3. Проверка на подмножество (F9)");
    cout << "A: " << setA.F7(', ') << " | Мощность |A|: " << setA.F6() << endl;
    cout << "B: " << setB.F7(', ') << " | Мощность |B|: " << setB.F6() << endl;
    cout << "B ⊆ A? " << (setA.F9(setB) ? "ДА" : "НЕТ") << endl;
    cout << "A ⊆ B? " << (setB.F9(setA) ? "ДА" : "НЕТ") << endl;
    cout << "A ⊆ A? " << (setA.F9(setA) ? "ДА" : "НЕТ") << endl;

    printSection("4. Объединение (F11)");
    Set unionSet = setA.F11(setB);
    cout << "A U B = " << unionSet.F7(', ') << endl;
    cout << "Мощность |A U B|: " << unionSet.F6() << endl;

    printSection("5. Пересечение (F12)");
    Set intersectionSet = setA.F12(setB);
    cout << "A ∩ B = " << intersectionSet.F7(', ') << endl;
    cout << "Мощность |A ∩ B|: " << intersectionSet.F6() << endl;

    printSection("6. Равенство множеств (F10)");
    cout << "A равно B? " << (setA.F10(setB) ? "ДА" : "НЕТ") << endl;
    cout << "A равно A? " << (setA.F9(setA) ? "ДА" : "НЕТ") << endl;

    printSection("7. Разность множеств (F13)");
    Set differenceSetAB = setA.F13(setB);
    cout << "A \\ B = " << differenceSetAB.F7(', ') << endl;
    cout << "Мощность |A \\ B|: " << differenceSetAB.F6() << endl;

    Set differenceSetBA = setB.F13(setA);
    cout << "B \\ A = " << differenceSetBA.F7(', ') << endl;
    cout << "Мощность |B \\ A|: " << differenceSetBA.F6() << endl;

    printSection("8. Симметрическая разность (F14)");
    Set symDiffSet = setA.F14(setB);
    cout << "A △ B = " << symDiffSet.F7(', ') << endl;
    cout << "Мощность |A △ B|: " << symDiffSet.F6() << endl;

    return 0;
}
