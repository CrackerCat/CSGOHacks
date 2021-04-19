#include <iostream>
#include "triggerbot.hpp"
#include "MemMan.hpp"
#include "csgo.hpp"

using namespace hazedumper::netvars;
using namespace hazedumper::signatures;

bool triggerBotIsOn = true;

void handleTriggerBot() {
	if (GetAsyncKeyState(VK_F3) & 1) {
		triggerBotIsOn = !triggerBotIsOn;
	}

	if (triggerBotIsOn) {
		int crosshair = MemClass.read<int>(player + m_iCrosshairId);
		int myTeam = MemClass.read<int>(player + m_iTeamNum);
		uint32_t entity = MemClass.read<uint32_t>(module + dwEntityList + (crosshair-1) * 0x10);
		int team = MemClass.read<int>(entity + m_iTeamNum);
		int health = MemClass.read<int>(entity + m_iHealth);
		if (myTeam != team && health > 0) {
			MemClass.write<int>(module + dwForceAttack, 5);
			Sleep(20);
			MemClass.write<int>(module + dwForceAttack, 4);
		}
	};
}