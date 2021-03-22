import time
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
		# find glow object manager
		glow = csgo.read_int(client+Offset.glow)
		my_team = csgo.read_int(player+Offset.team)
		# loop through game entities which also contains our allies and enemies
		for i in range(64):
			entity = csgo.read_int(client+Offset.entity_list+(i*0x10))
			if entity:
				entity_team = csgo.read_int(entity+Offset.team)
				glow_index = csgo.read_int(entity+Offset.glow_index)
				health = csgo.read_int(entity+Offset.health)
				# apply glow for our allies and enemies
				# for enemies apply color by their health
				if my_team == entity_team:
					# blue glow offset
					csgo.write_float(glow+((glow_index*0x38)+0xC), 1.0)
					# alpha glow offset
					csgo.write_float(glow+((glow_index*0x38)+0x10), 0.7)
				else:
					# red glow offset
					csgo.write_float(glow+((glow_index*0x38)+0x4), (100-health)/100.0)
					# green glow offset
					csgo.write_float(glow+((glow_index*0x38)+0x8), health/100.0)
					# alpha glow offset
					csgo.write_float(glow+((glow_index*0x38)+0x10), 1.0)
				csgo.write_char(glow+((glow_index*0x38)+0x25), chr(1))
				



if __name__ == '__main__':
	main()