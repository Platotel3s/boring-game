#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "raymath.h"

class Player {
public:
  Camera3D camera;
  Vector3 velocity;
  float speed;
  float sensitivity;
  bool isGrounded;
  float jumpForce;
  float gravity;

  Player();
  void Update(float deltaTime);
  void Reset();
  Vector3 GetPosition() const { return camera.position; }

private:
  void ProcessMovement(float deltaTime);
  void ProcessMouseLook();
  void ApplyGravity(float deltaTime);
};

#endif
