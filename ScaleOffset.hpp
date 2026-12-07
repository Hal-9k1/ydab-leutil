#pragma once
#include "Vec2.hpp"

class ScaleOffset
{
public:
  ScaleOffset(Vec2 scale, Vec2 offset);
  Vec2 apply(Vec2 vec);

private:
  Vec2 scale;
  Vec2 offset;
};
