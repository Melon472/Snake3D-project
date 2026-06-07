#pragma once
#ifndef CAMERA_H
#define CAMERA_H

void initCamera();
void applyCameraTransform();
void registerCameraCallbacks();
void cameraMouseButton(int button, int state, int x, int y);
void cameraMouseMotion(int x, int y);

#endif // CAMERA_H