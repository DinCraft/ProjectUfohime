#include <bullet.h>
#include <math.h>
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

enum Direction Bullet_get_direction(struct Bullet *bullet) {
  struct Vector2 velocity = bullet->velocity;
  double angle = Vector2_angle(velocity);
  if (fabs(sin(angle)) < 0.01 && velocity.y > 0) {
    return D_DOWN;
  }
  else if (fabs(sin(angle)) < 0.01 && velocity.y < 0) {
    return D_UP;
  }
  else if (fabs(cos(angle)) < 0.01 && velocity.x < 0) {
    return D_LEFT;
  }
  else if (fabs(cos(angle)) < 0.01 && velocity.x > 0) {
    return D_RIGHT;
  }
  return D_RIGHT;
}

void Bullet_set_direction(struct Bullet *bullet, enum Direction direction) {
  struct Vector2 velocity = bullet->velocity;
  double speed = Vector2_length(&velocity);
  if (direction == D_LEFT) {
    velocity.x = -speed;
    velocity.y = 0;
  }
  else if (direction == D_UP) {
    velocity.x = 0;
    velocity.y = -speed;
  }
  else if (direction == D_RIGHT) {
    velocity.x = speed;
    velocity.y = 0;
  }
  else {
    velocity.x = 0;
    velocity.y = speed;
  }
  bullet->velocity = velocity;
}



