#include "ScaleOffset.hpp"
#include "Vec2.hpp"

ScaleOffset::ScaleOffset(Vec2 scale, Vec2 offset)
  : scale(scale), offset(offset)
{ }

Vec2 ScaleOffset::apply(Vec2 vec)
{
  return {vec.x * scale.x + offset.x, vec.y * scale.y + offset.y};
}
