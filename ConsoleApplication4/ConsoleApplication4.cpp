#include <iostream> // Подключение ввод/вывод
#include <cstdlib> // для генерации случайных чисел,
#include <ctime> // для работы с временем и датой

#include <string>
#include <vector>
#include <map>
#include <set>

#include <random> // функцию std::shuffle для перемешивания элементов контейнера
#include <algorithm> // набор алгоритмов для работы с контейнерами, например, std::sort, std::reverse, std::min 
#include <thread>   // Позволяет работать с потоками, что используется для создания многопоточных для задержки в игре
#include <chrono> // инструменты для работы со временем и задержками

#include <fstream>
#include <sstream>
#include <cctype> // функции для проверки и преобразования символов
#include <iomanip>
using namespace std;


const string logo_tasks = "=== ЛАБОРАТОРНАЯ РАБОТА 4 ===\nЗадача 1. Умный анализатор успеваемости\nЗадача 2. Текст - шифровальщик\nЗадача 3. База данных студентов\nЗадача 4. Система управления библиотекой\nЗадача 5. Игра на память с динамическими структурами\n0. Выход\n\nВыберите задачу: ";
const string mes_after_task = "Задача завершена.\n1. Выполнить задачу еще раз\n2. Вернуться в главное меню\nВыберите действие: ";
const string mes_error_int = "Неверный ввод. Пожалуйста, введите целое число: ";
const string mes_error_float = "Неверный ввод. Пожалуйста, введите число: ";
int action;


const string alphabet_ru_small = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const string alphabet_ru_big = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const string alphabet_en_small = "abcdefghijklmnopqrstuvwxyz";
const string alphabet_en_big = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";


void clean_cin() {
    // Очистка флагов ошибок потока
    cin.clear();
    // суть этого блока в том, что идет проверка есть ли символы в буфере, и если
    // они есть, их удаляют
    if (cin.rdbuf()->in_avail() > 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void secure_cin_int(int* uk) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes_error_int;
        clean_cin();
    }
    clean_cin();
}
void secure_cin_float(float* uk) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes_error_float;
        clean_cin();
    }
    clean_cin();
}
bool repeat_task() {
    while (true) {
        cout << mes_after_task;
        secure_cin_int(&action);
        cout << endl;
        if (action == 1) {
            return true;
        }
        else if (action == 2) {
            return false;
        }
        else {
            cout << "Введите определенное действие!\n";
        }
    }
}




struct Student {
    string name;                    // Имя студента
    int age;                        // Возраст
    float mid_score;                // Средний балл
    map<string, vector<int>> subjects;  // ✅ ИЗМЕНЕНО: map<предмет, оценки>


    // Конструктор по умолчанию
    Student() : name(""), age(0), mid_score(0.0f) {}

    // НОВЫЙ МЕТОД: обновление средней оценки
    void updateAverageScore() {
        if (subjects.empty()) {
            mid_score = 0.0f;
            return;
        }

        float totalSum = 0.0f;
        int totalGrades = 0;

        // Суммируем ВСЕ оценки по ВСЕМ предметам
        for (const auto& subject : subjects) {
            for (float grade : subject.second) {
                totalSum += grade;
                totalGrades++;
            }
        }

        // Общий средний балл
        if (totalGrades > 0) {
            mid_score = totalSum / totalGrades;
        }
        else {
            mid_score = 0.0f;
        }
    }

    // НОВЫЙ МЕТОД: проверка существования предмета
    bool hasSubject(const string& subjectName) const {
        // Ищем предмет в map
        auto it = subjects.find(subjectName);
        return !(it == subjects.end());
    }
};
class DataBase {
private:
    vector<Student> data;  // Приватное хранилище студентов
    vector<string> subjects;

    bool check_student(int studentIndex) {
        // Проверка валидности индекса
        if (studentIndex > data.size() || studentIndex <= 0) {
            cout << "⚠️ Студент #" << studentIndex << " не существует!" << endl;
            return false;
        }
        return true;
    };

    bool nameCorrect(const string& str) {
        for (char c : str) {
            if (alphabet_ru_small.find(c) == string::npos && alphabet_ru_big.find(c) == string::npos && c != ' ') {
                return false;
            }
        }
        return true;
    }

    // НОВЫЙ метод: проверка предмета в ОБЩИХ предметах
    bool hasCommonSubject(const string& subjectName) const {
        // Ищем в векторе общих предметов
        for (const string& subject : subjects) {
            if (subject == subjectName) {
                return true;
            }
        }
        return false;
    }

    string removeExtraSpaces(const string& input) {
        string result;
        bool inWord = false;
        for (char c : input) {
            if (c != ' ') {
                if (inWord) {
                    result += c;
                }
                else {
                    if (!result.empty()) result += ' ';
                    result += c;
                    inWord = true;
                }
            }
            else {
                inWord = false;
            }
        }
        return result;
    }
    // for task1
    int countChars(const string& str) {
        int count = 0;

        for (unsigned char c : str) {
            if ((c & 0xC0) != 0x80) count++;
        }
        return count;
    }

    string floatToString(float value) {
        stringstream ss;
        int precision = 2;

        ss << fixed << setprecision(precision) << value;
        return ss.str();
    }
public:
    // ОБНОВЛЁННЫЙ метод: новый студент ПОЛУЧАЕТ ВСЕ общие предметы!
    void addStudent(const string& name, int age) {
        string nameClear = removeExtraSpaces(name);
        if (nameClear.empty()) {
            cout << "⚠️ Имя не может быть пустым!\n";
            return;
        }
        if (!nameCorrect(nameClear)) {
            cout << "⚠️ Имя должно содержать только русские буквы!\n";
            return;
        }
        if (age <= 0) {
            cout << "⚠️ Возраст не может быть меньше нуля!\n";
            return;
        }

        // Создаём нового студента
        Student newStudent;
        newStudent.name = nameClear;
        newStudent.age = age;

        // КОПИРУЕМ ВСЕ общие предметы новому студенту
        for (const string& subjectName : subjects) {
            newStudent.subjects[subjectName] = {};  // Пустой vector оценок
        }

        data.push_back(newStudent);
        cout << "Студент '" << nameClear << "' добавлен!" << endl;
    }

