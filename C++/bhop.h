#pragma once

struct PlayerVector {
	float x, y, z;
};

extern MemMan MemClass;
extern uintptr_t module;
extern uintptr_t player;

void handleBhop();