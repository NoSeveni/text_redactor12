#pragma once
class TTextLink;//предварительное объ€вление класса
typedef TTextLink* PTTextLink;//—оздаЄт псевдоним PTTextLink дл€ указател€ на TTextLink

class TTextMem {
public:
    PTTextLink pFirst;  //”казатель на первое звено в пам€ти
    PTTextLink pLast;   //”казатель на последнее звено в пам€ти
    PTTextLink pFree;   //”казатель на первое свободное звено
};