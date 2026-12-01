#include "data_processor.hpp"
#include <vector>

int main() {
    const std::vector<float> initialValuesVector = {
        15.5f, 32.3f, 25.7f, 19.2f,
        24.8f, 32.3f, 8.2f, 25.7f,
        19.2f, 24.7f, 17.1f, 27.2f,
        25.8f, 32.3f
    };

    labwork::processTemperatureData(initialValuesVector);

    return 0;
}