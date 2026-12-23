#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace rt {

bool write_png(const std::string& filename, int width, int height,
               const std::vector<uint8_t>& rgb_data);

}  // namespace rt