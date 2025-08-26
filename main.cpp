#include <iostream>
#include <vector>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
//The CHIP - 8 interpreter provides two programmable timers, the delay timer and the sound timer.
//Similar to a data register, a timer can be loaded with an unsigned 8 - bit value;
uint8_t delay;
uint8_t  sound;
// display
bool display[64][32] = { false };
// 16 8-bit general-purpose registers
// address register I
unsigned short I;
unsigned short registers[16] = { 0 };
unsigned short stack[16] = { 0 };    // Typically 16 levels of nesting
unsigned short* sp = &stack[0];            // Stack pointer (8-bit)
bool sound_timer;
// CHIP-8 has 4KB of memory
uint8_t memory[4096] = { 0 };
//CHIP - 8 programs should be loaded into memory starting at address 0x200. The memory addresses 0x000 to 0x1FF are reserved for the CHIP - 8 interpreter.
unsigned short start_address = 0x200;
// program counter
unsigned short pc = 0;
// Sets all values in the display array to false.
void clear_display(bool display[64][32]) {
	// Iterate through each column of the display array.
	for (int y = 0; y < 32; ++y) {
		// For each column, iterate through each row.
		for (int x = 0; x < 64; ++x) {
			// Set the value at the current position to false.
			display[x][y] = false;
		}
	}
}
std::vector<std::uint8_t> read_rom(const std::string& fileName) {
	std::ifstream infile(fileName, std::ios_base::binary);
	if (!infile) {
		std::cerr << "Error: Could not open file " << fileName << std::endl;
		return {};
	}
	// Get file size
	infile.seekg(0, std::ios::end);
	size_t fileSize = infile.tellg();
	infile.seekg(0, std::ios::beg);

	// Read entire file
	std::vector<std::uint8_t> buffer(fileSize);
	infile.read(reinterpret_cast<char*>(buffer.data()), fileSize);
	return buffer;
}
void read_instruction(unsigned short opcode) {
	unsigned short first_nibble = (opcode & 0xF000) >> 12;
	unsigned short X = (opcode & 0x0F00) >> 8;
	unsigned short Y = (opcode & 0x00F0) >> 4;
	unsigned short N = opcode & 0x000F;
	unsigned short NN = opcode & 0x00FF;
	unsigned short NNN = opcode & 0x0FFF;
	switch (first_nibble) {
	case 0x0:
		clear_display(display);
		break;
	case 0x3:
		if (registers[X] == NN) {
			pc += 2;
			break;
		}
		else {
			break;
		}
		break;
	case 0xA:
		I = NNN;
		break;
	case 0xB:
		registers[X] = 0x111 & NN;
		break;
		//Cxkk - RND Vx, byte
		//	Set Vx = random byte AND kk.The interpreter generates a random number from 0 to 255, which is then
		//	ANDed with the value kk.The results are stored in Vx.See instruction 8xy2 for more information on AND.
	case 0x6:
		registers[X] = NN;
		std::cout << "Load " << NN << " To register V" << X << std::endl;
		std::cout << registers[X] << std::endl;
		break;
	case 0xD:
	}
}

int main() {

	std::vector<std::uint8_t> rom_bytes = read_rom("file path");
	size_t counter = 0;
	while (true) {
		unsigned short opcode = (rom_bytes[pc] << 8) | rom_bytes[pc + 1];
		read_instruction(opcode);
		pc += 2;
		std::cout << "Pc: " << pc;
	}
	return 0;
}
