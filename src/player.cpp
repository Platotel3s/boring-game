#include "player.h"
#include <iostream>

Player::Player() {
  camera.position = { 0.0f, 1.8f, 4.0f };
  camera.target = { 0.0f, 1.8f, 0.0f };
  camera.up = { 0.0f, 1.0f, 0.0f };
  camera.fovy = 75.0f;
  camera.projection = CAMERA_PERSPECTIVE;

  speed = 5.0f;
  sensitivity = 0.003f;
  velocity = { 0 };
  isGrounded = true;
  jumpForce = 7.0f;
  gravity = 15.0f;

  DisableCursor();
}

void Player::Update(float deltaTime) {
  ProcessMovement(deltaTime);
  ProcessMouseLook();
  ApplyGravity(deltaTime);
  camera.position = Vector3Add(camera.position, 
                               Vector3Scale(velocity, deltaTime));
  if (camera.position.y < 1.8f) {
    camera.position.y = 1.8f;
    velocity.y = 0;
    isGrounded = true;
  }
}

void Player::ProcessMovement(float deltaTime) {
  Vector3 move = { 0 };
  if (IsKeyDown(KEY_W)) move.z += 1;
  if (IsKeyDown(KEY_S)) move.z -= 1;
  if (IsKeyDown(KEY_A)) move.x -= 1;
  if (IsKeyDown(KEY_D)) move.x += 1;
  if (IsKeyPressed(KEY_SPACE) && isGrounded) {
    velocity.y = jumpForce;
    isGrounded = false;
  }
  float currentSpeed = speed;
  if (IsKeyDown(KEY_LEFT_SHIFT)) currentSpeed *= 1.8f;
  if (Vector3Length(move) > 0) {
    move = Vector3Normalize(move);
  }
  Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
  forward.y = 0;
  Vector3 right = Vector3CrossProduct(forward, camera.up);
  Vector3 movement = Vector3Add(
    Vector3Scale(right, move.x * currentSpeed),
    Vector3Scale(forward, move.z * currentSpeed)
  );
  velocity.x = movement.x;
  velocity.z = movement.z;
}

void Player::ProcessMouseLook() {
  Vector2 mouseDelta = GetMouseDelta();
  Vector3 forward = Vector3Subtract(camera.target, camera.position);
  float yaw = atan2(forward.z, forward.x) + mouseDelta.x * sensitivity;
  static float pitch = 0;
  pitch -= mouseDelta.y * sensitivity;
  pitch = Clamp(pitch, -PI/2 + 0.1f, PI/2 - 0.1f);
  forward.x = cos(yaw) * cos(pitch);
  forward.y = sin(pitch);
  forward.z = sin(yaw) * cos(pitch);

  camera.target = Vector3Add(camera.position, 
                             Vector3Scale(Vector3Normalize(forward), 10.0f));
}

void Player::ApplyGravity(float deltaTime) {
  if (!isGrounded) {
    velocity.y -= gravity * deltaTime;
  }
}

void Player::Reset() {
  camera.position = { 0.0f, 1.8f, 4.0f };
  camera.target = { 0.0f, 1.8f, 0.0f };
  velocity = { 0 };
  isGrounded = true;
}