    // ПУБЛИЧНЫЙ метод: добавляет предмет ВСЕМ студентам
    void addSubjectToAllStudents(const string& subjectName) {
        if (subjectName.empty()) {
            cout << "⚠️ Предмет не может быть пустым!\n";
            return;
        }
        if (hasCommonSubject(subjectName)) {
            cout << "⚠️ Такой предмет уже существует!" << endl;
            return;
        }
        if (!nameCorrect(subjectName)) {
            cout << "⚠️ Предмет должно содержать только русские буквы!\n";
            return;
        }
        // 1. Добавляем в общий список предметов
        subjects.push_back(subjectName);

        // 2. Добавляем пустой vector оценок ВСЕМ студентам
        int e = 0;
        for (Student& student : data) {
            if (student.hasSubject(subjectName)) {
                cout << "⚠️ У студента '" << student.name << "' уже имеется этот предмет!" << endl;
                e++;
            }
            else {
                student.subjects[subjectName] = {};  // Создаём пустой vector<int>
            }

        }

        cout << "✅ Предмет '" << subjectName
            << "' добавлен " << data.size() - e << " студентам!" << endl;
    }

    // НОВЫЙ МЕТОД: добавляет предмет ТОЛЬКО ОДНОМУ студенту
    void addSubjectToStudent(size_t studentNumber, const string& subjectName) {
        if (!check_student(studentNumber)) {
            return;
        }
        if (subjectName.empty()) {
            cout << "⚠️ Имя не может быть пустым!\n";
            return;
        }
        if (!nameCorrect(subjectName)) {
            cout << "⚠️ Имя должно содержать только русские буквы!\n";
            return;
        }
        if (data[studentNumber - 1].hasSubject(subjectName)) {
            cout << "⚠️ Этот предмет студент уже имеет!" << endl;
            return;
        }

        // Добавляем предмет только этому студенту
        data[studentNumber - 1].subjects[subjectName] = {};

        cout << "✅ Предмет '" << subjectName
            << "' добавлен студенту #" << studentNumber << " '"
            << data[studentNumber - 1].name << "'" << endl;
    }

    // НОВАЯ ФУНКЦИЯ: оценки по ИМЕНИ предмета
    void addGradesBySubjectName(int studentNumber, const string& subjectName, const vector<int>& grades) {
        // Проверка студента
        if (!check_student(studentNumber)) {
            return;
        }

        Student& student = data[studentNumber - 1];

        // Проверка количества оценок (1-5)
        size_t numGrades = grades.size();
        if (numGrades < 1 || numGrades > 5) {
            cout << "⚠️ Оценок должно быть 1-5, а не " << numGrades << endl;
            return;
        }

        // ✅ ПРОВЕРКА: оценки 2-5
        for (int grade : grades) {
            if (grade < 2 || grade > 5) {
                cout << "⚠️ Оценка " << grade << " недопустима! Только 2-5!" << endl;
                return;
            }
        }

        // ✅ ПРОВЕРКА существования предмета
        if (student.subjects.find(subjectName) == student.subjects.end()) {
            cout << "⚠️ Предмет '" << subjectName << "' не добавлен студенту." << endl;
            return;
        }

        // Добавляем оценки к существующему предмету
        for (int grade : grades) {
            student.subjects[subjectName].push_back(static_cast<int>(grade));
        }

        student.updateAverageScore();

        cout << "✅ " << numGrades << " оц. по '" << subjectName
            << "' добавлено студенту #" << studentNumber << " '"
            << student.name << "'" << endl;
    }

    void showAllStudents() const {
        cout << "\n📊 БАЗА СТУДЕНТОВ (" << data.size() << " чел.):" << endl;
        cout << string(70, '=') << endl;

        // Распределение по возрастам
        int count_under_18 = 0, count_19_to_25 = 0, count_over_25 = 0;
        for (const auto& student : data) {
            if (student.age < 18) count_under_18++;
            else if (student.age >= 19 && student.age <= 25) count_19_to_25++;
            else if (student.age > 25) count_over_25++;
        }

        cout << "Распределение по возрасту:\n";
        cout << "   🧒 До 18 лет: " << count_under_18 << " чел.\n";
        cout << "   🧑 От 19 до 25 лет: " << count_19_to_25 << " чел.\n";
        cout << "   👴 Старше 25 лет: " << count_over_25 << " чел.\n";
        cout << string(70, '=') << endl;

        // Топ-5 студентов по среднему баллу
        vector<pair<float, string>> top_students;
        for (const auto& student : data) {
            top_students.push_back({ student.mid_score, student.name });
        }

        // Сортируем по убыванию среднего балла
        sort(top_students.begin(), top_students.end());
        reverse(top_students.begin(), top_students.end());

        cout << "Топ-5 студентов по среднему баллу:\n";
        for (int i = 0; i < min(5, (int)top_students.size()); ++i) {
            cout << "   #" << (i + 1) << " " << top_students[i].second << " | Ср.балл: " << top_students[i].first << endl;
        }
        cout << string(70, '=') << endl;

        // Вывод всех студентов
        for (size_t i = 0; i < data.size(); ++i) {
            const Student& student = data[i];

            cout << "\n👤 #" << (i + 1) << " " << student.name
                << " | " << student.age << " лет | Ср.балл: " << student.mid_score << endl;
            cout << string(50, '-') << endl;

            if (student.subjects.empty()) {
                cout << "   📚 Предметов нет" << endl;
            }
            else {
                for (const auto& subject : student.subjects) {
                    cout << "   📖 " << subject.first << ": ";

                    if (subject.second.empty()) {
                        cout << "[нет оценок]" << endl;
                    }
                    else {
                        for (size_t j = 0; j < subject.second.size(); ++j) {
                            cout << subject.second[j];
                            if (j < subject.second.size() - 1) cout << ", ";
                        }

                        float sum = 0.0f;
                        for (float grade : subject.second) {
                            sum += grade;
                        }
                        float avg = sum / subject.second.size();

                        cout << " | Ср.балл: " << avg << endl;
                    }
                }
            }
        }
        cout << string(70, '=') << endl << endl;
    }

