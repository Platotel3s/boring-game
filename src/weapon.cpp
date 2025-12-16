#include "weapon.h"
#include <iostream>
#include <algorithm>

Weapon::Weapon() {
  range = 100.0f;
  damage = 25.0f;
  fireRate = 0.2f;
  lastShotTime = 0.0f;
  ammo = 30;
  maxAmmo = 30;
  autoFire = true;
}

void Weapon::Shoot(const Camera3D& camera) {
  float currentTime = GetTime();
  if (currentTime - lastShotTime < fireRate || ammo <= 0) {
    return;
  }
  Bullet bullet;
  Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
  bullet.position = Vector3Add(camera.position, Vector3Scale(forward, 1.0f));
  bullet.direction = forward;
  bullet.speed = 100.0f;
  bullet.lifetime = 2.0f;
  bullet.active = true;
  bullets.push_back(bullet);
  ammo--;
  lastShotTime = currentTime;
  std::cout << "Bullet fired! Ammo: " << ammo << std::endl;
}

void Weapon::Update(float deltaTime) {
  for (auto& bullet : bullets) {
    if (bullet.active) {
      bullet.position = Vector3Add(bullet.position, 
                                   Vector3Scale(bullet.direction, bullet.speed * deltaTime));
      bullet.lifetime -= deltaTime;

      if (bullet.lifetime <= 0) {
        bullet.active = false;
      }
    }
  }
  bullets.erase(
    std::remove_if(bullets.begin(), bullets.end(),
                   [](const Bullet& b) { return !b.active; }),
    bullets.end()
  );
  if (ammo <= 0 && bullets.empty()) {
    Reload();
  }
}

void Weapon::Draw(const Camera3D& camera) {
  Vector3 weaponPos = camera.position;
  Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
  Vector3 right = Vector3CrossProduct(forward, camera.up);
  Vector3 up = Vector3CrossProduct(right, forward);
  weaponPos = Vector3Add(weaponPos, Vector3Scale(right, 0.5f));
  weaponPos = Vector3Add(weaponPos, Vector3Scale(up, -0.5f));
  weaponPos = Vector3Add(weaponPos, Vector3Scale(forward, 1.0f));
  DrawCube(weaponPos, 0.3f, 0.1f, 0.5f, DARKGRAY);
  DrawCubeWires(weaponPos, 0.3f, 0.1f, 0.5f, BLACK);
  for (const auto& bullet : bullets) {
    if (bullet.active) {
      DrawSphere(bullet.position, 0.1f, YELLOW);
    }
  }
}

bool Weapon::CheckHit(Vector3 targetPos, const Camera3D& camera) {
  Ray ray = GetMouseRay({GetScreenWidth()/2.0f, GetScreenHeight()/2.0f}, camera);
  RayCollision collision = GetRayCollisionSphere(ray, targetPos, 1.0f);

  return collision.hit && collision.distance <= range;
}

void Weapon::Reload() {
  std::cout << "Reloading..." << std::endl;
  ammo = maxAmmo;
}
