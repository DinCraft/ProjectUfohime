## No chunks

- world size = 126x126 blocks
- world divided into 9 squares (1)
- each square is 42x42 blocks

## Rules

- no inventory, since it will allow player to move components around the world
- no intermediate saves
- after finishing main game, save block data to file. in extra read that file.


```
+--+--+--+
|7 |  |  |
+--+--+--+
|1 |2 |3 |
+--+--+--+
|6 |5 |4 |
+--+--+--+
```

```c
struct World {
  Block blocks[128][128];
};
```

## Blocks configuration

```c
struct Output {
  Color colors[2];
  int colors_amount;
  int speed;
};

struct Input {
  Color colors[2];
  int colors_amount;
  int speed;
  Checker *checker;
};

void configureChecker(Input *input, Checker *checker);
void updateChecker(Input *input);
void notifyAboutBullet(Input *input, Bullet bullet);

struct Checker {
  Color colors[2];
  int colors_amount;
  int speed;
};

struct Door {
  bool locked;
  int checkers[8];
};
```
