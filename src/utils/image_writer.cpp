#include "rt/utils/image_writer.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace rt {

bool write_png(const std::string& filename, int width, int height,
               const std::vector<uint8_t>& rgb_data) {
  return stbi_write_png(filename.c_str(), width, height, 3, rgb_data.data(),
                        width * 3) != 0;
}

}  // namespace rt