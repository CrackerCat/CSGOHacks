#include <Windows.h>
#include <iostream>
#include "MemMan.h"
#include "csgo.hpp"

using namespace std;
using namespace hazedumper::netvars;
using namespace hazedumper::signatures;

int bhop() {

	MemMan MemClass;

	int proc = MemClass.get_process(L"csgo.exe");
	uintptr_t module = MemClass.get_module(proc, L"client.dll");

	uintptr_t player = NULL;
	while(player == NULL)
		player = MemClass.read<uintptr_t>(module + dwLocalPlayer);

	while (true) {
		int flag = MemClass.read<BYTE>(m_fFlags);
		if (GetAsyncKeyState(VK_SPACE) && flag & (1 << 0)) {
			MemClass.write<uintptr_t>(module + dwForceJump, 6);
		}
		Sleep(1);
	}
	
	return 0;
}