    // НОВЫЙ метод: поиск и вывод студента по имени
    void showStudentByName(const string& searchName) const {
        if (searchName.empty()) {
            cout << "⚠️ Имя не может быть пустым!\n";
            return;
        }
        bool found = false;

        cout << "\n🔍 ПОИСК СТУДЕНТА: '" << searchName << "'" << endl;
        cout << string(60, '=') << endl;

        for (size_t i = 0; i < data.size(); ++i) {
            const Student& student = data[i];

            // ✅ Поиск по имени (регистр не важен)
            if (student.name.find(searchName) != string::npos) {
                found = true;

                cout << "\n👤 НАЙДЕН! #" << (i + 1) << " " << student.name
                    << " | " << student.age << " лет | Ср.балл: " << student.mid_score << endl;
                cout << string(50, '-') << endl;

                if (student.subjects.empty()) {
                    cout << "   📚 Предметов нет" << endl;
                }
                else {
                    for (const auto& subject : student.subjects) {
                        cout << "   📖 " << subject.first << ": ";

                        if (subject.second.empty()) {
                            cout << "[нет оценок]" << endl;
                        }
                        else {
                            // Вывод оценок
                            for (size_t j = 0; j < subject.second.size(); ++j) {
                                cout << subject.second[j];
                                if (j < subject.second.size() - 1) cout << ", ";
                            }

                            // Средний балл по предмету + кружок
                            float sum = 0.0f;
                            for (float grade : subject.second) {
                                sum += grade;
                            }
                            float avg = sum / subject.second.size();

                            cout << " | Ср.балл: " << avg << endl;
                        }
                    }
                }
            }
        }

        if (!found) {
            cout << "\n❌ Студент с именем '" << searchName << "' не найден!" << endl;
            //cout << "Доступные студенты:" << endl;
            //for (size_t i = 0; i < data.size(); ++i) {
            //    cout << "  #" << (i + 1) << ": " << data[i].name << endl;
            //}
        }

        cout << string(60, '=') << endl << endl;
    }

    void printStudentNames() {
        std::cout << "📋 СПИСОК СТУДЕНТОВ:\n";
        int i = 0;
        for (const auto& s : data) {
            std::cout << ++i << ".👤 " << s.name << std::endl;
        }
    }

    // НОВЫЙ метод: удаление ученика по ПОРЯДКОВОМУ НОМЕРУ
    void removeStudent(size_t studentNumber) {
        // Проверка студента
        if (!check_student(studentNumber)) {
            return;
        }

        // ИНДЕКС = номер - 1
        size_t studentIndex = studentNumber - 1;
        string removedName = data[studentIndex].name;

        // Удаляем из вектора
        data.erase(data.begin() + studentIndex);

        cout << "✅ Студент #" << studentNumber << " '" << removedName
            << "' удалён из базы!" << endl;
        cout << "📊 Осталось студентов: " << data.size() << endl;
    }

    void saveStudentToFile(const string& nameFile) {
        ofstream file(nameFile);
        if (!file.is_open()) {
            std::cerr << "⚠️ Ошибка открытия файла student.txt" << std::endl;
            return;
        }

        file << "Общее кол-во студентов: " << data.size() << endl;
        for (const auto& student : data) {
            file << "Имя: " << student.name << std::endl;
            file << "Возраст: " << student.age << std::endl;
            file << "Средний балл: " << student.mid_score << std::endl;

            for (const auto& subject : student.subjects) {
                file << subject.first << ": {";
                for (size_t i = 0; i < subject.second.size(); ++i) {
                    file << subject.second[i];
                    if (i != subject.second.size() - 1) {
                        file << ", ";
                    }
                }
                file << "}" << std::endl;
            }
            file << endl;
        }
        cout << "✅ Файл успешно сохранен!\n";
    }

