#include "Text.h"
//Конструктор и деструктор
TText::TText(PTTextLink pl) : pFirst(pl), pCurrent(NULL) {}//Инициализирует pFirst переданным звеном (или NULL), pCurrent — пустой

TText::~TText() {
    // освобождение памяти будет выполнено системой управления памятью
}

PTTextLink TText::GetFirstAtom(PTTextLink pl) {//поиск первого атомарного элемента
    PTTextLink tmp = pl;
    while (!tmp->IsAtom()) {// Пока есть подуровень
        Path.push(tmp);// Сохраняем путь в стек
        tmp = tmp->pDown;// Спускаемся вниз
    }
    return tmp;
}

void TText::PrintText(PTTextLink ptl, int level) {//рекурсивная печать с отступами
    if (ptl == NULL) return;
    for (int i = 0; i < level; i++) std::cout << "  ";// Отступ
    std::cout << ptl->Str << std::endl;// Печать строки
    if (ptl->pDown != NULL) {
        PrintText(ptl->pDown, level + 1);// Рекурсия для подуровня
    }
    if (ptl->pNext != NULL) {
        PrintText(ptl->pNext, level); // Рекурсия для следующего элемента
    }
}


// Навигация
int TText::GoFirstLink() {//переход к началу текста
    if (pFirst == NULL) return 0;
    while (!Path.empty()) Path.pop();//Очистка стека
    pCurrent = GetFirstAtom(pFirst);// Поиск первого атомарного элемента
    return 1;
}

int TText::GoDownLink() {//переход на подуровень
    if (pCurrent == NULL || pCurrent->pDown == NULL) return 0;
    Path.push(pCurrent);// Сохраняем текущую позицию
    pCurrent = GetFirstAtom(pCurrent->pDown);// Переходим к первому элементу подуровня
    return 1;
}

int TText::GoNextLink() {//переход к следующему элементу
    if (pCurrent == NULL || pCurrent->pNext == NULL) return 0;
    pCurrent = pCurrent->pNext;
    return 1;
}

int TText::GoPrevLink() {//возврат к предыдущей позиции
    if (Path.empty()) return 0;
    pCurrent = Path.top();// Восстанавливаем позицию из стека
    Path.pop();
    return 1;
}

// Доступ к тексту
// Получение текущей строки
std::string TText::GetLine() {
    if (pCurrent == NULL) return "";// Если нет текущего элемента - вернуть пустую строку
    return std::string(pCurrent->Str);// Вернуть строку из текущего элемента
}
// Установка новой строки
void TText::SetLine(std::string s) {
    if (pCurrent != NULL) {
        // Копируем строку s в Str текущего элемента с защитой от переполнения
        strncpy_s(pCurrent->Str, TextLineLength, s.c_str(), _TRUNCATE);
    }
}

// Вставка элементов
//Вставка на подуровень:
// Вставка строки ПОД текущим элементом (как дочерний)
void TText::InsDownLine(std::string s) {
    if (pCurrent == NULL) return;
    PTTextLink pLink = new TTextLink(s.c_str());// Создаём новое звено
    pLink->pNext = pCurrent->pDown;// Старый подуровень становится "следующим"
    pCurrent->pDown = pLink; // Новый элемент - первый в подуровне
}
// Вставка раздела ПОД текущим элементом (заменяет весь подуровень)
void TText::InsDownSection(std::string s) {
    if (pCurrent == NULL) return;
    PTTextLink pLink = new TTextLink(s.c_str());
    pCurrent->pDown = pLink;// Просто заменяем pDown (старый подуровень теряется!)
}

//Вставка на текущем уровне:
// Вставка строки ПОСЛЕ текущего элемента
void TText::InsNextLine(std::string s) {
    if (pCurrent == NULL) return;
    PTTextLink pLink = new TTextLink(s.c_str());
    pLink->pNext = pCurrent->pNext;// Связываем новый элемент с остатком списка
    pCurrent->pNext = pLink;// Вставляем после текущего
}
// Вставка раздела ПОСЛЕ текущего элемента
void TText::InsNextSection(std::string s) {
    if (pCurrent == NULL) return;
    PTTextLink pLink = new TTextLink(s.c_str());
    pCurrent->pNext = pLink;// Просто вставляем (старый pNext теряется!)
}

