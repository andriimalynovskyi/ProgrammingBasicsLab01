#include <cassert>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>
#define NOMINMAX
#include <windows.h>

std::string trimSpaces(const std::string& text)
{
    std::size_t first{ 0 };
    std::size_t last{ text.size() };

    while (first < last && text[first] == ' ')
    {
        ++first;
    }
    while (last > first && text[last - 1] == ' ')
    {
        --last;
    }

    return text.substr(first, last - first);
}

bool addActivity(
    std::vector<std::string>& names,
    std::vector<int>& durations,
    const std::string& rawName,
    int duration)
{
    const std::string name{ trimSpaces(rawName) };
    if (names.size() >= 30 || name.empty() || name.size() > 60 || duration < 1 || duration > 25)
    {
        return false;
    }

    names.push_back(name);
    durations.push_back(duration);
    assert(names.size() == durations.size());
    return true;
}

void printActivities(
    const std::vector<std::string>& names,
    const std::vector<int>& durations)
{
    if (names.empty())
    {
        std::cout << "Колекція порожня.\n";
        return;
    }

    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        std::cout << i + 1 << ". " << names[i]
            << ": " << durations[i] << " хв\n";
    }
}

void searchActivities(
    const std::vector<std::string>& names,
    const std::vector<int>& durations,
    const std::string& rawQuery)
{
    std::string query{ trimSpaces(rawQuery) };
    if (query.empty())
    {
        std::cout << "Пошуковий запит не може бути пустим.\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (names[i].find(query) != std::string::npos)
        {
            std::cout << names[i]
                << ": " << durations[i] << " хв\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "Немає збігів.\n";
    }
}

void filterActivities(
    const std::vector<std::string>& names,
    const std::vector<int>& durations,
    int threshold)
{
    if (threshold < 1 || threshold > 25)
    {
        std::cout << "Поріг має бути в межах від 1 до 25\n";
        return;
    }

    bool found{ false };
    for (std::size_t i{ 0 }; i < names.size(); ++i)
    {
        if (durations[i] <= threshold)
        {
            std::cout << names[i]
                << ": " << durations[i] << " хв\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "Немає активностей які відповідають умові.\n";
    }
}

void printStatistics(
    const std::vector<std::string>& names,
    const std::vector<int>& durations)
{
    std::cout << "Кількість: " << durations.size() << "\n";
    if (durations.empty())
    {
        std::cout << "Сума тривалостей: 0 хв\n";
        std::cout << "Середнє і мінімум і максимум не визначені.\n";
        return;
    }

    long long sum{ 0 };
    std::size_t minIndex{ 0 };
    std::size_t maxIndex{ 0 };

    for (std::size_t i{ 0 }; i < durations.size(); ++i)
    {
        sum += durations[i];
        if (durations[i] < durations[minIndex])
        {
            minIndex = i;
        }
        if (durations[i] > durations[maxIndex])
        {
            maxIndex = i;
        }
    }

    const double average{
        static_cast<double>(sum) / durations.size()
    };

    std::cout << "Сума тривалостей: " << sum << '\n';
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Середня тривалість: " << average << '\n';
    std::cout << "Мінімум: " << durations[minIndex]
        << " (" << names[minIndex] << ")\n";
    std::cout << "Максимум: " << durations[maxIndex]
        << " (" << names[maxIndex] << ")\n";
}

void sortActivities(
    std::vector<std::string>& names,
    std::vector<int>& durations)
{
    for (std::size_t i{ 0 }; i < durations.size(); ++i)
    {
        std::size_t maxIndex{ i };
        for (std::size_t j{ i + 1 }; j < durations.size(); ++j)
        {
            if (durations[j] > durations[maxIndex])
            {
                maxIndex = j;
            }
        }
        std::swap(durations[i], durations[maxIndex]);
        std::swap(names[i], names[maxIndex]);
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::vector<std::string> names{};
    std::vector<int> durations{};

    int n{ 0 };
    while (true)
    {
        std::cout << "Введіть початкову кількість (0..20): ";
        if (!(std::cin >> n))
        {
            std::cerr << "Некоректний формат\n";
            return 1;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (n >= 0 && n <= 20)
        {
            break;
        }
        std::cout << "Кількість має бути в межах від 0 до 20\n";
    }

    for (int i{ 0 }; i < n; ++i)
    {
        std::string name{};
        while (true)
        {
            std::cout << "Активність " << i + 1 << " назва: ";
            if (!std::getline(std::cin, name))
            {
                std::cerr << "Помилка введення\n";
                return 1;
            }
            name = trimSpaces(name);
            if (!name.empty() && name.size() <= 60)
            {
                break;
            }
            std::cout << "Назва має містити від 1 до 60 байтів\n";
        }

        int duration{ 0 };
        while (true)
        {
            std::cout << "Активність " << i + 1 << " тривалість від 1 до 25 хв: ";
            if (!(std::cin >> duration))
            {
                std::cerr << "Некоректний формат введення.\n";
                return 1;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (duration >= 1 && duration <= 25)
            {
                break;
            }
            std::cout << "Тривалість має бути в межах від 1 до 25\n";
        }

        if (!addActivity(names, durations, name, duration))
        {
            std::cerr << "Некоректні дані активності.\n";
            return 1;
        }
    }

    std::cout << "\n=== Усі активності ===\n";
    printActivities(names, durations);

    std::string query{};
    while (true)
    {
        std::cout << "\nВведіть пошуковий запит: ";
        if (!std::getline(std::cin, query))
        {
            std::cerr << "Помилка введення\n";
            return 1;
        }
        query = trimSpaces(query);
        if (!query.empty())
        {
            break;
        }
        std::cout << "Пошуковий запит не може бути порожнім\n";
    }

    std::cout << "\n=== Пошук: " << query << " ===\n";
    searchActivities(names, durations, query);

    std::cout << "\n=== Тривалість <= 12 ===\n";
    filterActivities(names, durations, 12);

    std::cout << "\n=== Статистика ===\n";
    printStatistics(names, durations);

    std::vector<std::string> sortedNames{ names };
    std::vector<int> sortedDurations{ durations };
    sortActivities(sortedNames, sortedDurations);

    std::cout << "\n=== Посортована копія ===\n";
    printActivities(sortedNames, sortedDurations);
    return 0;
}