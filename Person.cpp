#include "Person.h"
#include <iostream>

/*конструктор по умолчанию - инициализирует ФИО пустой строкой*/
Person::Person() : fio("") {
    std::cout << "[Person] Конструктор по умолчанию вызван.\n";
}

/*конструктор с параметром - используется при создании объекта с заданным ФИО*/
Person::Person(const std::string& fio_) : fio(fio_) {
    std::cout << "[Person] Конструктор с параметром вызван для: " << fio << "\n";
}

/*конструктор копирования - создаёт новый объект person как копию существующего*/
Person::Person(const Person& other) : fio(other.fio) {
    std::cout << "[Person] Конструктор копирования вызван для: " << fio << "\n";
}

/*деструктор - вызывается при уничтожении объекта*/
Person::~Person() {
    std::cout << "[Person] Деструктор вызван для: " << fio << "\n";
}

// установка ФИО
void Person::setFIO(const std::string& fio_) {
    fio = fio_;
}

// получение ФИО
std::string Person::getFIO() const {
    return fio;
}

/*вывод информации о человеке в поток - используется для печати данных в консоль или файл*/
void Person::printInfo(std::ostream& os) const {
    os << fio;
}
