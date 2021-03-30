#include <Windows.h>
#define size_t 32

struct offset {
	uintptr_t player = 0xD8C2CC;
	uintptr_t entityList = 0x4DA3F5C;
	uintptr_t team = 0xF4;
	uintptr_t glowObjectManager = 0x52EC550;
	uintptr_t glowIndex = 0xA438;
	uintptr_t health = 0x100;
	uintptr_t jump = 0x524DEBC;
	uintptr_t flags = 0x104;

};

struct variables {
	uintptr_t player;
	uintptr_t module;
};