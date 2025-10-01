#include "TextLink.h"
//итератор для корректной работы с файлами
class TTextIO : public TTextLink
{
private:
    PTTextLink pCurrent; // Текущий элемент
    std::stack<std::pair<PTTextLink, int>> st;// Стек для обхода (элемент + уровень вложенности)

public:
    TTextIO(PTTextLink pFirst) : pCurrent(pFirst) {
        if (pCurrent && pCurrent->pDown) {
            st.push(std::make_pair(pCurrent->pNext, 0)); // Сохраняем следующий элемент текущего уровня
            st.push(std::make_pair(pCurrent->pDown, 1)); // Переходим на подуровень
        }
    }

    PTTextLink operator*() const {//Оператор разыменования
        return pCurrent;
    }

    TTextIO& operator++() {
        if (st.empty()) {
            pCurrent = nullptr;// Конец обхода
            return *this;
        }

        auto next = st.top();
        st.pop();
        pCurrent = next.first;

        if (pCurrent) {
            // Если есть подуровень, добавляем его в стек
            if (pCurrent->pDown) {
                st.push(std::make_pair(pCurrent->pNext, next.second)); // Сохраняем следующий элемент
                st.push(std::make_pair(pCurrent->pDown, next.second + 1)); // Добавляем подуровень
            }
            // Если нет подуровня, но есть следующий элемент на том же уровне
            else if (pCurrent->pNext) {
                st.push(std::make_pair(pCurrent->pNext, next.second));
            }
        }

        return *this;
    }
    //Алгоритм обхода :
   // Извлекает элемент из стека
        //Если у элемента есть потомки :
              //Сохраняет соседа(pNext)
              // Добавляет первого потомка(pDown)
        //Если потомков нет - переходит к следующему элементу уровня

    bool operator!=(const TTextIO& other) const {
        return pCurrent != other.pCurrent;// Сравнение по текущему элементу
    }
};