#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>

struct Record {
    std::string name;
    int duration;
};

using Collection = std::vector<Record>;

const std::string FILE_NAME = "variant12_volunteering.txt";
const int MIN_DURATION = 1;
const int MAX_DURATION = 25;
const std::size_t MAX_NAME_BYTES = 60;
const std::size_t MAX_RECORDS = 30;

std::string trimSpaces(const std::string& text) {
    const std::size_t first = text.find_first_not_of(' ');
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(' ');
    return text.substr(first, last - first + 1);
}

bool parseInteger(const std::string& text, int& value) {
    std::istringstream input(text);
    int parsed = 0;
    if (!(input >> parsed)) {
        return false;
    }
    input >> std::ws;
    if (!input.eof()) {
        return false;
    }
    value = parsed;
    return true;
}

bool validName(const std::string& name) {
    return !name.empty() && name.size() <= MAX_NAME_BYTES &&
        name.find('\n') == std::string::npos &&
        name.find('\r') == std::string::npos;
}

bool validRecord(const Record& record) {
    return validName(record.name) && record.name == trimSpaces(record.name) &&
        record.duration >= MIN_DURATION && record.duration <= MAX_DURATION;
}

bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nВведення завершено. Програма закривається без автоматичного збереження.\n";
        return false;
    }
    if (std::cin.eof()) {
        std::cout << "\nВведення завершено. Програма закривається без автоматичного збереження.\n";
        return false;
    }
    return true;
}

bool readNewRecord(Record& record) {
    std::string name;
    if (!readLine("Назва активності: ", name)) {
        return false;
    }
    name = trimSpaces(name);
    if (!validName(name)) {
        std::cout << "Назва повинна містити від 1 до 60 байтів після видалення крайніх пробілів.\n";
        return false;
    }

    std::string numberLine;
    if (!readLine("Тривалість у хвилинах (1..25): ", numberLine)) {
        return false;
    }
    int duration = 0;
    if (!parseInteger(numberLine, duration) || duration < MIN_DURATION || duration > MAX_DURATION) {
        std::cout << "Введіть одне ціле число від 1 до 25. Запис не змінено.\n";
        return false;
    }

    record = { name, duration };
    return true;
}

void printCollection(const Collection& records) {
    if (records.empty()) {
        std::cout << "Колекція порожня.\n";
        return;
    }
    for (std::size_t i = 0; i < records.size(); ++i) {
        std::cout << (i + 1) << ". " << records[i].name
            << " - тривалість: " << records[i].duration << " хв\n";
    }
}

void addRecord(Collection& records) {
    if (records.size() >= MAX_RECORDS) {
        std::cout << "Колекція вже містить 30 записів.\n";
        return;
    }
    Record candidate;
    if (readNewRecord(candidate)) {
        records.push_back(candidate);
        std::cout << "Запис додано.\n";
    }
}

void searchRecords(const Collection& records) {
    std::string query;
    if (!readLine("Підрядок для пошуку (з урахуванням регістру): ", query)) {
        return;
    }
    query = trimSpaces(query);
    if (query.empty()) {
        std::cout << "Пошуковий запит не може бути порожнім.\n";
        return;
    }

    bool found = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        if (records[i].name.find(query) != std::string::npos) {
            std::cout << (i + 1) << ". " << records[i].name
                << " - тривалість: " << records[i].duration << " хв\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Збігів не знайдено.\n";
    }
}

void editRecord(Collection& records) {
    if (records.empty()) {
        std::cout << "Колекція порожня.\n";
        return;
    }
    std::string numberLine;
    if (!readLine("Номер запису (1.." + std::to_string(records.size()) + "): ", numberLine)) {
        return;
    }
    int number = 0;
    if (!parseInteger(numberLine, number) || number < 1 ||
        static_cast<std::size_t>(number) > records.size()) {
        std::cout << "Запису з таким номером немає. Нічого не змінено.\n";
        return;
    }

    Record candidate;
    if (!readNewRecord(candidate)) {
        return;
    }
    records[static_cast<std::size_t>(number - 1)] = candidate;
    std::cout << "Запис " << number << " оновлено.\n";
}

bool readFileInteger(const std::string& line, int& value) {
    return parseInteger(line, value);
}

