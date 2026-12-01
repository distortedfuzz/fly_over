#include "heightmap.h"
#include "../read_write/dted_parser.h"
#include <iostream>

heightmap::heightmap(const std::string& file_name) {
    *this = Parser::load_dted(file_name);
}


std::vector<glm::vec3> heightmap::get_points() const {

    std::vector<glm::vec3> points;
    uint32_t column_count = dimensions.x;
    uint32_t row_count = dimensions.y;

    double center_lat = (latitude_range[0] + latitude_range[1]) / 2.0;

    for (int i = 0; i < row_count; i += 20) {
        for (int j = 0; j < column_count; j += 20) {
            auto lat = latitude_range[0]  + i * (latitude_range[1]  - latitude_range[0]) / (row_count - 1);
            auto lon = longitude_range[0] + j * (longitude_range[1] - longitude_range[0]) / (column_count - 1);

            double x = (lon - longitude_range[0]) * METERS_PER_DEGREE_LATITUDE * cos(glm::radians(center_lat));
            double y = height_values[i * column_count + j];
            double z = (lat - latitude_range[0]) * METERS_PER_DEGREE_LATITUDE;

            points.emplace_back(x, y, z);
        }
    }

    return points;
}