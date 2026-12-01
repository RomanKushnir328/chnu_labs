#include "data_processor.hpp"

#include <iostream>
#include <iomanip>
#include <vector>
#include <list>
#include <set>
#include <algorithm>
#include <iterator>
#include <compare>

using namespace std;

namespace {

struct Point {
    float x;
    float y;

    auto operator<=>(const Point&) const = default;
};

template <typename Container>
void printContainer(const string& title, const Container& container) {
    cout << title << "\n";

    for_each(
        container.begin(),
        container.end(),
        [](const auto& value) {
            cout << fixed << setprecision(2)
                 << value << " ";
        }
    );

    cout << "\n\n";
}

void printPointsVector(const string& title,const vector<Point>& points) {
    cout << title << "\n";

    for_each(
        points.begin(),
        points.end(),
        [](const Point& point) {
            cout << fixed << setprecision(2)
                 << "Point(x = " << point.x
                 << ", y = " << point.y << ")\n";
        }
    );

    cout << "\n";
}

// ======================================================
// ЕТАП 1: Робота з vector<float>
// ======================================================

vector<float> processVectorStage(const vector<float>& initialData) {
    cout << "\n========== ETAP 1: VECTOR ==========\n";

    vector<float> vec = initialData;

    printContainer("Vector:", vec);

    const float targetValue = 24.8f;

    auto exactIt = find(
        vec.begin(),
        vec.end(),
        targetValue
    );

    if (exactIt != vec.end()) {
        cout << "Found 24.8"
             << distance(vec.begin(), exactIt)
             << "\n";
    } else {
        cout << "Find 24.8: ne znaydeno\n";
    }

    auto lowIt = find_if(
        vec.begin(),
        vec.end(),
        [](float value) {
            return value < 10.0f;
        }
    );

    if (lowIt != vec.end()) {
        cout << "Persha temperatura < 10: "
             << *lowIt << "\n";
    } else {
        cout << "Temperatur < 10 ne znaydeno\n";
    }

    const int countExact = count(
        vec.begin(),
        vec.end(),
        32.3f
    );

    cout << "Kilkist temperatur 32.3: "
         << countExact << "\n";

    const int countComfortable = count_if(
        vec.begin(),
        vec.end(),
        [](float value) {
            return value >= 20.0f &&
                   value <= 26.0f;
        }
    );

    cout << "Kilkist komfortnykh temperatur "
         << "[20; 26]: "
         << countComfortable << "\n";

    replace(
        vec.begin(),
        vec.end(),
        19.2f,
        20.0f
    );

    printContainer(
        "Pislia replace (19.2 -> 20.0):",
        vec
    );

    replace_if(
        vec.begin(),
        vec.end(),
        [](float value) {
            return value > 30.0f;
        },
        30.0f
    );

    printContainer(
        "Pislia replace_if (>30 -> 30):",
        vec
    );

    sort(vec.begin(), vec.end());

    printContainer(
        "Vid sortovanyi vector (zrostannia):",
        vec
    );

    return vec;
}

// ======================================================
// ЕТАП 2: Робота з list<float>
// ======================================================

void processListStage(
    const vector<float>& sourceData
) {
    cout << "\n========== ETAP 2: LIST ==========\n";

    list<float> temperatureList(
        sourceData.begin(),
        sourceData.end()
    );

    temperatureList.sort(
        [](float a, float b) {
            return a > b;
        }
    );

    printContainer(
        "List pislia sort (spadannia):",
        temperatureList
    );

    auto lowIt = find_if(
        temperatureList.begin(),
        temperatureList.end(),
        [](float value) {
            return value < 18.0f;
        }
    );

    if (lowIt != temperatureList.end()) {
        cout << "Persha temperatura < 18: "
             << *lowIt << "\n";
    } else {
        cout << "Temperatur < 18 ne znaydeno\n";
    }

    replace_if(
        temperatureList.begin(),
        temperatureList.end(),
        [](float value) {
            return value < 15.0f;
        },
        15.0f
    );

    printContainer(
        "List pislia replace_if (<15 -> 15):",
        temperatureList
    );
}

// ======================================================
// ЕТАП 3: Робота з set<float>
// ======================================================

void processSetStage(
    const vector<float>& sourceData
) {
    cout << "\n========== ETAP 3: SET ==========\n";

    set<float> temperatureSet(
        sourceData.begin(),
        sourceData.end()
    );

    printContainer(
        "Unikalni temperatury u set:",
        temperatureSet
    );

    const float checkValue1 = 25.7f;

    if (temperatureSet.find(checkValue1) !=
        temperatureSet.end()) {
        cout << "Temperatura 25.7: PRYSUTNIA\n";
    } else {
        cout << "Temperatura 25.7: VIDсутня\n";
    }

    const float checkValue2 = 36.6f;

    cout << "Temperatura 36.6: ";

    if (temperatureSet.count(checkValue2) > 0) {
        cout << "PRYSUTNIA\n";
    } else {
        cout << "VIDSUTNIA\n";
    }

}

// ======================================================
// ЕТАП 4: Робота зі структурою Point (G7)
// ======================================================

void processPointsStage(
    const vector<float>& sortedValues
) {
    cout << "\n========== ETAP 4: POINT (G7) ==========\n";

    cout << "Formula: y = 1.8 * x + 32\n\n";

    vector<Point> points;

    for_each(
        sortedValues.begin(),
        sortedValues.end(),
        [&points](float value) {
            float x = value;
            float y = 1.8f * x + 32.0f;

            points.push_back({x, y});
        }
    );

    printPointsVector(
        "Sformovanyi vector tochok:",
        points
    );

    auto targetPointIt = find_if(
        points.begin(),
        points.end(),
        [](const Point& point) {
            return point.y > 80.0f;
        }
    );

    Point savedPoint{0.0f, 0.0f};
    bool foundPoint = false;

    if (targetPointIt != points.end()) {
        savedPoint = *targetPointIt;
        foundPoint = true;

        cout << "Persha tochka z y > 80:\n";

        cout << "x = " << savedPoint.x
             << ", y = " << savedPoint.y << "\n\n";
    } else {
        cout << "Tochku z y > 80 ne znaydeno\n";
    }

    auto inZoneCount = count_if(
        points.begin(),
        points.end(),
        [](const Point& point) {
            return point.y >= 65.0f &&
                   point.y <= 78.0f;
        }
    );

    cout << "Kilkist tochok z y u mezhakh "
         << "[65; 78]: "
         << inZoneCount << "\n\n";

    sort(
        points.begin(),
        points.end(),
        [](const Point& a, const Point& b) {
            return a.y < b.y;
        }
    );

    printPointsVector(
        "Tochky pislia sort za zrostanniam y:",
        points
    );

    set<Point> pointsSet(
        points.begin(),
        points.end()
    );

    cout << "Kilkist unikalnykh tochok u set<Point>: "
         << pointsSet.size() << "\n";

    if (foundPoint) {
        auto savedIt = pointsSet.find(savedPoint);

        if (savedIt != pointsSet.end()) {
            cout << "Tochku znaydeno cherez set::find():\n";

            cout << "x = " << savedIt->x
                 << ", y = " << savedIt->y << "\n";
        } else {
            cout << "Tochku ne znaydeno u set<Point>\n";
        }
    }
}

} 

// ======================================================
// ПУБЛІЧНА ФУНКЦІЯ МОДУЛЯ
// ======================================================

namespace labwork {

void processTemperatureData(const vector<float>& initialData) {

    vector<float> sortedVector = processVectorStage(initialData);

    processListStage(initialData);

    processSetStage(initialData);

    processPointsStage(sortedVector);
}

}
