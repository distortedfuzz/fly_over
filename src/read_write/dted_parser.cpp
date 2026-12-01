#include "dted_parser.h"
#include <cstdio>
#include <cstddef>
#include <string>
#include <cstdint>
#include <cfloat>
#include <cstdlib>
#include <algorithm>
#include <cstring>


heightmap Parser::load_dted(const std::string& file_name) {

    heightmap hmap;

    std::ifstream file(file_name, std::ios::binary);
    if(!file)
    {
        std::fprintf(stderr, "Unable to open DTED file \"%s\"\n",
                     file_name.c_str());
        std::exit(EXIT_FAILURE);
    }

    std::array<char, 4> four_CC{};
    file.read(four_CC.data(), 4); four_CC.back() = '\0';
    if(std::strncmp(four_CC.data(), "UHL", 3) != 0)
    {
        std::fprintf(stderr, "Wrong FOURCC Code in DTED file \"%s\". "
                     "Was %s, should be \"UHL\"\n",
                     file_name.c_str(), four_CC.data());
        std::exit(EXIT_FAILURE);
    }

    hmap.longitude_range[0] = parse_lat_lon(file);
    hmap.latitude_range[0] = parse_lat_lon(file);

    double lon_interval = static_cast<double>(read_bcd_4digit(file)) * SECOND_FACTOR;
    double lat_interval = static_cast<double>(read_bcd_4digit(file)) * SECOND_FACTOR;


    static constexpr size_t LAT_LON_COUNT_START = 47;
    file.seekg(LAT_LON_COUNT_START);
    hmap.dimensions[1] = read_bcd_4digit(file);
    hmap.dimensions[0] = read_bcd_4digit(file);


    hmap.latitude_range[1] = hmap.latitude_range[0] + static_cast<double>(hmap.dimensions[0] - 1) * lat_interval;
    hmap.longitude_range[1] = hmap.longitude_range[0] + static_cast<double>(hmap.dimensions[1] - 1) * lon_interval;

    static constexpr size_t DATA_RECORD_START_OFFSET = 3428;
    file.seekg(DATA_RECORD_START_OFFSET);


    hmap.min_max[0] = FLT_MAX;
    hmap.min_max[1] = -FLT_MAX;
    uint32_t total_points = hmap.dimensions[0] * hmap.dimensions[1];
    hmap.height_values.resize(total_points);

    for(uint32_t y = 0; y < hmap.dimensions[1]; y++)
    {

        static constexpr auto DATA_RECORD_SENTINEL = static_cast<std::byte>(170);
        char sentinel;
        file.read(&sentinel, 1);
        if(static_cast<std::byte>(sentinel) != DATA_RECORD_SENTINEL)
        {
            std::fprintf(stderr, "Wrong data sentinel in DTED file \"%s\", "
                         "scanline: %d. Was %d, should be %d.\n",
                         file_name.c_str(), y, static_cast<int>(sentinel),
                         static_cast<int>(DATA_RECORD_SENTINEL));
            std::exit(EXIT_FAILURE);
        }


        std::byte section_header[7];
        file.read(reinterpret_cast<char*>(section_header), 7);
        uint32_t check_sum = (static_cast<uint32_t>(section_header[0]) + static_cast<uint32_t>(section_header[1]) +
                             static_cast<uint32_t>(section_header[2]) + static_cast<uint32_t>(section_header[3]) +
                             static_cast<uint32_t>(section_header[4]) + static_cast<uint32_t>(section_header[5]) +
                             static_cast<uint32_t>(section_header[6]));
        check_sum += static_cast<uint32_t>(DATA_RECORD_SENTINEL);

        for(uint32_t x = 0; x < hmap.dimensions[0]; x++)
        {
            std::byte data[2]; file.read(reinterpret_cast<char*>(data), 2);
            check_sum += static_cast<uint32_t>(data[0]) + static_cast<uint32_t>(data[1]);
            uint16_t elev_uint = (static_cast<int16_t>(data[0]) << static_cast<int16_t>(8)) | static_cast<uint16_t>(data[1]);


            bool is_neg = (elev_uint & 0x8000) == 0x8000;
            elev_uint = elev_uint & 0x7FFF;

            auto elev = static_cast<int16_t>(is_neg ? -static_cast<int32_t>(elev_uint) : static_cast<int32_t>(elev_uint));
            auto elev_float = static_cast<float>(elev);
            hmap.height_values[y * hmap.dimensions[0] + x] = elev_float;
            hmap.min_max[0] = std::min(hmap.min_max[0], elev_float);
            hmap.min_max[1] = std::max(hmap.min_max[1], elev_float);
        }

        std::byte checksum_data[4];
        file.read(reinterpret_cast<char*>(checksum_data), 4);
        uint32_t check_sum_file = 0;
        check_sum_file |= static_cast<uint32_t>(checksum_data[0]) << 24u;
        check_sum_file |= static_cast<uint32_t>(checksum_data[1]) << 16u;
        check_sum_file |= static_cast<uint32_t>(checksum_data[2]) << 8u;
        check_sum_file |= static_cast<uint32_t>(checksum_data[3]) << 0u;
        if(check_sum_file != check_sum)
        {
            std::fprintf(stderr, "Wrong checksum in DTED file \"%s\", "
                         "scanline %d. Was %d, should be %d.\n",
                         file_name.c_str(), y, check_sum, check_sum_file);
            std::exit(EXIT_FAILURE);
        }
    }

    return hmap;
}