bool loadRecords(Collection& records) {
    std::ifstream input(FILE_NAME);
    if (!input) {
        std::cout << "Не вдалося відкрити файл " << FILE_NAME << ". Колекція не змінилася.\n";
        return false;
    }

    std::string line;
    if (!std::getline(input, line)) {
        std::cout << "Файл порожній або не читається. Колекція не змінилася.\n";
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    int count = 0;
    if (!readFileInteger(line, count) || count < 0 ||
        static_cast<std::size_t>(count) > MAX_RECORDS) {
        std::cout << "Некоректна кількість записів у файлі. Колекція не змінилася.\n";
        return false;
    }

    Collection candidate;
    for (int i = 0; i < count; ++i) {
        std::string nameLine;
        std::string durationLine;
        if (!std::getline(input, nameLine) || !std::getline(input, durationLine)) {
            std::cout << "Файл неповний. Колекція не змінилася.\n";
            return false;
        }
        if (!nameLine.empty() && nameLine.back() == '\r') {
            nameLine.pop_back();
        }
        if (!durationLine.empty() && durationLine.back() == '\r') {
            durationLine.pop_back();
        }
        nameLine = trimSpaces(nameLine);
        int duration = 0;
        Record record{ nameLine, 0 };
        if (!validName(record.name) || !readFileInteger(durationLine, duration) ||
            duration < MIN_DURATION || duration > MAX_DURATION) {
            std::cout << "Некоректний запис у файлі. Колекція не змінилася.\n";
            return false;
        }
        record.duration = duration;
        candidate.push_back(record);
    }

    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            std::cout << "Зайві дані в кінці файла. Колекція не змінилася.\n";
            return false;
        }
    }
    if (input.bad() || !input.eof()) {
        std::cout << "Помилка читання файла. Колекція не змінилася.\n";
        return false;
    }

    records = candidate;
    std::cout << "Завантажено записів: " << records.size() << ".\n";
    return true;
}

bool saveRecords(const Collection& records) {
    if (records.size() > MAX_RECORDS) {
        std::cout << "Забагато записів, файл не відкрито для перезапису.\n";
        return false;
    }
    for (const Record& record : records) {
        if (!validRecord(record)) {
            std::cout << "Виявлено некоректний запис, файл не відкрито для перезапису.\n";
            return false;
        }
    }

    std::ofstream output(FILE_NAME);
    if (!output) {
        std::cout << "Не вдалося відкрити файл " << FILE_NAME << " для запису.\n";
        return false;
    }
    output << records.size() << '\n';
    for (const Record& record : records) {
        output << record.name << '\n' << record.duration << '\n';
    }
    output.close();
    if (!output) {
        std::cout << "Помилка запису у файл. Файл може бути неповним, перевірте його.\n";
        return false;
    }
    std::cout << "Збережено записів: " << records.size() << " у файл " << FILE_NAME << ".\n";
    return true;
}

void printMenu() {
    std::cout << "\n=== Волонтерські активності ===\n"
        << "0 - Вихід\n"
        << "1 - Додати запис\n"
        << "2 - Переглянути всі записи\n"
        << "3 - Знайти всі збіги\n"
        << "4 - Редагувати один запис\n"
        << "5 - Завантажити з файла\n"
        << "6 - Зберегти у файл\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    Collection records;
    bool running = true;
    while (running) {
        printMenu();
        std::string commandLine;
        if (!readLine("Ваш вибір: ", commandLine)) {
            break;
        }
        int command = -1;
        if (!parseInteger(commandLine, command) || command < 0 || command > 6) {
            std::cout << "Оберіть пункт меню від 0 до 6.\n";
            continue;
        }

        switch (command) {
        case 0:
            running = false;
            break;
        case 1:
            addRecord(records);
            break;
        case 2:
            printCollection(records);
            break;
        case 3:
            searchRecords(records);
            break;
        case 4:
            editRecord(records);
            break;
        case 5:
            loadRecords(records);
            break;
        case 6:
            saveRecords(records);
            break;
        }
        if (std::cin.eof()) {
            running = false;
        }
    }
    std::cout << "Роботу закінчено. Незбережені зміни не будуть збережені автоматично.\n";
    return 0;
}