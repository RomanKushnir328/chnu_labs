#include <string>
#include <vector>
#include "data_processor.hpp"
 
int main() {
    const std::string dataset_name = "масив значень температур 't' (°C)";
    const std::vector<float> initial_values_vector {
        15.5f, 32.3f, 25.7f, 19.2f, 24.8f, 32.3f, 8.2f,
        25.7f, 19.2f, 24.7f, 17.1f, 27.2f, 25.8f, 32.3f
    };
 
    temperature_lab::process_temperature_data(dataset_name, initial_values_vector);
 
    return 0;
}
 
