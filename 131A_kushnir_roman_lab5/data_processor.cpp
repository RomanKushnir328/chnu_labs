#include "data_processor.hpp"
#include <algorithm>
#include <compare>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <set>
#include <vector>

using namespace std;

namespace {

    const int output_precision = 1;
    const float origin_coordinate = 0.0f;

    const float search_exact_value = 24.8f;
    const float cold_search_threshold = 10.0f;
    const float count_exact_value = 32.3f;
    const float comfort_min = 20.0f;
    const float comfort_max = 26.0f;
    const float replace_old_value = 19.2f;
    const float replace_new_value = 20.0f;
    const float upper_limit_threshold = 30.0f;
    const float upper_limit_value = 30.0f;

    const float list_search_threshold = 18.0f;
    const float list_replace_threshold = 15.0f;
    const float list_replace_value = 15.0f;

    const float set_check_value_present = 25.7f;
    const float set_check_value_absent = 36.6f;

    const float fahrenheit_factor = 1.8f;
    const float fahrenheit_offset = 32.0f;
    const float zone_min_y = 65.0f;
    const float zone_max_y = 78.0f;
    const float search_point_threshold_y = 80.0f;

    struct Point {
        float x;
        float y;

        auto operator<=>(const Point&) const = default;
    };

    template <typename container_type>
    void print_container(string_view title, const container_type& container) {
        cout << title << ": [ ";
        cout << fixed << setprecision(output_precision);
        for_each(container.begin(), container.end(), [](float value) {
            cout << value << " ";
        });
        cout << "]\n";
    }

    void print_points_vector(string_view title, const vector<Point>& points) {
        cout << title << ":\n";
        cout << fixed << setprecision(output_precision);
        for_each(points.begin(), points.end(), [](const Point& point) {
            cout << "  Point(x = " << point.x << ", y = " << point.y << ")\n";
        });
    }

    vector<float> process_vector_stage(string_view name, const vector<float>& source_data) {
        cout << "\n=== ЕТАП 1: Обробка std::vector (" << name << ") ===\n";
        vector<float> values = source_data;
        print_container("Початковий вектор", values);

        auto exact_it = find(values.begin(), values.end(), search_exact_value);
        if (exact_it != values.end()) {
            cout << "Знайдено значення " << search_exact_value
                 << " на позиції (індекс): " << distance(values.begin(), exact_it) << "\n";
        } else {
            cout << "Значення " << search_exact_value << " не знайдено\n";
        }

        auto low_it = find_if(values.begin(), values.end(), [](float value) {
            return value < cold_search_threshold;
        });
        if (low_it != values.end()) {
            cout << "Перша температура < " << cold_search_threshold << " дорівнює " << *low_it
                 << " (індекс " << distance(values.begin(), low_it) << ")\n";
        } else {
            cout << "Температур < " << cold_search_threshold << " не знайдено\n";
        }

        auto exact_count = count(values.begin(), values.end(), count_exact_value);
        cout << "Кількість значень, рівних " << count_exact_value << ": " << exact_count << "\n";

        auto comfort_count = count_if(values.begin(), values.end(), [](float value) {
            return value >= comfort_min && value <= comfort_max;
        });
        cout << "Кількість комфортних температур у межах [" << comfort_min << "; "
             << comfort_max << "]: " << comfort_count << "\n";

        replace(values.begin(), values.end(), replace_old_value, replace_new_value);
        print_container("Після replace", values);

        replace_if(values.begin(), values.end(), [](float value) {
            return value > upper_limit_threshold;
        }, upper_limit_value);
        print_container("Після replace_if", values);

        sort(values.begin(), values.end());
        print_container("Відсортований вектор (за зростанням)", values);

        return values;
    }

