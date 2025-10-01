#include <string>
#include <vector>
#include <io.h>
#include <fcntl.h>
#include <locale>
#include "TextLink.h"
using namespace std;

TTextMem TTextLink::MemHeader;//Инициализация статического поля MemHeader

void TTextLink::InitMemSystem(int size) {//инициализация памяти
    MemHeader.pFirst = (PTTextLink) new char[size * sizeof(TTextLink)];// выделяем память
    MemHeader.pFree = MemHeader.pFirst;// свободные блоки начинаются с первого
    MemHeader.pLast = MemHeader.pFirst + size - 1; // конец выделенной области
    PTTextLink pLink = MemHeader.pFirst;
    for (int i = 0; i < size - 1; i++, pLink++) {
        pLink->pNext = pLink + 1;// связываем блоки в список
    }
    pLink->pNext = NULL;// последний блок указывает на NULL
}

void TTextLink::PrintMemoryUseInfo() {
    string S;
    cout << "\n===== ИНФОРМАЦИЯ О ПАМЯТИ =====\n";

    // 1. Вывод информации о занятых блоках
   // cout << "\nЗАНЯТЫЕ БЛОКИ:\n";
    int usedCount = 0;

    // Проходим по всей выделенной памяти
    for (PTTextLink p = MemHeader.pFirst; p <= MemHeader.pLast; ++p)
    {
        // Проверяем, не находится ли блок в списке свободных
        bool isUsed = true;
        PTTextLink tmp = MemHeader.pFree;
        while (tmp != nullptr) {
            if (tmp == p) {
                isUsed = false;
                break;
            }
            tmp = tmp->pNext;
        }

        if (isUsed)
        {
            if (usedCount < 10)
            {
                cout << "  Блок #" << usedCount++
                    << "  Адрес: " << static_cast<void*>(p)
                    << " Содержимое: ";
            }
            else
            {
                cout << "  Блок #" << usedCount++
                    << " Адрес: " << static_cast<void*>(p)
                    << " Содержимое: ";
            }


            // Простой вывод содержимого
            S = p->Str;
            if (S[0] == '\0') {
                cout << "[пусто]";
            }
            else {
                cout << S;
            }
            cout << endl;
        }
    }
}

void TTextLink::PrintMemoryInfo() {
    string S;
    cout << "\n===== ИНФОРМАЦИЯ О ПАМЯТИ =====\n";

    // 1. Вывод информации о занятых блоках
   // cout << "\nЗАНЯТЫЕ БЛОКИ:\n";
    int usedCount = 0;

    // Проходим по всей выделенной памяти
    for (PTTextLink p = MemHeader.pFirst; p <= MemHeader.pLast; ++p)
    {
        // Проверяем, не находится ли блок в списке свободных
        bool isUsed = true;
        PTTextLink tmp = MemHeader.pFree;
        while (tmp != nullptr) {
            if (tmp == p) {
                isUsed = false;
                break;
            }
            tmp = tmp->pNext;
        }

        if (isUsed)
        {
            if (usedCount < 10)
            {
                cout << "  Блок #" << usedCount++
                    << "  Адрес: " << static_cast<void*>(p)
                    << " Содержимое: ";
            }
            else
            {
                cout << "  Блок #" << usedCount++
                    << " Адрес: " << static_cast<void*>(p)
                    << " Содержимое: ";
            }


            // Простой вывод содержимого
            S = p->Str;
            if (S[0] == '\0') {
                cout << "[пусто]";
            }
            else {
                cout << S;
            }
            cout << endl;
        }
    }
    // 2. Вывод информации о свободных блоках
   // cout << "\nСВОБОДНЫЕ БЛОКИ:\n";
    int freeCount = usedCount;
    PTTextLink pFree = MemHeader.pFree;

    while (pFree != nullptr)
    {
        if (freeCount < 10)
        {
            cout << "  Блок #" << freeCount++
                << "  Адрес: " << static_cast<void*>(pFree)
                << " Следующий: " << static_cast<void*>(pFree->pNext)
                << " Содержимое: ";

        }
        else
        {
            cout << "  Блок #" << freeCount++
                << " Адрес: " << static_cast<void*>(pFree)
                << " Следующий: " << static_cast<void*>(pFree->pNext)
                << " Содержимое: ";
        }

        cout << "[пусто]";
        // Простой вывод содержимого как char*
//        S = pFree->Str;
//            if (S[0] == '\0') 
//            {
//                cout << "[пусто]";
//            }
//            else {
//                cout << S.substr(0, 10) << "...";
//            }
        cout << endl;
        pFree = pFree->pNext;
    }

    // 3. Общая статистика
//    cout << "\nОБЩАЯ СТАТИСТИКА:\n";
//    cout << "  Всего блоков: " << (MemHeader.pLast - MemHeader.pFirst + 1) << "\n";
//    cout << "  Занято блоков: " << usedCount << "\n";
//    cout << "  Свободно блоков: " << freeCount << "\n";
//    cout << "==================================\n\n";
}

