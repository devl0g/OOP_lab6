#include "ooplab/dto.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

namespace ooplab {
  std::string serialize_generator_output(GraphGeneratorOutput&& output) {
    std::basic_stringstream<char> stream;

    for (size_t i { 0 }; i < output.points.size(); ++i) {
      stream << output.points[i].x << ',' << output.points[i].y << ':';
    }

    return stream.str();
  }

  GraphGeneratorOutput deserialize_generator_output(std::string output) {
    char number_buf[12] {};
    uint8_t cursor { 0 };
    int32_t last_number { 0 };
    std::vector<Point> points;

    for (const char c : output) {
      if (c == ',') {
        cursor = 0;
        number_buf[cursor] = 0;
        last_number = atoi(number_buf);
      } else if (c == ':') {
        cursor = 0;
        number_buf[cursor] = 0;
        auto current_number { atoi(number_buf) };
        points.push_back({
          .x = last_number,
          .y = current_number
        });
        last_number = current_number;
      } else {
        if (cursor >= 11) {
          std::cerr << "Out of range\n";
          exit(1);
        }
        number_buf[cursor++] = c;
      }
    }

    return GraphGeneratorOutput{
      .points = points
    };
  }
}
