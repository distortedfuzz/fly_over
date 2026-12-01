#ifndef SURFACE_GENERATION_PARSER_H
#define SURFACE_GENERATION_PARSER_H
#include "../terrain/heightmap.h"
#include <fstream>
#include <array>

/*
 * This parser is the default parser that was provided, just adjusted to my style.
 */

static constexpr double MINUTE_FACTOR = static_cast<double>(1) / static_cast<double>(60);
static constexpr double SECOND_FACTOR = MINUTE_FACTOR * (static_cast<double>(1) / static_cast<double>(60));

namespace Parser {
    heightmap load_dted(const std::string& file_name);
}

inline auto ASCII_to_int (std::byte char_number)
{
    return static_cast<uint32_t>(char_number) - 48;
}

inline auto parse_lat_lon (std::ifstream& file)
{
    std::array<std::byte, 8> encoded{};
    file.read(reinterpret_cast<char*>(encoded.data()), 8);

    uint32_t degrees = (ASCII_to_int(encoded[2]) * 1 +
                        ASCII_to_int(encoded[1]) * 10 +
                        ASCII_to_int(encoded[0]) * 100);
    uint32_t minutes = (ASCII_to_int(encoded[4]) * 1 +
                        ASCII_to_int(encoded[3]) * 10);
    uint32_t seconds = (ASCII_to_int(encoded[6]) * 1 +
                        ASCII_to_int(encoded[5]) * 10);

    double result = 0.0;
    result += static_cast<double>(seconds) * SECOND_FACTOR;
    result += static_cast<double>(minutes) * MINUTE_FACTOR;
    result += static_cast<double>(degrees);

    char hemisphere = static_cast<char>(encoded[7]);
    if(hemisphere == 'S' || hemisphere == 'W')
        result *= static_cast<double>(-1);
    return result;
}



static auto read_bcd_4digit (std::ifstream& file)
{
    std::array<std::byte, 4> encoded{};
    file.read(reinterpret_cast<char*>(encoded.data()), 4);
    uint32_t result = (ASCII_to_int(encoded[3]) * 1 +
                       ASCII_to_int(encoded[2]) * 10 +
                       ASCII_to_int(encoded[1]) * 100 +
                       ASCII_to_int(encoded[0]) * 1000);
    return result;
}

#endif //SURFACE_GENERATION_PARSER_H