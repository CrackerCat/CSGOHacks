#include <iostream>
#include <Windows.h>
#include "MemMan.hpp"
#include "csgo.hpp"
#include "wallhack.hpp"
#include "triggerbot.hpp"
#include "bhop.hpp"

using namespace std;
using namespace hazedumper::netvars;
using namespace hazedumper::signatures;

MemMan MemClass;
uintptr_t csgo;
uintptr_t module;
uintptr_t engine;
uintptr_t player;

int main() {

	csgo = MemClass.get_process(L"csgo.exe");
	module = MemClass.get_module(csgo, L"client.dll");
	engine = MemClass.get_module(csgo, L"engine.dll");
	
	cout << "Process found: " << csgo << ", Client module: " << module << ", Engine module: " << engine << endl;
	
	while (player == NULL)
		player = MemClass.read<uint32_t>(module + dwLocalPlayer);

	handleBrightness();

	while (true) {
		handleGlow();
		handleBhop();
		handleTriggerBot();
	}

	return 0;
}