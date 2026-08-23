#include "map.h"

#include <pspdebug.h>

#define ASCII_MAP_WIDTH 24
#define ASCII_MAP_HEIGHT 10

static const MapRect test_room_walls[] = {
    { -6.0f, -4.0f, 12.0f, 0.5f },
    { -6.0f, 3.5f, 12.0f, 0.5f },
    { -6.0f, -4.0f, 0.5f, 8.0f },
    { 5.5f, -4.0f, 0.5f, 8.0f },
    { -1.0f, -1.0f, 2.0f, 0.5f },
    { 2.0f, 0.5f, 0.5f, 2.0f },
};

static const GameMap test_room = {
    "Prototype Room",
    test_room_walls,
    sizeof(test_room_walls) / sizeof(test_room_walls[0]),
    { 0.0f, 2.5f },
    0.25f,
    -6.0f,
    -4.0f,
    6.0f,
    4.0f,
};

static int circle_overlaps_rect(Vec2 point, float radius, const MapRect *rect)
{
    float nearest_x = point.x;
    float nearest_y = point.y;

    if (nearest_x < rect->x) {
        nearest_x = rect->x;
    } else if (nearest_x > rect->x + rect->width) {
        nearest_x = rect->x + rect->width;
    }

    if (nearest_y < rect->y) {
        nearest_y = rect->y;
    } else if (nearest_y > rect->y + rect->height) {
        nearest_y = rect->y + rect->height;
    }

    float dx = point.x - nearest_x;
    float dy = point.y - nearest_y;
    return dx * dx + dy * dy <= radius * radius;
}

const GameMap *map_get_test_room(void)
{
    return &test_room;
}

int map_point_hits_wall(const GameMap *map, Vec2 point, float radius)
{
    if (map == 0) {
        return 0;
    }

    for (size_t i = 0; i < map->wall_count; ++i) {
        if (circle_overlaps_rect(point, radius, &map->walls[i]) != 0) {
            return 1;
        }
    }

    return 0;
}

Vec2 map_move_with_collision(const GameMap *map, Vec2 position, Vec2 delta)
{
    if (map == 0) {
        return position;
    }

    Vec2 next_x = { position.x + delta.x, position.y };
    if (map_point_hits_wall(map, next_x, map->player_radius) == 0) {
        position.x = next_x.x;
    }

    Vec2 next_y = { position.x, position.y + delta.y };
    if (map_point_hits_wall(map, next_y, map->player_radius) == 0) {
        position.y = next_y.y;
    }

    return position;
}

static int world_to_cell_x(const GameMap *map, float x)
{
    float t = (x - map->bounds_min_x) / (map->bounds_max_x - map->bounds_min_x);
    int cell = (int)(t * (float)(ASCII_MAP_WIDTH - 1));

    if (cell < 0) {
        return 0;
    }
    if (cell >= ASCII_MAP_WIDTH) {
        return ASCII_MAP_WIDTH - 1;
    }

    return cell;
}

static int world_to_cell_y(const GameMap *map, float y)
{
    float t = (y - map->bounds_min_y) / (map->bounds_max_y - map->bounds_min_y);
    int cell = (int)(t * (float)(ASCII_MAP_HEIGHT - 1));

    if (cell < 0) {
        return 0;
    }
    if (cell >= ASCII_MAP_HEIGHT) {
        return ASCII_MAP_HEIGHT - 1;
    }

    return cell;
}

void map_debug_draw_ascii(const GameMap *map, Vec2 player)
{
    if (map == 0) {
        return;
    }

    int player_x = world_to_cell_x(map, player.x);
    int player_y = world_to_cell_y(map, player.y);

    for (int y = ASCII_MAP_HEIGHT - 1; y >= 0; --y) {
        for (int x = 0; x < ASCII_MAP_WIDTH; ++x) {
            char glyph = '.';

            if (x == player_x && y == player_y) {
                glyph = '@';
            } else {
                Vec2 sample = {
                    map->bounds_min_x + ((float)x / (float)(ASCII_MAP_WIDTH - 1)) * (map->bounds_max_x - map->bounds_min_x),
                    map->bounds_min_y + ((float)y / (float)(ASCII_MAP_HEIGHT - 1)) * (map->bounds_max_y - map->bounds_min_y),
                };

                if (map_point_hits_wall(map, sample, 0.05f) != 0) {
                    glyph = '#';
                }
            }

            pspDebugScreenPrintf("%c", glyph);
        }

        pspDebugScreenPrintf("\n");
    }
}
