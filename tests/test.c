#include <math.h>
#include <stdio.h>
#include <renderer.h>
#include <test.h>

void t_get_enemy_render_data();

int main(int argc, char *argv[]) {
  t_get_enemy_render_data();
  return 0;
}

void t_get_enemy_render_data() {
  printf("get_enemy_render_data\n");
  int id = 0;
{
  struct Player player = {
    .position = {
      .x = 0,
      .y = 0
    },
    .dir = 0
  };
  struct Enemy enemy = {
    .position = {
      .x = 1,
      .y = 0
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_double(renderData.dist, 1, &id);
  test_int(renderData.x1, 90, &id);
  test_int(renderData.x2, 270, &id);
}
{
  struct Player player = {
    .position = {
      .x = 0,
      .y = 0
    },
    .dir = 0
  };
  struct Enemy enemy = {
    .position = {
      .x = 1,
      .y = 1 
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_double(renderData.dist, 1, &id);
  test_int(renderData.x1, 270, &id);
  test_int(renderData.x2, 360, &id);
}
{
  struct Player player = {
    .position = {
      .x = 0,
      .y = 0
    },
    .dir = M_PI_4
  };
  struct Enemy enemy = {
    .position = {
      .x = 1,
      .y = 1 
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_double(renderData.dist, sqrt(2), &id);
  test_int(renderData.x1, 116, &id);
  test_int(renderData.x2, 243, &id);
}
{
  struct Player player = {
    .position = {
      .x = 1,
      .y = 0
    },
    .dir = M_PI_4
  };
  struct Enemy enemy = {
    .position = {
      .x = 2,
      .y = 1 
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_double(renderData.dist, sqrt(2), &id);
  test_int(renderData.x1, 116, &id);
  test_int(renderData.x2, 243, &id);
}
{
  struct Player player = {
    .position = {
      .x = 1,
      .y = 0
    },
    .dir = M_PI_4
  };
  struct Enemy enemy = {
    .position = {
      .x = -0.1,
      .y = 1 
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_int(renderData.x1, -1, &id);
  test_int(renderData.x2, -1, &id);
}
{
  struct Player player = {
    .position = {
      .x = 2,
      .y = 2
    },
    .dir = 0
  };
  struct Enemy enemy = {
    .position = {
      .x = 3,
      .y = 3 
    }
  };
  struct EnemyRenderData renderData = get_enemy_render_data(player, enemy);
  test_double(renderData.dist, 1, &id);
  test_int(renderData.x1, 270, &id);
  test_int(renderData.x2, 360, &id);
}
}
