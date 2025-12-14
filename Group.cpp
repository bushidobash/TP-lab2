#include "Group.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>

/*Конструктор по умолчанию. Создаёт пустую группу без предметов и студентов*/
Group::Group()
    : groupNumber(0),
      subjects(nullptr),
      subjectCount(0),
      students(nullptr),
      studentCount(0)
{
    std::cout << "[Group] Конструктор по умолчанию вызван.\n";
}

/*Конструктор с параметрами. Принимает номер группы и список предметов*/

Group::Group(int groupNumber_, int subjectCount_, const std::string* subjectsArr)
    : groupNumber(groupNumber_),
      subjects(nullptr),
      subjectCount(0),
      students(nullptr),
      studentCount(0)
{
    std::cout << "[Group] Конструктор с параметрами вызван для группы "
              << groupNumber << "\n";

    // Если предметы есть — копируем их
    if (subjectCount_ > 0) {
        subjects = new std::string[subjectCount_];
        for (int i = 0; i < subjectCount_; ++i)
            subjects[i] = subjectsArr[i];
        subjectCount = subjectCount_;
    }
}

/*Конструктор копирования. Делает глубокую копию группы, предметов и студентов*/
Group::Group(const Group& other)
    : groupNumber(other.groupNumber),
      subjects(nullptr),
      subjectCount(0),
      students(nullptr),
      studentCount(0)
{
    std::cout << "[Group] Конструктор копирования вызван для группы "
              << groupNumber << "\n";

    // Копируем предметы
    if (other.subjectCount > 0) {
        subjects = new std::string[other.subjectCount];
        subjectCount = other.subjectCount;
        for (int i = 0; i < subjectCount; ++i)
            subjects[i] = other.subjects[i];
    }

    // Копируем студентов (каждого отдельно)
    if (other.studentCount > 0) {
        students = new Student*[other.studentCount];
        studentCount = other.studentCount;
        for (int i = 0; i < studentCount; ++i) {
            students[i] = new Student(*other.students[i]);
        }
    }
}

/*Деструктор. Освобождает память*/
Group::~Group() {
    std::cout << "[Group] Деструктор вызван для группы "
              << groupNumber << "\n";

    // Удаляем каждого студента
    for (int i = 0; i < studentCount; ++i)
        delete students[i];

    // Удаляем массивы
    delete[] students;
    delete[] subjects;
}

// Установка номера группы
void Group::setGroupNumber(int num) {
    groupNumber = num;
}

// Получение номера группы
int Group::getGroupNumber() const {
    return groupNumber;
}

// Установка списка предметов
void Group::setSubjects(int n, const std::string* arr) {
    // Сначала очищаем старые данные
    delete[] subjects;
    subjects = nullptr;
    subjectCount = 0;

    // Копируем новые предметы
    if (n > 0) {
        subjects = new std::string[n];
        for (int i = 0; i < n; ++i)
            subjects[i] = arr[i];
        subjectCount = n;
    }
}

// Получение списка предметов (через параметры)
void Group::getSubjects(int& n, std::string*& arr) const {
    if (subjectCount == 0) {
        n = 0;
        arr = nullptr;
        return;
    }

    arr = new std::string[subjectCount];
    for (int i = 0; i < subjectCount; ++i)
        arr[i] = subjects[i];
    n = subjectCount;
}

// Количество студентов в группе
int Group::getStudentCount() const {
    return studentCount;
}

// Средний балл по всей группе
double Group::getGroupAverage() const {
    if (studentCount == 0)
        return 0.0;

    double sum = 0;
    for (int i = 0; i < studentCount; ++i)
        sum += students[i]->getAverage();

    return sum / studentCount;
}

// Вставка студента в указанную позицию
void Group::addStudentAt(int pos, Student* s) {
    if (pos < 0 || pos > studentCount)
        throw std::out_of_range("Неверная позиция вставки студента.");

    // Создаём новый массив на 1 больше
    Student** newArr = new Student*[studentCount + 1];

    // Копируем студентов до позиции
    for (int i = 0; i < pos; ++i)
        newArr[i] = students[i];

    // Вставляем нового студента
    newArr[pos] = s;

    // Копируем остальных
    for (int i = pos; i < studentCount; ++i)
        newArr[i + 1] = students[i];

    // Обновляем массив
    delete[] students;
    students = newArr;
    ++studentCount;
}

