#pragma once
#include <Windows.h>
#include "MemMan.hpp"

struct GlowStruct {
	BYTE base[4];
	float red;
	float green;
	float blue;
	float alpha;
	BYTE padding[16];
	bool renderWhenOccluded;
	bool renderWhenUnoccluded;
	BYTE fullbloom;
	BYTE padding2[5];
	int glowStyle;
};

struct ClrRender {
	BYTE red, green, blue;
};

extern MemMan MemClass;
extern uintptr_t csgo;
extern uintptr_t module;
extern uintptr_t engine;
extern uintptr_t player;

void handleBrightness();
void handleGlow();