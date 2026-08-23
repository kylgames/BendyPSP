#ifndef BENDYPSP_MAP_H
#define BENDYPSP_MAP_H

#include <stddef.h>

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct MapRect {
    float x;
    float y;
    float width;
    float height;
} MapRect;

typedef struct GameMap {
    const char *name;
    const MapRect *walls;
    size_t wall_count;
    Vec2 spawn;
    float player_radius;
    float bounds_min_x;
    float bounds_min_y;
    float bounds_max_x;
    float bounds_max_y;
} GameMap;

const GameMap *map_get_test_room(void);
Vec2 map_move_with_collision(const GameMap *map, Vec2 position, Vec2 delta);
int map_point_hits_wall(const GameMap *map, Vec2 point, float radius);
void map_debug_draw_ascii(const GameMap *map, Vec2 player);

#endif
