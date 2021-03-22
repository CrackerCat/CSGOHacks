import time
import keyboard
import pymem.process
from pymem import Pymem
from offset import Offset

def main():
	
	# Load process and client module	
	csgo = Pymem('csgo.exe')
	client = pymem.process.module_from_name(csgo.process_handle, 'client.dll').lpBaseOfDll

	print(f'Process found: {csgo.process_id}, Client module: {client}')

	# Try to find player entity in memory and run it until player found
	player = csgo.read_int(client+Offset.player)
	if not player:
		while not player:
			player = csgo.read_int(client+Offset.player)

	# Run the code for every frame of the game
	while True:
		flag = csgo.read_int(player+Offset.flags)
		if keyboard.is_pressed('space') and (flag & 1):
			csgo.write_int(client + Offset.jump, 6)

if __name__ == '__main__':
	main()