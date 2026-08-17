#include "player.h"
#include "SDL.h"
#include <stdlib.h>
#include <vector2.h>
#include <raycaster.h>

// dir is clockwise (0deg at 3hrs)
struct Player Player_init()
{
  struct Player player = {
    .position.x = 6,
    .position.y = 19,
    .dir = 0,
    .mapid = 0,
    .health = 100,
    .maxHealth = 100
  };
  return player;
}

void Player_input(struct Player *player, const unsigned char* keys, int mdx)
{
	player->dir += (mdx * 0.01);
	player->velocity.x = 0;
	player->velocity.y = 0;
	if (keys[SDL_SCANCODE_A]) {
		player->velocity.x = 1;
	}
	if (keys[SDL_SCANCODE_D]) {
		player->velocity.x = -1;
	}
	if (keys[SDL_SCANCODE_W]) {
		player->velocity.y = 1;
	}
	if (keys[SDL_SCANCODE_S]) {
		player->velocity.y = -1;
	}
}
