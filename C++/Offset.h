#include <Windows.h>

struct offset {
	DWORD player = 0xD8C2CC;
	DWORD entityList = 0x4DA3FA4;
	DWORD team = 0xF4;
	DWORD glowObjectManager = 0x52EC598;
	DWORD glowIndex = 0xA438;
	DWORD health = 0x100;
	DWORD jump = 0x524DF04;
	DWORD flags = 0x104;

};

struct variables {
	DWORD player;
	DWORD module;
};