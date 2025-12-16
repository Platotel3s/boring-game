#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "raymath.h"

class Enemy {
public:
  Vector3 position;
  Vector3 velocity;
  float health;
  float maxHealth;
  float speed;
  float attackRange;
  float attackCooldown;
  float lastAttackTime;
  bool isAlive;

  Enemy(Vector3 startPos);
  void Update(Vector3 playerPos, float deltaTime);
  void Draw() const;                  
  void Draw(const Camera3D& camera) const; 

  void TakeDamage(float damage);
  bool IsAlive() const { return isAlive; }
  bool CanAttack(Vector3 playerPos) const;
  void Reset();

  Color GetHealthColor() const;

private:
  void MoveTowards(Vector3 target, float deltaTime);
};

#endif
