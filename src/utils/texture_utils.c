#include "utils\texture_utils.h"

float GetRotationDegrees(Rotation rotation)
{
    return rotation * 45.0f;
}

Rectangle GetRectangleFromVector2(Vector2 pos, float width, float height)
{
    return (Rectangle) {pos.x, pos.y, width, height};
}