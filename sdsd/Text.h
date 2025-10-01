#pragma once
#include <iostream>
#include <fstream>
#include <stack>// дл€ стеков навигации
#include <string>
#include "TextLink.h"
using namespace std;

class TText {
protected:
    PTTextLink pFirst;      // указатель на главный элемент (корень текстовой структуры)
    PTTextLink pCurrent;    // указатель на текущую строку(текуща€ позици€ в тексте)
    stack<PTTextLink> Path; // стек дл€ навигации по тексту(истори€ перемещений (дл€ GoPrevLink))
    stack<PTTextLink> St;   // стек дл€ итератора
    PTTextLink GetFirstAtom(PTTextLink pl);//находит первый элемент без подуровн€ (например, слово в строке)
    void PrintText(PTTextLink ptl, int level = 0); //выводит текст с отступами(дл€ иерархии)
    PTTextLink ReadText(std::ifstream& TxtFile);//загружает текст из файла в пам€ть

public:
    TText(PTTextLink pl = NULL);// создаЄт текст (можно передать существующий pFirst)
    ~TText(); // освобождает пам€ть

    // Ќавигаци€
    int GoFirstLink();// переход к началу текста
    int GoDownLink();// переход на подуровень (если есть)
    int GoNextLink();// переход к следующему элементу
    int GoPrevLink(); // возврат к предыдущей позиции (использует стек Path)

    // ƒоступ к тексту
    string GetLine(); // получить текущую строку
    void SetLine(string s);// изменить текущую строку

    // ¬ставка и удаление
    void InsDownLine(string s);// вставить строку как подуровень
    void InsDownSection(string s);// вставить раздел (подсписок)
    void InsNextLine(string s);// вставить строку на текущем уровне
    void InsNextSection(string s);// вставить раздел на текущем уровне
    void DelDownLine(); // удалить подуровень (одну строку)
    void DelDownSection();// удалить подуровень (весь раздел)
    void DelNextLine();// удалить следующую строку
    void DelNextSection();  // удалить следующий раздел

    // —борка мусора
    PTTextLink GetCurrentLink() const { return pCurrent; }//¬озвращает текущий элемент

    // »тератор (ѕозвол€ет последовательно обходить весь текст)
    int Reset();// сброс итератора (начало текста)
    int IsTextEnded() const;// проверка конца текста
    int GoNext();// переход к следующему элементу

    //  –абота с файлами
    void Read(const char* pFileName);// загрузить текст из файла
    void Write(const char* pFileName); // сохранить текст в файл

    // ѕечать
    void Print();

};