#ifndef WEAPON_H
#define WEAPON_H

#include "raylib.h"
#include "raymath.h"
#include <vector>

struct Bullet {
  Vector3 position;
  Vector3 direction;
  float speed;
  float lifetime;
  bool active;
};

class Weapon {
public:
  float range;
  float damage;
  float fireRate;
  float lastShotTime;
  int ammo;
  int maxAmmo;
  bool autoFire;

  std::vector<Bullet> bullets;

  Weapon();
  void Shoot(const Camera3D& camera);
  void Update(float deltaTime);
  void Draw(const Camera3D& camera);
  bool CheckHit(Vector3 targetPos, const Camera3D& camera);
  void Reload();

private:
  void CreateBullet(const Camera3D& camera);
  void DrawWeaponModel(const Camera3D& camera);
};

#endif
