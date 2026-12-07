#ifndef CPP_LAB5_DATA_PROCESSOR_HPP
#define CPP_LAB5_DATA_PROCESSOR_HPP
 
#include <string_view>
#include <vector>
 
namespace temperature_lab {
    void process_temperature_data(std::string_view dataset_name, const std::vector<float>& initial_data);
}
 
#endif
 