void* TTextLink::operator new(size_t size) //Берет первый свободный блок из MemHeader.pFree
{//Перемещает pFree на следующий свободный блок (pLink->pNext)
    PTTextLink pLink = MemHeader.pFree;
    if (MemHeader.pFree != NULL) {
        MemHeader.pFree = pLink->pNext;
    }
    return pLink;//Возвращает адрес выделенного блока
}

void TTextLink::operator delete(void* pM) {
    PTTextLink pLink = (PTTextLink)pM;//Получает указатель pM на освобождаемый блок
    pLink->pNext = MemHeader.pFree;//Вставляет его в начало списка свободных (pFree)
    MemHeader.pFree = pLink;
}

TTextLink::TTextLink(const char* s, PTTextLink pn, PTTextLink pd, int lvl) {//Инициализирует строку (Str), указатели (pNext, pDown), флаг Marked
    if (s != NULL)
        strcpy_s(Str, s);// копируем строку
    else
        Str[0] = '\0';// или пустая строка

    pNext = pn;// следующий элемент
    pDown = pd;// подуровень
    Marked = false;
    level = lvl;
}

void TTextLink::Mark() {
    if (this == NULL || this->Marked)
        return;

    this->Marked = true;// помечаем текущий блок

    if (pDown != NULL)
        pDown->Mark();// рекурсивно помечаем подуровень

    if (pNext != NULL)
        pNext->Mark();// рекурсивно помечаем следующий блок
}

// В начале класса TTextLink нужно убедиться, что PTTextLink объявлен как:
// typedef TTextLink* PTTextLink;

void TTextLink::GarbageCollect_1(TText& txt) {
    // 1. Помечаем используемые строки в тексте
    for (txt.Reset(); !txt.IsTextEnded(); txt.GoNext()) {
        string st = txt.GetLine();
        if (st.find("&&&") != 0) {
            txt.SetLine("&&&" + st);
        }
    }
    //2. Помечаем свободные блоки в списке свободных
    PTTextLink pLink = MemHeader.pFree;
    while (pLink != nullptr) {
        if (strncmp(pLink->Str, "&&&", 3) != 0) {
            string markedStr = "&&&" + string(pLink->Str);
            strncpy_s(pLink->Str, LINE_LENGTH, markedStr.c_str(), _TRUNCATE);
        }
        pLink = pLink->pNext;
    }
}


void TTextLink::GarbageCollect_2(TText& txt) {
    // 3. Собираем все блоки памяти для проверки
    vector<PTTextLink> allBlocks;
    allBlocks.reserve(MemHeader.pLast - MemHeader.pFirst + 1); // Оптимизация памяти

    for (PTTextLink p = MemHeader.pFirst; p <= MemHeader.pLast; ++p) {
        allBlocks.push_back(p);
    }

    // 4. Очищаем непомеченные блоки
    for (PTTextLink p : allBlocks) {
        if (strncmp(p->Str, "&&&", 3) == 0) {
            // Убираем маркер
            const char* originalStr = p->Str + 3;
            strncpy_s(p->Str, LINE_LENGTH, originalStr, _TRUNCATE);
        }
        else {
            // Добавляем в список свободных
            p->pNext = MemHeader.pFree;
            MemHeader.pFree = p;

            // Очищаем содержимое
            memset(p->Str, 0, LINE_LENGTH);
        }
    }

    // 5. Снимаем маркеры с используемых строк в тексте
    for (txt.Reset(); !txt.IsTextEnded(); txt.GoNext()) {
        string st = txt.GetLine();
        if (st.find("&&&") == 0) {
            txt.SetLine(st.substr(3));
        }
    }
}
