#include <Windows.h>
#include <iostream>
#include "MemMan.h"
#include "Offset.h"

int bhop() {

	MemMan MemClass;
	offset offsets;
	variables val;

	int proc = MemClass.get_process(L"csgo.exe");
	val.module = MemClass.get_module(proc, L"client.dll");

	val.player = MemClass.read<uintptr_t>(val.module + offsets.player);
	if(val.player == NULL)
		while(val.player == NULL)
			val.player = MemClass.read<uintptr_t>(val.module + offsets.player);

	while (true) {
		int flag = MemClass.read<BYTE>(val.player+offsets.flags);
		if (GetAsyncKeyState(VK_SPACE) && flag & (1 << 0)) {
			MemClass.write<uintptr_t>(val.module + offsets.jump, 6);
		}
		Sleep(1);
	}
	
	return 0;
}