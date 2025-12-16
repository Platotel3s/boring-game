#ifndef WORLD_H
#define WORLD_H

#include "raylib.h"
#include <vector>

struct Wall {
  Vector3 position;
  Vector3 size;
  Color color;
};

class World {
public:
  World();
  void Draw();
  void GenerateRandomWalls(int count);
  bool CheckCollision(Vector3 position, float radius) const;

private:
  std::vector<Wall> walls;
  void GenerateDefaultWalls();
};

#endif
