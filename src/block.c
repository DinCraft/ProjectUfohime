#include "vector2.h"
#include <block.h>

extern double dt;

void OutputBlock_update(struct OutputBlock *outputBlock, struct Bullet *bullet) {
  bullet->is_active = false;
  if (outputBlock->thisReloadTime <= 0) {
    outputBlock->thisReloadTime = outputBlock->reloadTime;
    bullet->is_active = true;
    bullet->color = outputBlock->color1;
    struct Vector2 position = {
      .x = 0.5 + outputBlock->position.x,
      .y = 0.5 + outputBlock->position.y
    };
    bullet->position = position;
    struct Vector2 velocity = {.x = 0, .y = 0};
    bullet->invincible = true;
    bullet->invincibleTimer = 21;
    struct RedirectionData redirection = {
      .timer = 0
    };
    bullet->redirectionData = redirection;
    if (outputBlock->direction == D_UP) {
      velocity.y = -0.05;
    }
    else if (outputBlock->direction == D_DOWN) {
      velocity.y = 0.05;
    }
    else if (outputBlock->direction == D_RIGHT) {
      velocity.x = 0.05;
    }
    else {
      velocity.x = -0.05;
    }
    Vector2_multiply_by_value(&velocity, outputBlock->bulletSpeed/2.f);
    bullet->velocity = velocity;
  }
  outputBlock->thisReloadTime -= dt;
}