    // for task1
    void showAllStudentsTab() {
        // Создаём вектор пар (средний балл, индекс студента)
        vector<pair<float, size_t>> sortedStudents;
        for (size_t i = 0; i < data.size(); ++i) {
            sortedStudents.push_back({ data[i].mid_score, i });
        }

        // Сортируем по убыванию среднего балла
        sort(sortedStudents.begin(), sortedStudents.end(), greater<pair<float, size_t>>());


        // Заголовок таблицы
        cout << "\n";
        cout << "№   Имя                 Возраст   Ср.балл    ";
        for (const auto& subject : subjects) {
            cout << " [" << subject << "]";
        }
        cout << endl;
        cout << string(4 + 20 + 8 + 12 + 6 * subjects.size(), '-') << endl;

        // Вывод строк в отсортированном порядке
        int index = 1;
        for (const auto& pair : sortedStudents) {
            const Student& student = data[pair.second];
            cout << index++ << "   " << student.name;
            for (int i = 0; i < 20 - countChars(student.name); ++i) cout << " ";
            cout << student.age;
            for (int i = 0; i < 10 - countChars(to_string(student.age)); ++i) cout << " ";
            cout << floatToString(student.mid_score);
            for (int i = 0; i < 12 - countChars(floatToString(student.mid_score)); ++i) cout << " ";

            for (const auto& subject : subjects) {
                cout << "[";
                auto it = student.subjects.find(subject);
                if (it != student.subjects.end() && !it->second.empty()) {
                    string grades;
                    float summa = 0, val = 0;
                    for (size_t i = 0; i < it->second.size(); ++i) {
                        summa += it->second[i];
                        val++;
                        grades += to_string(it->second[i]);
                        if (i < it->second.size() - 1) grades += ", ";
                    }
                    cout << grades << " Ср.балл: " << summa / val;
                }
                else {
                    cout << "-";
                }
                cout << "] ";
            }
            cout << endl;
        }
    }

    void showAllBadStudentsTab() {
        // Заголовок таблицы
        cout << "\n";
        cout << "№   Имя                 Возраст   Ср.балл    ";
        for (const auto& subject : subjects) {
            cout << " [" << subject << "]";
        }
        cout << endl;
        cout << string(4 + 20 + 8 + 12 + 6 * subjects.size(), '-') << endl;

        // Вывод строк
        int index = 1;
        for (const auto& student : data) {
            float summa = 0, val = 0;
            for (const auto& subject : subjects) {
                auto it = student.subjects.find(subject);
                if (it != student.subjects.end() && !it->second.empty()) {
                    for (size_t i = 0; i < it->second.size(); ++i) {
                        summa += it->second[i];
                        val++;
                    }
                }
            }
            if(summa / val > 3.5f){
                continue;
            }

            cout << index++ << "   " << student.name;
            for (int i = 0; i < 20 - countChars(student.name); ++i) cout << " ";
            cout << student.age;
            for (int i = 0; i < 10 - countChars(to_string(student.age)); ++i) cout << " ";
            cout << floatToString(student.mid_score);
            for (int i = 0; i < 12 - countChars(floatToString(student.mid_score)); ++i) cout << " ";

            for (const auto& subject : subjects) {
                cout << "[";
                auto it = student.subjects.find(subject);
                if (it != student.subjects.end() && !it->second.empty()) {
                    string grades;
                    float sum_s = 0, val_s = 0;
                    

                    for (size_t i = 0; i < it->second.size(); ++i) {
                        sum_s += it->second[i];
                        val_s++;

                        grades += to_string(it->second[i]);
                        if (i < it->second.size() - 1) grades += ", ";
                    }
                    cout << grades << " Ср.балл: " << sum_s / val_s;
                }
                else {
                    cout << "-";
                }
                cout << "] ";
            }
            cout << endl;
        }
    }
};
bool readIntegersFromLine(vector<int>& m) {
    string line;
    getline(cin, line);

    stringstream ss(line);
    string token;
    while (ss >> token) {
        try {
            size_t pos;
            int num = stoi(token, &pos);
            if (pos != token.size()) {
                cout << "⚠️ Ошибка: '" << token << "' не является целым числом." << endl;
                return false;
            }
            else {
                m.push_back(num);
            }
        }
        catch (const std::invalid_argument&) {
            cout << "⚠️ Ошибка: '" << token << "' не является целым числом." << endl;
            return false;
        }
        catch (const std::out_of_range&) {
            cout << "⚠️ Ошибка: '" << token << "' слишком большое для целого числа." << endl;
            return false;
        }
    }
    return true;
}
void task1() {
    DataBase db;
    string waySaveStudents = "SaveDataBase.txt";
    db.addStudent("   Иван Иванович", 18);
    db.addStudent("Марк     Орлов", 19);
    db.addStudent("Лука Иванов    ", 25);
    db.addStudent("Матвей Стипанов", 29);
    db.addStudent("Иван Николаевич", 16);
    db.addStudent("Максим Напарковник", 16);

    db.addSubjectToAllStudents("Мат");
    db.addSubjectToAllStudents("Рус");
    db.addGradesBySubjectName(1, "Мат", { 5, 5, 4, 4, 3 });
    db.addGradesBySubjectName(2, "Мат", { 5, 5, 4, });
    db.addGradesBySubjectName(3, "Мат", { 5, 4, 3 });
    db.addGradesBySubjectName(4, "Мат", { 5, 5, 2, 2, 3 });
    db.addGradesBySubjectName(5, "Мат", { 5, 5, 2 });
    db.addGradesBySubjectName(5, "Мат", { 2, 2, 2, 2, 2 });


    string menu = "\n📋 МЕНЮ ДЕЙСТВИЙ:\n"
        "======================================================================\n"
        "1. Добавить ученика\n"
        "2. Добавить предмет всем ученикам\n"
        "3. Добавить оценки\n"
        "4. Вывести информацию о всей группе(Рейтинг)\n"
        "5. Вывести информацию о неуспевающих в предметах\n"
        "6. Удалить студента\n"
        "0. Выход\n"
        "======================================================================\n"
        "Выберите действие: ";

    int command, year, numStud;
    string name, sub;
    vector<int> marks;
    while (true) {
        cout << menu;
        secure_cin_int(&command);
        if (command == 1) {
            cout << "📝 Введите ФИО ученика: ";
            getline(cin, name);

            cout << "🎂 Введите возраст ученика: ";
            secure_cin_int(&year);

            db.addStudent(name, year);
        }
        else if (command == 2) {
            cout << "📚 Введите название предмета для всех: ";
            getline(cin, sub);

            db.addSubjectToAllStudents(sub);
        }
        else if (command == 3) {
            cout << "📚 Введите название предмета для ученика: ";
            getline(cin, sub);

            cout << "📚 Введите оценки: ";
            if (readIntegersFromLine(marks)) {
                for (int i : marks) {
                    cout << i << endl;
                }
                db.printStudentNames();
                cout << "📝 Введите номер ученика: ";
                secure_cin_int(&numStud);

                db.addGradesBySubjectName(numStud, sub, marks);
            }
            marks.clear();
        }
        else if (command == 4) {
            db.showAllStudentsTab();
        }
        else if (command == 5) {
            db.showAllBadStudentsTab();
        }
        else if (command == 6) {
            db.printStudentNames();
            cout << "📝 Введите номер ученика: ";
            secure_cin_int(&numStud);

            db.removeStudent(numStud);
        }
        else if (command == 0) {
            break;
        }
        else {
            cout << "⚠️ Такой команды нет!\n";
        }
    }
}