// Добавление студента в конец
void Group::appendStudent(Student* s) {
    addStudentAt(studentCount, s);
}

// Удаление студента по индексу
Student* Group::removeStudentAt(int pos) {
    if (pos < 0 || pos >= studentCount)
        throw std::out_of_range("Неверная позиция удаления студента.");

    Student* removed = students[pos];

    // Если студент был один — просто очищаем массив
    if (studentCount == 1) {
        delete[] students;
        students = nullptr;
        studentCount = 0;
        return removed;
    }

    // Создаём новый массив на 1 меньше
    Student** newArr = new Student*[studentCount - 1];

    // Копируем всё кроме удаляемого
    for (int i = 0; i < pos; ++i)
        newArr[i] = students[i];
    for (int i = pos + 1; i < studentCount; ++i)
        newArr[i - 1] = students[i];

    delete[] students;
    students = newArr;
    --studentCount;

    return removed;
}

// Получение студента по индексу
Student* Group::getStudentAt(int pos) const {
    if (pos < 0 || pos >= studentCount)
        throw std::out_of_range("Неверная позиция доступа к студенту.");

    return students[pos];
}

// Редактирование данных студента
void Group::editStudentAt(int pos) {
    if (pos < 0 || pos >= studentCount)
        throw std::out_of_range("Неверная позиция для редактирования студента.");

    Student* s = students[pos];

    std::cout << "Редактирование студента #" << pos
              << " (текущее: " << s->getFIO() << ")\n";
    std::cout << "1) Изменить ФИО\n"
                 "2) Изменить оценки\n"
                 "3) Изменить отдельную оценку\n"
                 "0) Выход\n"
                 "Выберите действие: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Изменение ФИО
    if (choice == 1) {
        std::string newfio;
        std::cout << "Новое ФИО: ";
        std::getline(std::cin, newfio);
        s->setFIO(newfio);
    }
    // Полная замена оценок
    else if (choice == 2) {
        int n;
        std::cout << "Сколько оценок: ";
        while (!(std::cin >> n) || n < 0) {
            std::cout << "Введите неотрицательное целое: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        double* arr = nullptr;
        if (n > 0) {
            arr = new double[n];
            for (int i = 0; i < n; ++i) {
                std::cout << "Оценка #" << i + 1 << ": ";
                while (!(std::cin >> arr[i])) {
                    std::cout << "Ошибка ввода. Попробуйте снова: ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        s->setGrades(n, arr);
        delete[] arr;
    }
    // Изменение одной оценки
    else if (choice == 3) {
        int idx;
        double val;

        std::cout << "Индекс оценки (1.." << s->getGradeCount() << "): ";
        while (!(std::cin >> idx) || idx < 1 || idx > s->getGradeCount()) {
            std::cout << "Неверный индекс. Попробуйте снова: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Новое значение: ";
        while (!(std::cin >> val)) {
            std::cout << "Ошибка ввода. Попробуйте снова: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        s->setGradeAt(idx - 1, val);
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    else {
        std::cout << "Выход из редактирования.\n";
    }
}

// Краткий вывод информации о группе
void Group::printBrief(std::ostream& os) const {
    os << "Группа " << groupNumber
       << " | студентов: " << studentCount
       << " | ср=" << std::fixed << std::setprecision(2)
       << getGroupAverage() << "\n";
}

// Полный вывод информации о группе
void Group::printFull(std::ostream& os) const {
    os << "Группа " << groupNumber << ":\n";

    if (subjectCount > 0) {
        os << "  Предметы: ";
        for (int i = 0; i < subjectCount; ++i)
            os << subjects[i] << (i + 1 < subjectCount ? ", " : "");
        os << "\n";
    }

    os << "  Студенты (" << studentCount << "):\n";
    for (int i = 0; i < studentCount; ++i) {
        os << "   [" << i << "] " << *students[i] << "\n";
    }
}

// Вывод студентов со средним баллом выше заданного
void Group::listStudentsWithAvgGreater(double threshold, std::ostream& os) const {
    bool any = false;

    for (int i = 0; i < studentCount; ++i) {
        if (students[i]->getAverage() > threshold) {
            os << students[i]->getFIO()
               << " | группа " << groupNumber
               << " | ср=" << students[i]->getAverage() << "\n";
            any = true;
        }
    }

    if (!any)
        os << "В группе " << groupNumber
           << " нет студентов со средним баллом > "
           << threshold << "\n";
}
