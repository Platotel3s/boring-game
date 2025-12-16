#include "enemy.h"
#include <iostream>

Enemy::Enemy(Vector3 startPos) {
  position = startPos;
  velocity = {0};
  maxHealth = 100.0f;
  health = maxHealth;
  speed = 2.0f;
  attackRange = 2.0f;
  attackCooldown = 1.0f;
  lastAttackTime = 0.0f;
  isAlive = true;
}

void Enemy::Update(Vector3 playerPos, float deltaTime) {
  if (!isAlive) return;

  MoveTowards(playerPos, deltaTime);

  position = Vector3Add(position, Vector3Scale(velocity, deltaTime));
  position.y = 0;
}

void Enemy::MoveTowards(Vector3 target, float deltaTime) {
  Vector3 direction = Vector3Subtract(target, position);
  direction.y = 0;

  float distance = Vector3Length(direction);

  if (distance > attackRange) {
    direction = Vector3Normalize(direction);
    velocity = Vector3Scale(direction, speed);
  } else {
    velocity = {0, 0, 0};
    float currentTime = GetTime();
    if (currentTime - lastAttackTime >= attackCooldown) {
      lastAttackTime = currentTime;
    }
  }
}

void Enemy::Draw() const {
  if (!isAlive) return;

  DrawCube(position, 1.0f, 2.0f, 1.0f, GetHealthColor());
  DrawCubeWires(position, 1.0f, 2.0f, 1.0f, BLACK);
  float healthPercent = health / maxHealth;
  Vector3 healthBarPos = {position.x, position.y + 2.5f, position.z};

  DrawCube(healthBarPos, 1.0f, 0.1f, 0.1f, DARKGRAY);
  DrawCube({healthBarPos.x - 0.5f + healthPercent * 0.5f, healthBarPos.y, healthBarPos.z}, 
           healthPercent, 0.1f, 0.1f, RED);
}
void Enemy::Draw(const Camera3D& camera) const {
  if (!isAlive) return;
  DrawCube(position, 1.0f, 2.0f, 1.0f, GetHealthColor());
  DrawCubeWires(position, 1.0f, 2.0f, 1.0f, BLACK);
}

void Enemy::TakeDamage(float damage) {
  health -= damage;
  std::cout << "Enemy hit! Health: " << health << std::endl;

  if (health <= 0) {
    isAlive = false;
    std::cout << "Enemy defeated!" << std::endl;
  }
}

bool Enemy::CanAttack(Vector3 playerPos) const {
  if (!isAlive) return false;

  float distance = Vector3Distance(position, playerPos);
  float currentTime = GetTime();

  return distance <= attackRange && 
  (currentTime - lastAttackTime) >= attackCooldown;
}

void Enemy::Reset() {
  health = maxHealth;
  isAlive = true;
  position = (Vector3){
    static_cast<float>(GetRandomValue(-10, 10)),
    0.0f,
    static_cast<float>(GetRandomValue(-10, 10))
  };
  lastAttackTime = 0.0f;
}

Color Enemy::GetHealthColor() const {
  float healthPercent = health / maxHealth;

  if (healthPercent > 0.7f) return GREEN;
  if (healthPercent > 0.3f) return YELLOW;
  return RED;
}