string get_clear_line(string& line) {
    string clear;

    int index = 0;
    while (true) {
        if (line[index] != ' ') {
            break;
        }
        index++;
    }

    for (int i = index; i < line.size(); i++) {
        if (line[i] != ' ') {
            clear += line[i];
        }
        else if (line[i] == ' ' && i + 1 < line.size() && line[i + 1] != ' ') {
            clear += line[i];
        }
    }
    return clear;
}
void get_symbols(string& line) {
    map<char, int> letters;

    for (char c : line) {
        letters[tolower(c)] += 1;
    }

    int index = 0;
    cout << "Анализ частоты букв:\n";
    for (const auto& pair : letters) {
        std::cout << '\'' << pair.first << '\'' << ": " << pair.second << "\t";
        if (index == 8) {
            index = 0;
            cout << endl;
        }
        index++;
    }
    cout << endl;
}
void get_palidroms(string& line) {
    vector<string> words;

    string new_word;
    for (char c : line) {
        if (c != ' ') {
            new_word += c;
        }
        else {
            words.push_back(new_word);
            new_word = "";
        }
    }
    words.push_back(new_word);

    vector<string> palidroms;
    for (string s : words) {
        if (s.size() == 1) {
            palidroms.push_back(s);
        }
        else {
            bool check = false;
            for (int i = 0; i < s.size(); i++) {
                if (tolower(s[i]) != tolower(s[s.size() - 1 - i])) {
                    check = true;
                    break;
                }
            }

            if (!check) {
                palidroms.push_back(s);
            }
        }
    }
    cout << "Палидромы:\n";
    if (!palidroms.empty()) {
        for (int i = 0; i < palidroms.size() - 1; i++) {
            cout << "'" << palidroms[i] << "', ";
        }
        cout << "'" << palidroms[palidroms.size() - 1] << "'";;
    }
    else
    {
        cout << "None";
    }
    cout << endl;
}
void get_all_statistics(string& line) {
    int words = 0;
    int sentences = 0;
    int numbers = 0;
    for (char c : line) {
        if (c == ' ') {
            words += 1;
        }
        if (c == '.') {
            sentences += 1;
        }
        if (isdigit(c)) {
            numbers += 1;
        }
    }
    if (line.size() != 0) {
        words += 1;
        sentences += 1;
    }

    cout << "Кол-во символов: " << line.size() << endl;
    cout << "Кол-во слов: " << words << endl;
    //cout << "Кол-во предложений: " << sentences << endl;
    cout << "Кол-во цифр: " << numbers << endl;
}
void task2() {
    string orig_line;
    string caeser_line;
    int shift;

    cout << "Введите строку для шифрования: ";
    getline(cin, orig_line);
    orig_line = get_clear_line(orig_line);

    cout << "Введите кол-во позиций для сдвига: ";
    secure_cin_int(&shift);


    for (char c : orig_line) {
        if (alphabet_en_small.find(c) != string::npos) {
            caeser_line.push_back(alphabet_en_small.at((alphabet_en_small.find(c) + shift) % alphabet_en_small.size()));
        }
        else if (alphabet_en_big.find(c) != string::npos) {
            caeser_line.push_back(alphabet_en_big.at((alphabet_en_big.find(c) + shift) % alphabet_en_big.size()));
        }
        else {
            caeser_line.push_back(c);
        }
    }

    cout << endl;
    cout << "Зашифрованная строка: " << "'" << caeser_line << "'" << endl;
    get_symbols(caeser_line);
    get_palidroms(caeser_line);
    get_all_statistics(caeser_line);
    cout << endl;
}




