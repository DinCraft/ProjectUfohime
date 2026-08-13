#ifndef BULLET_H
#define BULLET_H

#include <vector2.h>
#include <player.h>

enum BulletColor {
  BC_BLACK, BC_RED, BC_RED_2, BC_MAGENTA, BC_MAGENTA_2, BC_BLUE, BC_BLUE_2,
  BC_CYAN, BC_CYAN_2, BC_GREEN, BC_GREEN_2, BC_LIME, BC_YELLOW, BC_YELLOW_2,
  BC_ORANGE, BC_WHITE
};

struct Bullet {
  struct Vector2 position;
  struct Vector2 velocity;
  double player_dist;
  enum BulletColor color;
  bool is_active;
};

void Bullet_update(struct Bullet *bullet, struct Player *player, double dt);

void Bullet_update_player_dist(struct Bullet *bullet, struct Player *player);

int Bullet_player_dist_cmp(const void *a, const void *b);

#endif //BULLET_H
