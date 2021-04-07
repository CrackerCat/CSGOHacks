#include <Windows.h>
#include <iostream>
#include "MemMan.h"
#include "csgo.hpp"

using namespace std;
using namespace hazedumper::netvars;
using namespace hazedumper::signatures;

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

int main() {

	MemMan MemClass;

	int csgo = MemClass.get_process(L"csgo.exe");
	uintptr_t module = MemClass.get_module(csgo, L"client.dll");
	uintptr_t engine = MemClass.get_module(csgo, L"engine.dll");
	cout << "Process found: " << csgo << ", Client module: " << module << ", Engine module: " << engine << endl;

	float brightness = 5;
	uint32_t ptr = MemClass.read<uint32_t>(engine + model_ambient_min);
	ptr = *(int*)&brightness ^ ptr;
	MemClass.write<uint32_t>(engine + model_ambient_min, ptr);

	uintptr_t player = NULL;
	while (player == NULL)
		player = MemClass.read<uint32_t>(module + dwLocalPlayer);

	bool espIsOn = true;


	while (true) {

		if (GetAsyncKeyState(VK_NUMPAD0) & 1) {
			espIsOn = !espIsOn;
		}

		if (espIsOn) {
			uint32_t glowObject = MemClass.read<uint32_t>(module + dwGlowObjectManager);
			int myTeam = MemClass.read<int>(player + m_iTeamNum);

			for (short int i = 0; i < 64; i++) {
				uint32_t entity = MemClass.read<uint32_t>(module + dwEntityList + (i * 0x10));
				if (entity != NULL) {

					int entityTeam = MemClass.read<int>(entity + m_iTeamNum);
					int glowIndex = MemClass.read<int>(entity + m_iGlowIndex);
					int health = MemClass.read <int>(entity + m_iHealth);
					bool isDefusing = MemClass.read<bool>(entity + m_bIsDefusing);

					GlowStruct entityGlow = MemClass.read<GlowStruct>(glowObject + (glowIndex * 0x38));
					ClrRender entityClr = MemClass.read<ClrRender>(entity + m_clrRender);

					if (isDefusing) {
						entityGlow.red = 1;
						entityGlow.green = 1;
						entityGlow.blue = 1;
					}
					else if (myTeam == entityTeam) {
						entityGlow.blue = 1;
						entityClr.blue = 255;
						entityClr.red = 0;
					}
					else {
						entityGlow.red = (100 - health) / 100.0;
						entityGlow.green = health / 100.0;
						entityClr.blue = 0;
						entityClr.red = 255;
					}
					entityClr.green = 0;
					entityGlow.alpha = 1;
					entityGlow.renderWhenOccluded = true;
					entityGlow.renderWhenUnoccluded = false;
					MemClass.write<GlowStruct>(glowObject + (glowIndex * 0x38), entityGlow);
					MemClass.write<ClrRender>(entity + m_clrRender, entityClr);
				}
			}
		}
	}

	return 0;
}