// здесь используется Student и DataBase + readIntegersFromLine
void task3() {
    DataBase db;
    string waySaveStudents = "SaveDataBase.txt";
    db.addStudent("   Иван Иванович", 18);
    db.addStudent("Марк     Орлов", 19);
    db.addStudent("Лука Иванов    ", 25);
    db.addStudent("Матвей Стипанов", 29);
    db.addStudent("Иван Николаевич", 16);
    db.addStudent("Максим Напарковник", 16);

    db.addSubjectToAllStudents("Мат");
    db.addGradesBySubjectName(1, "Мат", {5, 5, 4, 4, 3});
    db.addGradesBySubjectName(2, "Мат", { 5, 5, 4,  });
    db.addGradesBySubjectName(3, "Мат", { 5, 4, 3 });
    db.addGradesBySubjectName(4, "Мат", { 5, 5, 2, 2, 3 });
    db.addGradesBySubjectName(5, "Мат", { 5, 5, 2 });
    db.addGradesBySubjectName(5, "Мат", { 2, 2, 2, 2, 2 });

    db.addSubjectToStudent(5, "Рус");
    db.addGradesBySubjectName(5, "Рус", {5, 5, 5, 5, 5});

    string menu = "\n📋 МЕНЮ ДЕЙСТВИЙ:\n"
        "======================================================================\n"
        "1. Добавить ученика\n"
        "2. Добавить предмет всем ученикам\n"
        "3. Добавить предмет одному ученику\n"
        "4. Добавить оценки\n"
        "5. Вывести информацию по имени\n"
        "6. Вывести информацию о всей группе\n"
        "7. Сохранить все данные\n"
        "8. Удалить студента\n"
        "0. Выход\n"
        "======================================================================\n"
        "Выберите действие: ";

    int command, year, numStud;
    string name, sub;
    vector<int> marks;
    while (true) {
        cout << menu;
        secure_cin_int(&command);
        if (command == 1) {
            cout << "📝 Введите ФИО ученика: ";
            getline(cin, name);

            cout << "🎂 Введите возраст ученика: ";
            secure_cin_int(&year);

            db.addStudent(name, year);
        }
        else if (command == 2) {
            cout << "📚 Введите название предмета для всех: ";
            getline(cin, sub);

            db.addSubjectToAllStudents(sub);
        }
        else if (command == 3) {
            cout << "📚 Введите название предмета для ученика: ";
            getline(cin, sub);

            db.printStudentNames();
            cout << "📝 Введите номер ученика: ";
            secure_cin_int(&numStud);

            db.addSubjectToStudent(numStud, sub);
        }
        else if (command == 4) {
            cout << "📚 Введите название предмета для ученика: ";
            getline(cin, sub);

            cout << "📚 Введите оценки: ";
            if (readIntegersFromLine(marks)) {
                for (int i : marks) {
                    cout << i << endl;
                }
                db.printStudentNames();
                cout << "📝 Введите номер ученика: ";
                secure_cin_int(&numStud);

                db.addGradesBySubjectName(numStud, sub, marks);
            }
            marks.clear();
        }
        else if (command == 5) {
            db.printStudentNames();
            cout << "📝 Введите ФИО ученика: ";
            getline(cin, name);

            db.showStudentByName(name);
        }
        else if (command == 6) {
            db.showAllStudents();
        }
        else if (command == 7) {
            db.saveStudentToFile(waySaveStudents);
        }
        else if (command == 8) {
            db.printStudentNames();
            cout << "📝 Введите номер ученика: ";
            secure_cin_int(&numStud);

            db.removeStudent(numStud);
        }
        else if (command == 0) {
            break;
        }
        else {
            cout << "⚠️ Такой команды нет!\n";
        }
    }
}




