#include "intarray.hpp"
#include <string>
#include <iostream>
#include <cmath>
#include <limits>
#include <cctype>
#include <vector>
#include <algorithm>

const std::string MSG_PROGRAM_THRESHOLD_VAL = "\nВведіть необхідне порогове значення для масиву ";
const std::string ERROR_MESSAGE_REPEAT_INPUT = "Помилка!!! Введено некоректне значення. Спробуйте ще раз.\n";

const std::string MSG_ENTER_ARRAY_VALUES = "Введіть значення елементів масива ";
const std::string MSG_ENTER_ELEMENT_PREFIX = "Введіть значення елемента #";
const std::string MSG_PROMPT_SUFFIX = ": ";
const std::string MSG_ARRAY_ELEMENTS_PREFIX = "Елементи масива ";
const std::string MSG_SPACE = " ";

const std::string MSG_PROCESS_BEGIN = "Перебираємо всі елементи масива ";
const std::string MSG_PROCESS_CRITERIA = " і друкуємо ті елементи, корені яких є цілими числами і більші за ";
const std::string MSG_NO_MATCHING_ELEMENTS = "Немає елементів, що відповідають критерію.\n";
const std::string MSG_FOUND_PREFIX = "Знайдено ";
const std::string MSG_FOUND_SUFFIX = " елементів що відповідають заданому критерію\n";

const std::string MSG_MIN_ELEMENT = "Мінімальний елемент: ";
const std::string MSG_MAX_ELEMENT = "Максимальний елемент: ";

void clear_input_stream()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool is_buffer_clean()
{
    std::string tail;
    std::getline(std::cin, tail);

    for (char ch : tail)
    {
        if (!std::isspace(static_cast<unsigned char>(ch)))
        {
            return false;
        }
    }
    return true;
}

int get_valid_number(std::string_view prompt)
{
    int value;
    while (true)
    {
        std::cout << prompt;

        if (std::cin >> value)
        {
            if (is_buffer_clean())
            {
                return value;
            }
            std::cout << ERROR_MESSAGE_REPEAT_INPUT;
        }
        else
        {
            std::cout << ERROR_MESSAGE_REPEAT_INPUT;
            clear_input_stream();
        }
    }
}

void fill_in_int_array(std::string_view array_name, std::span<int> container)
{
    std::cout << MSG_ENTER_ARRAY_VALUES << array_name << std::endl;
    int index = 0;
    for (auto it = container.begin(); it != container.end(); ++it, ++index)
    {
        *it = static_cast<int>(get_valid_number(
            MSG_ENTER_ELEMENT_PREFIX + std::to_string(index + 1) + MSG_PROMPT_SUFFIX));
    }
}

double get_fract_part(double value)
{
    double int_part;
    double frac_part = std::modf(value, &int_part);
    return frac_part;
}

void print_int_array(std::string_view name, std::span<const int> array)
{
    std::cout << MSG_ARRAY_ELEMENTS_PREFIX << name << MSG_PROMPT_SUFFIX;
    for (const auto &element : array)
    {
        std::cout << element << MSG_SPACE;
    }
    std::cout << std::endl;
}

void process_int_array(std::string_view array_name, std::span<const int> container, int min_required_score, std::vector<int> &filtered_vect)
{
    std::cout << MSG_PROCESS_BEGIN << array_name << MSG_PROCESS_CRITERIA
              << min_required_score << std::endl;

    for (const auto &item : container)
    {
        if (item >= 0)
        {
            const double element_sqrt = std::sqrt(item);
            if (get_fract_part(element_sqrt) == 0 && element_sqrt > min_required_score)
            {
                filtered_vect.push_back(item);
            }
        }
    }

    if (filtered_vect.empty())
    {
        std::cout << MSG_NO_MATCHING_ELEMENTS;
        return;
    }

    std::cout << MSG_FOUND_PREFIX << filtered_vect.size() << MSG_FOUND_SUFFIX;
}

void fill_in_and_process_int_array(std::string_view array_name, std::span<int> array)
{
    int threshold_value;
    std::vector<int> filtered_vect;

    fill_in_int_array(array_name, array);

    system("clear");

    print_int_array(array_name, array);

    threshold_value = get_valid_number(MSG_PROGRAM_THRESHOLD_VAL + std::string(array_name) + MSG_PROMPT_SUFFIX);

    process_int_array(array_name, array, threshold_value, filtered_vect);

    if (filtered_vect.empty())
    {
        return;
    }

    auto [min_element, max_element] = std::minmax_element(filtered_vect.begin(), filtered_vect.end());
    std::cout << MSG_MIN_ELEMENT << *min_element << std::endl;
    std::cout << MSG_MAX_ELEMENT << *max_element << std::endl;

}