//Удаление элементов
//Удаление на подуровне:
// Удаление первой строки ПОД текущим элементом
void TText::DelDownLine() {
    if (pCurrent == NULL || pCurrent->pDown == NULL) return;
    PTTextLink pLink = pCurrent->pDown;// Запоминаем удаляемый элемент
    pCurrent->pDown = pLink->pNext; // "Перепрыгиваем" через него
    delete pLink;// Освобождаем память
}
// Удаление ВСЕГО подуровня
void TText::DelDownSection() {
    if (pCurrent == NULL || pCurrent->pDown == NULL) return;
    PTTextLink pLink = pCurrent->pDown;
    pCurrent->pDown = NULL; // Просто обнуляем указатель
    delete pLink; // Удаляем весь подуровень (рекурсивно, если есть деструктор)
}
// Удаление на текущем уровне:
// Удаление строки ПОСЛЕ текущего элемента
void TText::DelNextLine() {
    if (pCurrent == NULL || pCurrent->pNext == NULL) return;
    PTTextLink pLink = pCurrent->pNext;
    pCurrent->pNext = pLink->pNext;// Пропускаем удаляемый элемент
    delete pLink;
}
// Удаление ВСЕГО раздела ПОСЛЕ текущего элемента
void TText::DelNextSection() {
    if (pCurrent == NULL || pCurrent->pNext == NULL) return;
    PTTextLink pLink = pCurrent->pNext;
    pCurrent->pNext = NULL;// Обнуляем связь
    delete pLink;// Удаляем весь раздел
}

// Инициализация итератора
int TText::Reset() {
    while (!St.empty()) St.pop();// Очищаем стек
    pCurrent = pFirst;// Устанавливаем текущий элемент на начало текста
    if (pCurrent != NULL)// Если текст не пустой
    {
        St.push(pCurrent);  // Помещаем текущий элемент в стек
        if (pCurrent->pNext != NULL)
        {
            St.push(pCurrent->pNext);// Добавляем следующий элемент того же уровня
        }
        if (pCurrent->pDown != NULL)
        {
            St.push(pCurrent->pDown);// Добавляем первый элемент подуровня
        }

    }
    return IsTextEnded();// Возвращаем состояние (1 - конец, 0 - есть элементы)

}
//Проверка завершения
int TText::IsTextEnded() const {
    return St.empty();// 1 - если стек пуст (обход закончен), 0 - если есть элементы
}
// Переход к следующему элементу в глубину (pre-order traversal)
int TText::GoNext() {
    if (St.empty()) {
        pCurrent = nullptr;  // Стек пуст - конец текста
        return 0;
    }

    // Извлекаем текущий элемент из стека
    pCurrent = St.top();
    St.pop();

    // Сначала добавляем следующий элемент того же уровня (если есть)
    if (pCurrent->pNext != nullptr) {
        St.push(pCurrent->pNext);
    }

    // Затем добавляем первый элемент подуровня (если есть)
    if (pCurrent->pDown != nullptr) {
        St.push(pCurrent->pDown);
    }

    return 1;  // Успешный переход
}

// Работа с файлами

//Загрузка из файла
void TText::Read(const char* pFileName) {
    std::ifstream TxtFile(pFileName);// Открываем файл для чтения
    if (!TxtFile) {// Проверка успешности открытия
        std::cerr << "Не удалось открыть файл " << pFileName << std::endl;
        return;
    }
    pFirst = ReadText(TxtFile); // Рекурсивное чтение содержимого
    TxtFile.close();// Закрываем файл
}