struct Book {
    int id;
    string title;
    string author;
    string genre;
    int year;
    bool in_store;
};
class Library {
private:
    vector<Book> data;
    int max_id = 0;
    void cout_book(int i, Book& b) {
        cout << i << ".\t" << b.id << "\t" << b.in_store << "\t" << b.title << " - " << b.author << " - " << b.genre << " - " << b.year << "\t" << endl;
    }
public:
    void add_book(string title, string author, string genre, int year) {
        data.push_back({ max_id ,title , author, genre, year, true });
        max_id++;
        cout << "Книга добавлена!\n\n";
    };
    void read_books(int status, string line) {
        int index = 1;
        cout << "------------------------------------------------------------------\n";
        cout << "in store(1 - В хранилище\\0 - на руках)\n";
        cout << "N.\tid\tin store\ttitle - author - genre - year\t\n";
        if (status == 0) {
            for (Book b : data) {
                cout_book(index, b);
                index++;
            }
        }
        else if (status == 1) {
            for (Book b : data) {
                if (b.title.find(line) != string::npos) {
                    cout_book(index, b);
                    index++;
                }
            }
        }
        else if (status == 2) {
            for (Book b : data) {
                if (b.author.find(line) != string::npos) {
                    cout_book(index, b);
                    index++;
                }
            }
        }
        else if (status == 3) {
            for (Book b : data) {
                if (b.genre.find(line) != string::npos) {
                    cout_book(index, b);
                    index++;
                }
            }
        }
        else if (status == 4) {
            for (Book b : data) {
                if (b.year == stoi(line)) {
                    cout_book(index, b);
                    index++;
                }
            }
        }
        cout << "------------------------------------------------------------------\n\n";
    }; // 0 - все 1 - название 2 - автор  3 - жанр  4 - год издания 
    void give_book(string title, string author, string genre, int year) {
        bool f = true;
        for (int i = 0; i < data.size(); i++) {
            if (data[i].title == title && data[i].author == author && data[i].genre == genre && data[i].year == year) {
                f = false;
                if (data[i].in_store == false) {
                    cout << "Книга уже на руках!\n\n";
                }
                else {
                    data[i].in_store = false;
                    cout << "Книга выдана!\n\n";
                }
                break;
            }
        }
        if (f) {
            cout << "Книга не найдена!\n\n";
        }
    };
    void return_book(string title, string author, string genre, int year) {
        bool f = true;
        for (int i = 0; i < data.size(); i++) {
            if (data[i].title == title && data[i].author == author && data[i].genre == genre && data[i].year == year) {
                f = false;
                if (data[i].in_store == false) {
                    data[i].in_store = true;
                    cout << "Книга возвращена в хранилище!\n\n";
                }
                else {
                    cout << "Книга уже в хранилище!\n\n";
                }
                break;
            }
        }
        if (f) {
            cout << "Книга не найдена!\n\n";
        }
    };
    void delete_book(string title, string author, string genre, int year) {
        bool f = true;
        for (int i = 0; i < data.size(); i++) {
            if (data[i].title == title && data[i].author == author && data[i].genre == genre && data[i].year == year) {
                f = false;
                if (data[i].in_store == true) {
                    data.erase(data.cbegin() + i);
                    cout << "Книга удалена!\n\n";

                }
                else {
                    cout << "Книгу нельзя удалить! Она на руках!\n\n";
                }
                break;
            }
        }
        if (f) {
            cout << "Книга не найдена!\n\n";
        }
    };
};
void get_info(string* title, string* author, string* genre, int* year) {
    cout << "Введите название книги: ";
    getline(cin, *title);

    cout << "Введите имя автора: ";
    getline(cin, *author);

    cout << "Введите жанр книги: ";
    getline(cin, *genre);

    cout << "Введите год выпуска: ";
    secure_cin_int(year);
}
void task4() {
    Library library;
    string info = "====================\n1. Добавить книгу\n2. Удалить Книгу\n3. Выдать книгу\n4. Получить книгу\n5. Поиск\\Вывод книг\n6. Выход\n====================\n";
    string info_search = "Поиск по:\n0. Просто выводт\n1. Названию книги\n2. Автору\n3. Жанру\n4. Году выпуска\nВыберете категорию отбора: ";

    int command, num_seacrh;
    string title, author, genre, line_search;
    int year;

    library.add_book("Война и мир", "Лев Николаевич Толстой", "Классика", 1820);
    library.add_book("Анна Каренина", "Лев Николаевич Толстой", "Романтика", 1820);
    library.add_book("Евгений Онегин", "Александр Сергеевич Пушкин", "Поэзия", 1800);
    library.add_book("Капитанская дочка", "Александр Сергеевич Пушкин", "Классика", 1810);
    library.add_book("Бедная Лиза", "Николай Михайлович Карамзин", "Романтика", 1850);

    while (true) {
        cout << info;
        cout << "Введите команду: ";
        secure_cin_int(&command);
        if (command == 1) {
            get_info(&title, &author, &genre, &year);
            library.add_book(title, author, genre, year);
        }
        else if (command == 2) {
            get_info(&title, &author, &genre, &year);
            library.delete_book(title, author, genre, year);
        }
        else if (command == 3) {
            get_info(&title, &author, &genre, &year);
            library.give_book(title, author, genre, year);
        }
        else if (command == 4) {
            get_info(&title, &author, &genre, &year);
            library.return_book(title, author, genre, year);
        }
        else if (command == 5) {
            cout << info_search;
            secure_cin_int(&num_seacrh);
            if (0 <= num_seacrh and num_seacrh <= 4) {
                if (num_seacrh == 0) {
                    library.read_books(0, "");
                }
                else {
                    if (num_seacrh == 4) {
                        cout << "Введите год: ";
                        secure_cin_int(&year);

                        string y = to_string(year);
                        library.read_books(4, y);
                    }
                    else {
                        cout << "Введите строку для поиска: ";
                        getline(cin, line_search);
                        library.read_books(num_seacrh, line_search);
                    }
                }
            }
            else {
                cout << "Неверная категория!\n";
            }

        }
        else if (command == 6) {
            break;
        }
        else {
            cout << "Такой команды не существует!\n";
        }

    }
}




struct Card {
    string letter;
    bool isOpen;

    Card() : isOpen(false) {}
    Card(const string& l) : letter(l), isOpen(false) {}
};
class Field {
private:
    vector<vector<Card>> field;  // Матрица карт
    int steps;                   // Количество шагов
    int score;                   // Счёт (найденные пары)
    int rows_count;              // Количество строк
    int cols_count;              // Количество столбцов

public:
    // ✅ ЧИСТЫЙ КОНСТРУКТОР
    Field(int rows, int cols, int st) : steps(st), score(0), rows_count(rows), cols_count(cols) {
        field.resize(rows, vector<Card>(cols));
        generateField();
    }

    // ✅ ГЕТТЕРЫ (только чтение)
    int getSteps() const { return steps; }
    int getScore() const { return score; }
    int getRowsCount() const { return rows_count; }
    int getColsCount() const { return cols_count; }
    int totalPairs() const { return rows_count * cols_count / 2; }
    bool isWin() const { return score == totalPairs(); }
    bool isLose() const { return steps == 0; }

    // ✅ МЕТОДЫ ДЛЯ ИЗМЕНЕНИЯ СОСТОЯНИЯ
    void generateField() {
        vector<string> letters;
        for (char c = 'A'; c < 'A' + totalPairs() && c <= 'Z'; ++c) {
            letters.push_back(string(1, c));
            letters.push_back(string(1, c));
        }

        random_device rd;
        mt19937 g(rd());
        shuffle(letters.begin(), letters.end(), g);

        int idx = 0;
        for (int i = 0; i < rows_count; ++i) {
            for (int j = 0; j < cols_count; ++j) {
                field[i][j] = Card(letters[idx++]);
            }
        }
    }

    // ✅ ДОБАВЛЯЕМ МЕТОД В КЛАСС Field (public секция)
    void showField() const {
        // Заголовок со статистикой
        cout << "\n📊 ШАГИ: " << getSteps()
            << " | СЧЁТ: " << getScore() << "/" << totalPairs()
            << " | ПОЛЕ: " << getRowsCount() << "x" << getColsCount() << endl;

        // Нумерация столбцов
        cout << "    ";
        for (int j = 0; j < getColsCount(); ++j) {
            cout << " " << j << "  ";
        }
        cout << endl;

        // Каждая строка поля
        for (int i = 0; i < getRowsCount(); ++i) {
            // Номер строки слева
            cout << " " << i << " |";

            // Карточки строки
            for (int j = 0; j < getColsCount(); ++j) {
                if (getCardIsOpen(i, j)) {
                    // ✅ ОТКРЫТАЯ: показываем букву
                    cout << " " << getCardLetter(i, j) << " |";
                }
                else {
                    // ✅ ЗАКРЫТАЯ: показываем "?"
                    cout << " ? |";
                }
            }
            cout << endl;
        }
        cout << endl;
    }

