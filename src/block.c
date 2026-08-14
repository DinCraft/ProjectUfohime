#include <block.h>

extern double dt;

void OutputBlock_update(struct OutputBlock *outputBlock, struct Bullet *bullet) {
  bullet->is_active = false;
  if (outputBlock->thisReloadTime <= 0) {
    outputBlock->thisReloadTime = outputBlock->reloadTime;
    bullet->is_active = true;
    bullet->color = outputBlock->bulletSpeed;
    struct Vector2 position = {
      .x = 0.5 + outputBlock->position.x,
      .y = 0.5 + outputBlock->position.y
    };
    bullet->position = position;
    struct Vector2 velocity = {.x = 0, .y = 0};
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
    bullet->velocity = velocity;
  }
  outputBlock->thisReloadTime -= dt;
}
