#include "utils\tiles.h"
#include "raylib\raymath.h"
#include "utils\texture_utils.h"


void tile_init(tile_t* tile, Texture2D texture, Rectangle draw_position)
{
    tile->texture = texture;

    tile->texture_coords = RECTANGLE_ZERO;
    tile->draw_position = draw_position;
    tile->pivot = Vector2Zero();
    tile->rotation = GetRotationDegrees(ROTATION_0);
    tile->tint = WHITE;

    tile->custom_collision = (Rectangle) {0,0,0,0};

    tile->movement_direction = Vector2Zero();
    tile->movement_speed = 0;
    
}

void tile_add_collision(tile_t* tile, Rectangle custom_collision)
{
    tile->custom_collision = custom_collision;
}

void tile_move(tile_t* tile, float deltatime)
{
    Vector2 current_pos = (Vector2){tile->draw_position.x,tile->draw_position.y};
    
    Vector2 movement_offset = Vector2Scale(tile->movement_direction,tile->movement_speed * deltatime);

    current_pos = Vector2Add(current_pos,movement_offset);

    tile->draw_position.x = current_pos.x;
    tile->draw_position.y = current_pos.y;
}

void tile_change_movement(tile_t* tile, Vector2 movement_direction, float movement_speed)
{
    tile->movement_direction = movement_direction;
    tile->movement_speed = movement_speed;
}

void tile_tp(tile_t* tile, Vector2 position)
{
    tile->draw_position.x = position.x;
    tile->draw_position.y = position.y;
}

void tile_change_texture(tile_t* tile,Rectangle texture_coords, float rotation)
{
    tile->texture_coords = texture_coords;
    tile->rotation = rotation;
}

void tile_draw(tile_t* tile)
{
    DrawTexturePro(
        tile->texture,
        tile->texture_coords,
        tile->draw_position,
        tile->pivot,
        tile->rotation,
        tile->tint
    );
}

void tile_draw_collision(tile_t* tile)
{
    Rectangle collision = tile_get_collision(tile);
    DrawRectangleLines(collision.x, collision.y, collision.width, collision.height, RED);
}

Rectangle tile_get_collision(tile_t* tile)
{
    Rectangle collision = tile->custom_collision;

    if (collision.x == 0 && collision.y == 0 &&
    collision.width == 0 && collision.height == 0)
    {
        return tile->draw_position;
    }

    collision.x += tile->draw_position.x;
    collision.y += tile->draw_position.y;

    return collision;
}

bool tile_is_out_of_bounds(tile_t* tile)
{
    if(tile->draw_position.x < 0) return true;
    if(tile->draw_position.x > SCREEN_WIDTH) return true;
    if(tile->draw_position.y < 0) return true;
    if(tile->draw_position.y > SCREEN_PLAYABLE_HEIGHT) return true;

    return false;
}

Vector2 tile_current_center_pos(tile_t* tile)
{
    Vector2 base = (Vector2) {tile->draw_position.x, tile->draw_position.y};
    Vector2 offset = (Vector2) {tile->draw_position.width / 2 , tile->draw_position.height / 2};
    return Vector2Add(base, offset);
}