    // ✅ ОТКРЫТИЕ КАРТЫ
    bool openCard(int row, int col) {
        if (row < 0 || row >= rows_count || col < 0 || col >= cols_count) {
            return false;
        }
        if (field[row][col].isOpen) {
            return false;
        }
        field[row][col].isOpen = true;
        steps--;
        return true;
    }

    // ✅ ЗАКРЫТИЕ КАРТЫ
    void closeCard(int row, int col) {
        if (row >= 0 && row < rows_count && col >= 0 && col < cols_count) {
            field[row][col].isOpen = false;
        }
    }

    // ✅ ПРОВЕРКА ПАРЫ
    bool checkPair(int r1, int c1, int r2, int c2) {
        if (!getCardIsOpen(r1, c1) || !getCardIsOpen(r2, c2)) {
            return false;
        }

        //this_thread::sleep_for(std::chrono::seconds(5));
        //system("cls");


        bool match = field[r1][c1].letter == field[r2][c2].letter;
        if (match) {
            score++;
        }
        else {
            system("cls");
            showField();
            cout << "Запоминайте!";
            this_thread::sleep_for(std::chrono::seconds(2));
            system("cls");

            closeCard(r1, c1);
            closeCard(r2, c2);
        }
        return match;
    }

    // ✅ РЕСТАРТ
    void restart(int st) {
        steps = st;
        score = 0;
        generateField();
    }

    // ✅ ГЕТТЕРЫ ДЛЯ КАРТ (чтение без изменения)
    string getCardLetter(int row, int col) const {
        if (row >= 0 && row < rows_count && col >= 0 && col < cols_count) {
            return field[row][col].letter;
        }
        return "";
    }

    // ✅ ПРОВЕРКА КАРТЫ
    bool getCardIsOpen(int row, int col) const {
        if (row >= 0 && row < rows_count && col >= 0 && col < cols_count) {
            return field[row][col].isOpen;
        }
        return false;
    }

    bool isOnField(int row, int col) const {
        return row >= 0 && col >= 0 &&
            row < getRowsCount() &&
            col < getColsCount();
    }
};
bool readCoordinates(int& row, int& col) {
    while (!(cin >> row >> col)) {
        cout << "Только ЦЕЛЫЕ числа! Попробуйте снова: ";
        cin.clear();  // Сброс флага ошибки
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Очистка буфера
    }
    cin.clear();  // Сброс флага ошибки
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Очистка буфера
    return true;  // Успешный ввод
}
void task5() {
    int rows = 4, col = 6, steps = 50;
    Field field(rows, col, steps);

    pair<int, int> save_coord(-1, -1);
    int x, y;
    string mes = "";

    //field.asd();
    while (true) {
        system("cls");
        field.showField();
        if (field.isWin()) {
            cout << "Вы выиграли! Хотите сыграть еще раз?(1.Да\\2.Нет): ";
        }
        if (field.isLose()) {
            cout << "Вы проиграли! Хотите сыграть еще раз?(1.Да\\2.Нет): ";
        }
        if (field.isWin() || field.isLose()) {
            int ans;
            bool f = false;

            while (true) {
                secure_cin_int(&ans);
                if (ans == 1) {
                    field.restart(steps);
                    save_coord.first = -1;
                    save_coord.second = -1;

                    system("cls");
                    field.showField();
                    break;
                }
                else if (ans == 2) {
                    f = true;
                    break;
                }
                else {
                    cout << "Не правильная команда! Повторите: ";
                }
            }

            if (f == true) {
                break;
            }
        }

        cout << mes << "Введите координаты точки(row col)(-1 -1 => выход): ";
        readCoordinates(x, y);
        //cout << x << " " << y << endl;
        if (x == -1 && y == -1) {
            break;
        }

        if (!field.isOnField(x, y)) {
            mes = "Координаты выходят за поля!\n";
        }
        else if (field.getCardIsOpen(x, y)) {
            mes = "Эта карточка уже открыта!\n";
        }
        else {
            mes = "";
            field.openCard(x, y);
            if (save_coord.first == -1 && save_coord.second == -1) {
                save_coord.first = x;
                save_coord.second = y;
            }
            else {
                field.checkPair(x, y, save_coord.first, save_coord.second);
                save_coord.first = -1;
                save_coord.second = -1;
            }
        }
    }
}




int main()
{
    setlocale(LC_ALL, "");
    int num_task = -1;
    srand(time(0));

    while (true) {
        if (num_task == -1 || num_task < 0 || 5 < num_task || !repeat_task()) {
            cout << logo_tasks;
            secure_cin_int(&num_task);
            cout << endl;
        }

        if (num_task == 1) {
            cout << "1. Умный анализатор успеваемости" << endl;
            task1();
        }
        else if (num_task == 2) {
            cout << "2. Текст-шифровальщик" << endl;
            task2();
        }
        else if (num_task == 3) {
            cout << "3. База данных студентов" << endl;
            task3();
        }
        else if (num_task == 4) {
            cout << "4. Система управления библиотекой" << endl;
            task4();
        }
        else if (num_task == 5) {
            cout << "5. Игра на память с динамическими структурами" << endl;
            task5();
        }
        else if (num_task == 0) {
            break;
        }
        else {
            cout << "Такой задачи нет!\n";
        }
    }
    return 0;
}