#include <iostream>
#include <Windows.h>
#include "MemMan.hpp"
#include "csgo.hpp"
#include "bhop.hpp"

using namespace std;
using namespace hazedumper::netvars;
using namespace hazedumper::signatures;

bool bhopIsOn = true;

bool isPlayerMoving() {
	PlayerVector playerVec = MemClass.read<PlayerVector>(player + m_vecVelocity);
	return playerVec.x + playerVec.y + playerVec.z != 0;
}

void handleBhop() {
	if (GetAsyncKeyState(VK_NUMPAD1) & 1) {
		bhopIsOn = !bhopIsOn;
	}

	if (bhopIsOn) {
		if (isPlayerMoving()) {
			int flag = MemClass.read<int>(player + m_fFlags);
			if ( flag & (1 << 0) && GetAsyncKeyState(VK_SPACE)) {
				MemClass.write<int>(module + dwForceJump, 6);
			}
		}
	}
}