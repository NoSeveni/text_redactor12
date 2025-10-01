#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include "Text.h"

using namespace std;

int main() {

    setlocale(LC_ALL, "Rus");
    TTextLink::InitMemSystem(100);
    TText text;

    int key;
    string newText;
    string filename;
    text.Read("textnew.txt");
    text.GoFirstLink();

    do {

        cout << endl;

        cout << "--- МЕНЮ РЕДАКТОРА ---" << endl;
        cout << "1. Просмотреть текст" << endl;
        cout << "2. Загрузить текст из файла" << endl;
        cout << "3. Сохранить текст в файл" << endl;
        cout << "4. Навигация" << endl;
        cout << "5. Редактирование" << endl;
        cout << "6. Добавление элементов" << endl;
        cout << "7. Удаление элементов" << endl;
        cout << "8. Состояние памяти" << endl;
        cout << "9. Сборка мусора" << endl;
        cout << "0. Выход из меню" << endl;

        cin >> key;

        switch (key) {
        case 1:
            cout << endl;
            cout << "--- ТЕКСТ ---" << endl;
            text.Print();
            cout << endl;
            cout << "Текущая строка: " << text.GetLine() << endl;
            break;
        case 2:
            cout << "Введите имя файла: ";
            cin >> filename;
            text.Read(filename.c_str());
            cout << " Текст загружен в память" << endl;
            break;
        case 3:
            cout << "Введите имя файла: ";
            cin >> filename;
            text.Write(filename.c_str());
            cout << "Текст сохранен в файл" << endl;
            break;

        case 4:  // Навигация
            int key_4;
            do
            {
                cout << endl;
                cout << "--- НАВИГАЦИЯ ---" << endl;
                string currentLine = text.GetLine();
                if (currentLine.empty()) {
                    cout << "Нет текста" << endl;
                }
                else
                {
                    cout << "Тукущая позиция: " << currentLine << endl;
                    PTTextLink current = text.GetCurrentLink();
                    if (current && current->HasDown()) {
                        cout << "Строка имеет подуровень " << endl;
                    }
                    else {
                        cout << "Строка не имеет подуровень" << endl;
                    }
                }
                cout << endl;
                cout << "--- МЕНЮ УПРАВЛЕНИЯ ---" << endl;
                cout << "1. Перейти к первой строке" << endl;
                cout << "2. Перейти в подуровень" << endl;
                cout << "3. Перейти к следующей строке" << endl;
                cout << "4. Вернуться на уровень выше" << endl;
                cout << "0. Выход из меню" << endl;
                cin >> key_4;

                switch (key_4) {
                case 1:
                    text.GoFirstLink();
                    break;
                case 2:
                    if (text.GetCurrentLink() && text.GetCurrentLink()->HasDown()) {
                        text.GoDownLink();
                    }
                    else {
                        cout << "Внимание: текущая строка не имеет подуровень" << endl;
                    }
                    break;
                case 3:
                    if (!text.GoNextLink())
                        cout << "Это последняя строка на уровне" << endl;
                    break;
                case 4:
                    if (!text.GoPrevLink())
                        cout << "Положение на начальном уровне" << endl;
                    break;
                }

            } while (key_4 != 0);


            break;
        case 5:      // Редактирование
            cout << endl;
            cout << "Текущая строка: " << text.GetLine() << endl;
            cout << "Введите новый текст: ";
            cin.ignore();
            getline(cin, newText);
            text.SetLine(newText);
            cout << "Текст исправлен" << endl;
            break;
        case 6:       // Добавление 
            int key_6;

            cout << "--- ДОБАВЛЕНИЕ ---" << endl;
            cout << "1. Добавить строку в текущий уровень" << endl;
            cout << "2. Добавить строку в подуровень" << endl;
            cout << "0. Выход из меню" << endl;

            cin >> key_6;
            if (key_6 == 0) break;
            cin.ignore();
            cout << "Введите текст: ";
            getline(cin, newText);

            switch (key_6) {
            case 1:
                text.InsNextLine(newText);
                break;
            case 2:
                text.InsDownLine(newText);
                break;
            }
            cout << "Текст добавлен" << endl;

            break;
        case 7:   // Удаление

            int key_7;

            cout << "Текущая строка: " << text.GetLine() << endl;

            cout << endl;
            cout << "--- УДАЛЕНИЕ ---" << endl;
            cout << "1. Удалить следующую строку" << endl;
            cout << "2. Удалить строку в подуровне" << endl;
            cout << "0. Выход из меню" << endl;

            cin >> key_7;
            if (key_7 == 0) break;
            switch (key_7) {
            case 1:
                text.DelNextLine();
                break;
            case 2:
                text.DelDownLine();
                break;
            }
            cout << "Удаление выполнено" << endl;
            break;
        case 8:
            TTextLink::PrintMemoryInfo();//полная информация о памяти!
            break;
        case 9:
            //TTextLink::PrintMemoryUseInfo();   // начальное состояние до зачистки
            //TTextLink::GarbageCollect_1(text); // помечаем &&& где используются строки
            //TTextLink::PrintMemoryUseInfo();   // выдача используемой памяти с метками &&&
            //TTextLink::GarbageCollect_2(text); // удаляем блоки бзе метки (метрвые блоки)
            //TTextLink::PrintMemoryUseInfo();   // снова печатаем освобожденную память
            TTextLink::PrintMemoryInfo();
            TTextLink::GarbageCollect_1(text);
            TTextLink::PrintMemoryInfo();
            TTextLink::GarbageCollect_2(text);
            TTextLink::PrintMemoryInfo();
            cout << "Удаление мусора" << endl;
            break;
        case 0:
            cout << "Выход из меню" << endl;
            break;
        default:
            cout << "Ошибка выбора" << endl;
        }
    } while (key != 0);


    return 0;
}