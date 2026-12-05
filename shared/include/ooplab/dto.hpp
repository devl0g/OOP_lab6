#ifndef _LIB_OOPLAB_HEADER_DTO_HPP_
#define _LIB_OOPLAB_HEADER_DTO_HPP_

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace ooplab {
  struct GraphGeneratorInput {
    size_t n_point { 1 };
    int32_t x_min { 0 };
    int32_t y_min { 0 };
    int32_t x_max { 0 };
    int32_t y_max { 0 };
  };

  struct Point {
    int32_t x { 0 };
    int32_t y { 0 };
  };

  struct GraphGeneratorOutput {
    std::vector<Point> points;
  };

  std::string serialize_generator_output(GraphGeneratorOutput&& output);
  GraphGeneratorOutput deserialize_generator_output(std::string output);

  struct PointsFraming {
    uint8_t op;
    uint8_t count;
    Point points[255];
  };
}

#endif
