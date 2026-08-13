#include <bullet.h>
#include <vector2.h>

void Bullet_update(struct Bullet *bullet, struct Player *player, double dt) {
  if (!bullet->is_active) return;
  struct Vector2 copy = {
    bullet->velocity.x,
    bullet->velocity.y
  };
  Vector2_multiply_by_value(&copy, dt);
  Vector2_add(&bullet->position, &copy);
  struct Vector2 bullet_player = {
    .x = bullet->position.x - player->position.x,
    .y = bullet->position.y - player->position.y
  };
  bullet->player_dist = Vector2_length(&bullet_player);
}

int Bullet_player_dist_cmp(const void *a, const void *b) {
  struct Bullet *b_a = (struct Bullet *)a;
  struct Bullet *b_b = (struct Bullet *)b;
  if (b_a->player_dist < b_b->player_dist) return -1;
  if (b_a->player_dist > b_b->player_dist) return 1;
  return 0;
}

