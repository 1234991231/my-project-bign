#ifndef TYPES_H
#define TYPES_H

#include <vector>
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <string>
//#include "json.hpp"


using bytearray = std::vector<uint8_t>;
using wordarray = std::vector<uint16_t>;
using uintarray = std::vector<uint32_t>;
using stringmap = std::unordered_map<std::string, std::string>;
using bytearraypair = std::pair<bytearray, bytearray>;
using stringarray = std::vector<std::string>;
//using json = nlohmann::json;

#endif // TYPES_H