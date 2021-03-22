#include <Windows.h>
#include <iostream>
#include "MemMan.h"
#include "Offset.h"

int main() {

	MemMan MemClass;
	offset offsets;
	variables val;
	
	int csgo = MemClass.get_process(L"csgo.exe");
	val.module = MemClass.get_module(csgo, L"client.dll");
	val.player = MemClass.read<DWORD>(val.module + offsets.player);

	if(val.player == NULL)
		while(val.player == NULL)
			val.player = MemClass.read<DWORD>(val.module + offsets.player);

	while (true) {
		DWORD glowObject = MemClass.read<DWORD>(val.module + offsets.glowObjectManager);
		int myTeam = MemClass.read<int>(val.player + offsets.team);

		for (short int i = 0; i < 64; i++) {
			DWORD entity = MemClass.read<DWORD>(val.module + offsets.entityList + (i * 0x10));
			if (entity != NULL) {

				int entityTeam = MemClass.read<int>(entity + offsets.team);
				int glowIndex = MemClass.read<int>(entity + offsets.glowIndex);
				int health = MemClass.read <int> (entity + offsets.health);

				if (myTeam == entityTeam) {
					MemClass.write<float>(glowObject + ((glowIndex * 0x38) + 0xC), 1);
					MemClass.write<float>(glowObject + ((glowIndex * 0x38) + 0x10), 0.7);
				} else {
					MemClass.write<float>(glowObject + ((glowIndex *0x38) + 0x4), (100-health)/100.0);
					MemClass.write<float>(glowObject + ((glowIndex *0x38) + 0x8), health/100.0);
					MemClass.write<float>(glowObject + ((glowIndex * 0x38) + 0x10), 1);
				}
				MemClass.write<bool>(glowObject + ((glowIndex * 0x38) + 0x24), true);
			}
		}
		Sleep(1);
	}
	
	return 0;
}