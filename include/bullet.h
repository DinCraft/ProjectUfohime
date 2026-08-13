#ifndef BULLET_H
#define BULLET_H

#include <vector2.h>
#include <player.h>

struct Bullet {
  struct Vector2 position;
  struct Vector2 velocity;
  double player_dist;
  bool is_active;
};

void Bullet_update(struct Bullet *bullet, struct Player *player);

void Bullet_update_player_dist(struct Bullet *bullet, struct Player *player);

int Bullet_player_dist_cmp(const void *a, const void *b);

#endif //BULLET_H