    void process_list_stage(const vector<float>& source_data) {
        cout << "\n=== ЕТАП 2: Обробка std::list ===\n";
        list<float> temperature_list(source_data.begin(), source_data.end());
        print_container("Початковий список", temperature_list);

        temperature_list.sort([](float a, float b) {
            return a > b;
        });
        print_container("Список після list::sort за спаданням", temperature_list);

        auto cold_it = find_if(temperature_list.begin(), temperature_list.end(), [](float value) {
            return value < list_search_threshold;
        });
        if (cold_it != temperature_list.end()) {
            cout << "Перша температура < " << list_search_threshold
                 << " у відсортованому списку: " << *cold_it << "\n";
        } else {
            cout << "Температур < " << list_search_threshold << " не знайдено\n";
        }

        replace_if(temperature_list.begin(), temperature_list.end(), [](float value) {
            return value < list_replace_threshold;
        }, list_replace_value);
        print_container("Список після replace_if", temperature_list);
    }

    void process_set_stage(const vector<float>& source_data) {
        cout << "\n=== ЕТАП 3: Обробка std::set ===\n";
        set<float> unique_temperatures(source_data.begin(), source_data.end());
        print_container("Унікальні впорядковані значення у std::set", unique_temperatures);

        if (unique_temperatures.find(set_check_value_present) != unique_temperatures.end()) {
            cout << "Метод set::find(): значення " << set_check_value_present
                 << " присутнє у множині\n";
        } else {
            cout << "Метод set::find(): значення " << set_check_value_present
                 << " відсутнє у множині\n";
        }

        cout << "Метод set::count() для значення " << set_check_value_absent << ": "
             << unique_temperatures.count(set_check_value_absent)
             << " (0 - відсутнє, 1 - присутнє)\n";
    }

    void process_points_stage(const vector<float>& sorted_x_values) {
        cout << "\n=== ЕТАП 4: Обробка структур Point ===\n";
        vector<Point> points;
        points.reserve(sorted_x_values.size());

        for_each(sorted_x_values.begin(), sorted_x_values.end(), [&points](float x_value) {
            float y_value = fahrenheit_factor * x_value + fahrenheit_offset;
            points.push_back(Point{x_value, y_value});
        });
        print_points_vector("Сформований вектор точок", points);

        auto in_zone_count = count_if(points.begin(), points.end(), [](const Point& point) {
            return point.y >= zone_min_y && point.y <= zone_max_y;
        });
        cout << "Кількість точок з y у межах [" << zone_min_y << "; " << zone_max_y
             << "]: " << in_zone_count << "\n";

        auto target_point_it = find_if(points.begin(), points.end(), [](const Point& point) {
            return point.y > search_point_threshold_y;
        });

        Point saved_point{origin_coordinate, origin_coordinate};
        bool has_saved_point = false;
        if (target_point_it != points.end()) {
            saved_point = *target_point_it;
            has_saved_point = true;
            cout << "Перша знайдена точка з y > " << search_point_threshold_y << ": ("
                 << saved_point.x << ", " << saved_point.y << ")\n";
        } else {
            cout << "Точок з y > " << search_point_threshold_y << " не знайдено\n";
        }

        sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
            return a.y < b.y;
        });
        print_points_vector("Точки після сортування за зростанням y", points);

        set<Point> unique_points_set(points.begin(), points.end());
        cout << "Унікальних точок у std::set<Point>: " << unique_points_set.size() << "\n";

        if (has_saved_point) {
            if (unique_points_set.find(saved_point) != unique_points_set.end()) {
                cout << "Пошук через set::find() підтвердив наявність точки ("
                     << saved_point.x << ", " << saved_point.y << ") у множині\n";
            } else {
                cout << "Точку (" << saved_point.x << ", " << saved_point.y
                     << ") у множині не знайдено\n";
            }
        }
    }

}

namespace temperature_lab {
    void process_temperature_data(string_view dataset_name, const vector<float>& initial_data) {
        vector<float> sorted_vector = process_vector_stage(dataset_name, initial_data);
        process_list_stage(initial_data);
        process_set_stage(initial_data);
        process_points_stage(sorted_vector);
    }
}