void TText::Write(const char* pFileName) {// сохранение в файл
    std::ofstream TxtFile(pFileName);
    if (!TxtFile) {
        std::cerr << "Не удалось создать файл " << pFileName << std::endl;
        return;
    }

    std::stack<std::pair<PTTextLink, int>> st;
    std::stack<int> levelsToClose;  // Для отслеживания уровней, которые нужно закрыть

    if (pFirst) {
        st.push(std::make_pair(pFirst, 0));
    }

    while (!st.empty()) {
        auto current = st.top();
        st.pop();
        PTTextLink pLink = current.first;
        int level = current.second;

        // Закрываем предыдущие уровни, если нужно
        while (!levelsToClose.empty() && levelsToClose.top() >= level) {
            int closeLevel = levelsToClose.top();
            levelsToClose.pop();
            for (int i = 0; i < closeLevel; i++) TxtFile << "  ";//два пробела - значит на уровне ниже
            TxtFile << "}" << std::endl;
        }

        if (!pLink) continue;  // Маркер для закрытия уровня

        // Отступ для текущего уровня
        for (int i = 0; i < level; i++) TxtFile << "  ";
        TxtFile << pLink->Str << std::endl;

        if (pLink->pDown) {
            // Открываем новый подуровень
            for (int i = 0; i < level; i++) TxtFile << "  ";
            TxtFile << "{" << std::endl;

            // Сначала следующий элемент, потом подуровень (чтоб обработать в правильном порядке)
            st.push(std::make_pair(pLink->pNext, level));
            st.push(std::make_pair(pLink->pDown, level + 1));
            levelsToClose.push(level);  // Запомним, что этот уровень нужно закрыть
        }
        else {
            // Пустой подуровень
            for (int i = 0; i < level; i++) TxtFile << "  ";
            TxtFile << "{" << std::endl;
            for (int i = 0; i < level; i++) TxtFile << "  ";
            TxtFile << "}" << std::endl;

            // Следующий элемент
            if (pLink->pNext) {
                st.push(std::make_pair(pLink->pNext, level));
            }
        }
    }

    // Закрываем все оставшиеся уровни
    while (!levelsToClose.empty()) {
        int closeLevel = levelsToClose.top();
        levelsToClose.pop();
        for (int i = 0; i < closeLevel; i++) TxtFile << "  ";
        TxtFile << "}" << std::endl;
    }

    TxtFile.close();
}

PTTextLink TText::ReadText(std::ifstream& TxtFile) {// Загрузка иерархического текста из файла
    PTTextLink pHead = nullptr;
    PTTextLink pTail = nullptr;
    PTTextLink pCurrent = nullptr;

    std::string line;
    std::stack<PTTextLink> parentStack;  // Стек для отслеживания родительских элементов

    while (getline(TxtFile, line)) {
        // Удаляем начальные пробелы
        size_t firstChar = line.find_first_not_of(" \t");
        if (firstChar == std::string::npos) continue;  // Пропускаем пустые строки

        std::string content = line.substr(firstChar);
        int level = int(firstChar / 2);  // Определяем уровень вложенности по отступам

        if (content == "{") {
            // Начало подуровня - следующий элемент будет дочерним
            continue;
        }
        else if (content == "}") {
            // Конец подуровня - возвращаемся на уровень выше
            if (!parentStack.empty()) {
                parentStack.pop();
            }
            continue;
        }
        else {
            // Это обычный текстовый элемент
            PTTextLink pNewLink = new TTextLink(content.c_str());

            if (level == 0) {
                // Элемент верхнего уровня
                if (pHead == nullptr) {
                    pHead = pTail = pNewLink;
                }
                else {
                    pTail->pNext = pNewLink;
                    pTail = pNewLink;
                }
                pCurrent = pNewLink;
            }
            else {
                // Элемент подуровня
                if (!parentStack.empty()) {
                    PTTextLink parent = parentStack.top();
                    if (parent->pDown == nullptr) {
                        parent->pDown = pNewLink;
                    }
                    else {
                        // Ищем последний элемент в подуровне
                        PTTextLink lastInDown = parent->pDown;
                        while (lastInDown->pNext != nullptr) {
                            lastInDown = lastInDown->pNext;
                        }
                        lastInDown->pNext = pNewLink;
                    }
                }
                pCurrent = pNewLink;
            }

            // Проверяем следующую строку на наличие подуровня
            std::streampos oldPos = TxtFile.tellg();
            if (getline(TxtFile, line)) {
                size_t nextFirstChar = line.find_first_not_of(" \t");
                if (nextFirstChar != std::string::npos) {
                    std::string nextContent = line.substr(nextFirstChar);
                    if (nextContent == "{") {
                        // У этого элемента есть подуровень
                        parentStack.push(pCurrent);
                        TxtFile.seekg(oldPos);  // Возвращаемся, чтобы обработать '{' в следующей итерации
                    }
                    else {
                        // Нет подуровня - возвращаем позицию
                        TxtFile.seekg(oldPos);
                    }
                }
                else {
                    TxtFile.seekg(oldPos);
                }
            }
        }
    }

    return pHead;
}

// Печать
void TText::Print() {
    PrintText(pFirst);// Вызываем рекурсивную функцию печати
}

