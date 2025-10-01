#pragma once
#include <iostream>
#include <cstring>
#include "TextMem.h"
#include "Text.h"

class TText;//предварительно объявление класса 

const int TextLineLength = 256;//максимальная длина строки
typedef char TStr[TextLineLength];//синоним для char[256] (фиксированный буфер под строку)


// объявление класса TTextLink
class TTextLink;
typedef TTextLink* PTTextLink;//указатель на TTextLink

class TTextLink {
public:
    TStr Str;// строка текста, хранит текст(макс 255+ \0)
    PTTextLink pNext;// указатель на следующий элемент того же уровня
    PTTextLink pDown;// указатель на подуровень
    static TTextMem MemHeader;// заголовок памяти
    bool Marked;//флажок для сборки мусора
    int level;// уровень вложенности (0 — корень, 1 — подуровень и т. д.)
    static const int LINE_LENGTH = 256;  // Максимальная длина строки (255 символов + \0)

    static void InitMemSystem(int size = 1000);//выделяет пул памяти (по умолчанию 1000 блоков)
    static void PrintMemoryInfo();//вывод блоков памяти
    static void PrintMemoryUseInfo();//вывод занятых блоков
    void* operator new(size_t size);//кастомное управление памятью (через MemHeader) (перезагрузка new)
    void operator delete(void* pM); //кастомное управление памятью(через MemHeader) (перезагрука delete)
    TTextLink(const char* s = NULL, PTTextLink pn = NULL, PTTextLink pd = NULL, int lvl = 0);//конструктор, s - строка, pn - следующий элемент, pd - подуровень
    ~TTextLink() {}//пустой деструктор(память освобождается через operator delete)
    int IsAtom() { return pDown == NULL; }// проверка на "атомарность" (нет подуровня)
    PTTextLink GetNext() { return pNext; }// получить pNext
    PTTextLink GetDown() { return pDown; } // получить pDown
    bool HasDown() const { return pDown != NULL; }// есть ли подуровень?
    void Mark(); // пометить элемент как используемый
    static void GarbageCollect_1(TText& txt);  // помеченные элементы 
    static void GarbageCollect_2(TText& txt);  // очистить помеченных элементов
    static TTextMem& GetMemHeader() { return MemHeader; } // доступ к менеджеру памяти
    //// Получить уровень
    int GetLevel() const { return level; }
    // Установить уровень
    void SetLevel(int lvl) { level = lvl; }
    // TText дружественный класс
    friend class TText;
};

