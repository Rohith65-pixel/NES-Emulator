#include "olc6502.h"
#include "Bus.h"
#include <vector>

olc6502::olc6502() {
    using a = olc6502;
	lookup = 
	{
		{ "BRK", &a::BRK, &a::IMM, 7 },{ "ORA", &a::ORA, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "ORA", &a::ORA, &a::ZP0, 3 },{ "ASL", &a::ASL, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PHP", &a::PHP, &a::IMP, 3 },{ "ORA", &a::ORA, &a::IMM, 2 },{ "ASL", &a::ASL, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ABS, 4 },{ "ASL", &a::ASL, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BPL", &a::BPL, &a::REL, 2 },{ "ORA", &a::ORA, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ZPX, 4 },{ "ASL", &a::ASL, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLC", &a::CLC, &a::IMP, 2 },{ "ORA", &a::ORA, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "ORA", &a::ORA, &a::ABX, 4 },{ "ASL", &a::ASL, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "JSR", &a::JSR, &a::ABS, 6 },{ "AND", &a::AND, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "BIT", &a::BIT, &a::ZP0, 3 },{ "AND", &a::AND, &a::ZP0, 3 },{ "ROL", &a::ROL, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PLP", &a::PLP, &a::IMP, 4 },{ "AND", &a::AND, &a::IMM, 2 },{ "ROL", &a::ROL, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "BIT", &a::BIT, &a::ABS, 4 },{ "AND", &a::AND, &a::ABS, 4 },{ "ROL", &a::ROL, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BMI", &a::BMI, &a::REL, 2 },{ "AND", &a::AND, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "AND", &a::AND, &a::ZPX, 4 },{ "ROL", &a::ROL, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SEC", &a::SEC, &a::IMP, 2 },{ "AND", &a::AND, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "AND", &a::AND, &a::ABX, 4 },{ "ROL", &a::ROL, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "RTI", &a::RTI, &a::IMP, 6 },{ "EOR", &a::EOR, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "EOR", &a::EOR, &a::ZP0, 3 },{ "LSR", &a::LSR, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PHA", &a::PHA, &a::IMP, 3 },{ "EOR", &a::EOR, &a::IMM, 2 },{ "LSR", &a::LSR, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "JMP", &a::JMP, &a::ABS, 3 },{ "EOR", &a::EOR, &a::ABS, 4 },{ "LSR", &a::LSR, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BVC", &a::BVC, &a::REL, 2 },{ "EOR", &a::EOR, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "EOR", &a::EOR, &a::ZPX, 4 },{ "LSR", &a::LSR, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLI", &a::CLI, &a::IMP, 2 },{ "EOR", &a::EOR, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "EOR", &a::EOR, &a::ABX, 4 },{ "LSR", &a::LSR, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "RTS", &a::RTS, &a::IMP, 6 },{ "ADC", &a::ADC, &a::IZX, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 3 },{ "ADC", &a::ADC, &a::ZP0, 3 },{ "ROR", &a::ROR, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "PLA", &a::PLA, &a::IMP, 4 },{ "ADC", &a::ADC, &a::IMM, 2 },{ "ROR", &a::ROR, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "JMP", &a::JMP, &a::IND, 5 },{ "ADC", &a::ADC, &a::ABS, 4 },{ "ROR", &a::ROR, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BVS", &a::BVS, &a::REL, 2 },{ "ADC", &a::ADC, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "ADC", &a::ADC, &a::ZPX, 4 },{ "ROR", &a::ROR, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SEI", &a::SEI, &a::IMP, 2 },{ "ADC", &a::ADC, &a::ABY, 4 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "ADC", &a::ADC, &a::ABX, 4 },{ "ROR", &a::ROR, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "???", &a::NOP, &a::IMP, 2 },{ "STA", &a::STA, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "STY", &a::STY, &a::ZP0, 3 },{ "STA", &a::STA, &a::ZP0, 3 },{ "STX", &a::STX, &a::ZP0, 3 },{ "???", &a::XXX, &a::IMP, 3 },{ "DEY", &a::DEY, &a::IMP, 2 },{ "???", &a::NOP, &a::IMP, 2 },{ "TXA", &a::TXA, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "STY", &a::STY, &a::ABS, 4 },{ "STA", &a::STA, &a::ABS, 4 },{ "STX", &a::STX, &a::ABS, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "BCC", &a::BCC, &a::REL, 2 },{ "STA", &a::STA, &a::IZY, 6 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "STY", &a::STY, &a::ZPX, 4 },{ "STA", &a::STA, &a::ZPX, 4 },{ "STX", &a::STX, &a::ZPY, 4 },{ "???", &a::XXX, &a::IMP, 4 },{ "TYA", &a::TYA, &a::IMP, 2 },{ "STA", &a::STA, &a::ABY, 5 },{ "TXS", &a::TXS, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 5 },{ "???", &a::NOP, &a::IMP, 5 },{ "STA", &a::STA, &a::ABX, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "???", &a::XXX, &a::IMP, 5 },
		{ "LDY", &a::LDY, &a::IMM, 2 },{ "LDA", &a::LDA, &a::IZX, 6 },{ "LDX", &a::LDX, &a::IMM, 2 },{ "???", &a::XXX, &a::IMP, 6 },{ "LDY", &a::LDY, &a::ZP0, 3 },{ "LDA", &a::LDA, &a::ZP0, 3 },{ "LDX", &a::LDX, &a::ZP0, 3 },{ "???", &a::XXX, &a::IMP, 3 },{ "TAY", &a::TAY, &a::IMP, 2 },{ "LDA", &a::LDA, &a::IMM, 2 },{ "TAX", &a::TAX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "LDY", &a::LDY, &a::ABS, 4 },{ "LDA", &a::LDA, &a::ABS, 4 },{ "LDX", &a::LDX, &a::ABS, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "BCS", &a::BCS, &a::REL, 2 },{ "LDA", &a::LDA, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 5 },{ "LDY", &a::LDY, &a::ZPX, 4 },{ "LDA", &a::LDA, &a::ZPX, 4 },{ "LDX", &a::LDX, &a::ZPY, 4 },{ "???", &a::XXX, &a::IMP, 4 },{ "CLV", &a::CLV, &a::IMP, 2 },{ "LDA", &a::LDA, &a::ABY, 4 },{ "TSX", &a::TSX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 4 },{ "LDY", &a::LDY, &a::ABX, 4 },{ "LDA", &a::LDA, &a::ABX, 4 },{ "LDX", &a::LDX, &a::ABY, 4 },{ "???", &a::XXX, &a::IMP, 4 },
		{ "CPY", &a::CPY, &a::IMM, 2 },{ "CMP", &a::CMP, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "CPY", &a::CPY, &a::ZP0, 3 },{ "CMP", &a::CMP, &a::ZP0, 3 },{ "DEC", &a::DEC, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "INY", &a::INY, &a::IMP, 2 },{ "CMP", &a::CMP, &a::IMM, 2 },{ "DEX", &a::DEX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 2 },{ "CPY", &a::CPY, &a::ABS, 4 },{ "CMP", &a::CMP, &a::ABS, 4 },{ "DEC", &a::DEC, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BNE", &a::BNE, &a::REL, 2 },{ "CMP", &a::CMP, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "CMP", &a::CMP, &a::ZPX, 4 },{ "DEC", &a::DEC, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "CLD", &a::CLD, &a::IMP, 2 },{ "CMP", &a::CMP, &a::ABY, 4 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "CMP", &a::CMP, &a::ABX, 4 },{ "DEC", &a::DEC, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
		{ "CPX", &a::CPX, &a::IMM, 2 },{ "SBC", &a::SBC, &a::IZX, 6 },{ "???", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "CPX", &a::CPX, &a::ZP0, 3 },{ "SBC", &a::SBC, &a::ZP0, 3 },{ "INC", &a::INC, &a::ZP0, 5 },{ "???", &a::XXX, &a::IMP, 5 },{ "INX", &a::INX, &a::IMP, 2 },{ "SBC", &a::SBC, &a::IMM, 2 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::SBC, &a::IMP, 2 },{ "CPX", &a::CPX, &a::ABS, 4 },{ "SBC", &a::SBC, &a::ABS, 4 },{ "INC", &a::INC, &a::ABS, 6 },{ "???", &a::XXX, &a::IMP, 6 },
		{ "BEQ", &a::BEQ, &a::REL, 2 },{ "SBC", &a::SBC, &a::IZY, 5 },{ "???", &a::XXX, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 8 },{ "???", &a::NOP, &a::IMP, 4 },{ "SBC", &a::SBC, &a::ZPX, 4 },{ "INC", &a::INC, &a::ZPX, 6 },{ "???", &a::XXX, &a::IMP, 6 },{ "SED", &a::SED, &a::IMP, 2 },{ "SBC", &a::SBC, &a::ABY, 4 },{ "NOP", &a::NOP, &a::IMP, 2 },{ "???", &a::XXX, &a::IMP, 7 },{ "???", &a::NOP, &a::IMP, 4 },{ "SBC", &a::SBC, &a::ABX, 4 },{ "INC", &a::INC, &a::ABX, 7 },{ "???", &a::XXX, &a::IMP, 7 },
	};
}

olc6502::~olc6502() {
    
}

// - opcode stores the instruction byte.
// - lookup tells us which functions to execute.
// - addrmode calculates where the operand is.
// - operate performs the actual instruction.
// - cycles tracks how many clock cycles remain.
void olc6502::clock() {
    if(cycles == 0) {
		opcode = read(pc);
		pc++;

		cycles = lookup[opcode].cycles;

		uint8_t additonal_cycle1 = (this->*lookup[opcode].addrmode)();
		uint8_t additonal_cycle2 = (this->*lookup[opcode].operate)();

		cycles += (additonal_cycle1 & additonal_cycle2);
	}
	cycles--;
}

uint8_t olc6502::read(uint16_t addr) {
    return olc6502::bus->read(addr,false);
}

void olc6502::write(uint16_t addr, uint8_t data) {
    olc6502::bus->write(addr,data);
}

uint8_t olc6502::GetFlag(FLAGS56502 f) {
    return status & f;
}

void olc6502::SetFlag(FLAGS56502 f,bool v) {
	if(v)
    	status |= f;
	else
		status &= ~f;
}

//addressing modes

//INX
uint8_t olc6502::IMP() {
	fetched = a;
	return 0;
}

//LDA #$25
uint8_t olc6502::IMM() {
	addr_abs = pc;
	pc++;
	return 0;
}

//LDA $41
uint8_t olc6502::ZP0() {
	addr_abs = read(pc);
	pc++;
	addr_abs &= 0x00FF;
	return 0;
}

//LDA $42,X
//$42 + X into LDA
uint8_t olc6502::ZPX() {
	addr_abs = read(pc) + x;
	pc++;
	addr_abs &= 0x00FF;
	return 0;
}

uint8_t olc6502::ZPY() {
	addr_abs = read(pc) + y;
	pc++;
	addr_abs &= 0x00FF;
	return 0;
}

//     hhll
//STA $4016
//$16 $40 (ll hh)in machine code
uint8_t olc6502::ABS() {
	uint16_t low_byte = read(pc);
	pc++;

	uint16_t high_byte = read(pc);
	pc++;

	addr_abs = (high_byte << 8) | low_byte;
	return 0;
}

//     hhll
//LDA $2000,X
uint8_t olc6502::ABX() {
	uint16_t low_byte = read(pc);
	pc++;

	uint16_t high_byte = read(pc);
	pc++;

	addr_abs = (high_byte << 8) | low_byte;
	addr_abs += x;

	if((addr_abs & 0xFF00) != (high_byte << 8))
		return 1;

	return 0;
}

//     hhll
//LDA $2000,Y
uint8_t olc6502::ABY() {
	uint16_t low_byte = read(pc);
	pc++;

	uint16_t high_byte = read(pc);
	pc++;

	addr_abs = (high_byte << 8) | low_byte;
	addr_abs += y;

	if((addr_abs & 0xFF00) != (high_byte << 8))
		return 1;

	return 0;
}

// JMP ($1000)
// (read($1001) << 8) | read($1000)
//handle bug too
uint8_t olc6502::IND() {
	uint16_t ptr_low = read(pc);
	pc++;

	uint16_t ptr_high = read(pc);
	pc++;

	uint16_t ptr = (ptr_high << 8) | ptr_low;

	if(ptr_low == 0x00FF)
		addr_abs = (read(ptr & 0xFF00) << 8) | read(ptr); 
	else
		addr_abs = (read(ptr + 1) << 8) | read(ptr);

	return 0;
}

//X = 4, LDA ($20,X)
// $20 + 4 = $24
// $24 = 74,$25 = 20
// $2074
uint8_t olc6502::IZX() {
	uint16_t ptr = read(pc) + x;
	pc++;
	
	uint16_t low_byte = read(ptr & 0xFF);
	uint16_t high_byte = read((ptr + 1) & 0x00F);

	addr_abs = (high_byte << 8) | low_byte;

	return 0;
}

// Y = 5, LDA ($20),Y
//$20 = 00,$21 =30
//$3000 + 5 = $3005
uint8_t olc6502::IZY() {
	uint16_t ptr = read(pc);
	pc++;

	uint16_t low_byte = read(ptr & 0xFF);
	uint16_t high_byte = read((ptr + 1) & 0xFF);

	addr_abs = (high_byte << 8) | low_byte;
	addr_abs += y;

	if((addr_abs & 0xFF00) != (high_byte << 8))
		return 1;

	return 0;
}

uint8_t olc6502::REL() {
	addr_rel = read(pc);
	pc++;

	//if 7th bit is set extend addr_rel to 16 bits
	//when addding offset if addr_rel is negative in 16 bits first 8bits are not in 2s complement so set them
	if (addr_rel & (1 << 7)) {
		addr_rel |= 0xFF00;
	}

	return 0;
}


//Instrctions functions
uint8_t olc6502::fetch() {
	
	if(lookup[opcode].addrmode != &olc6502::IMP) {
		fetched = read(addr_abs);
	}

	return fetched;
}

// AND
uint8_t olc6502::AND() {
	fetch();
	a = a & fetched;

	SetFlag(Z,a == 0x00);
	SetFlag(N,a & (1 << 7));

	return 1;
}

uint8_t olc6502::BCS() {
	if(GetFlag(C)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BCC() {
	if(!GetFlag(C)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BEQ() {
	if(GetFlag(Z)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BMI() {
	if(GetFlag(N)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BNE() {
	if(!GetFlag(Z)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BPL() {
	if(!GetFlag(N)) {
		cycles++;
		
		addr_abs = pc + addr_rel;
		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;

		pc = addr_abs;
	}
	
	return 0;
}

uint8_t olc6502::BIT() {
	fetch();
	uint16_t res = a & fetched;
	SetFlag(N,fetched & N);
	SetFlag(V,fetched & V);
	SetFlag(Z,(res & 0x00FF) == 0x00);

	return 0;
}

uint8_t olc6502::BRK() {
	pc++;
	
	SetFlag(I, 1);
	SetFlag(B, 1);

	write(0x0100 + stkp, (pc >> 8) & 0x00FF);
	stkp--;
	write(0x0100 + stkp, pc & 0x00FF);
	stkp--;
	write(0x0100 + stkp, status);
	stkp--;

	// The B bit's significance is to identify the type of interrupt represented by the status byte saved on the stack.
	SetFlag(B, 0);

	pc = ((uint16_t)read(0xFFFF) << 8) | (uint16_t)read(0xFFFE);
	return 0;
}

//branch if overflow clear
uint8_t olc6502::BVC() {
	if(!GetFlag(V)) {
		cycles++;
		addr_abs = pc + (uint16_t)addr_rel;

		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;
		
		pc = addr_abs;
	}
	return 0;
}

uint8_t olc6502::BVS() {
	if(GetFlag(V)) {
		cycles++;
		addr_abs = pc + (uint16_t)addr_rel;

		if((addr_abs & 0xFF00) != (pc & 0xFF00))
			cycles++;
		
		pc = addr_abs;
	}
	return 0;
}

uint8_t olc6502::CLC() {
	SetFlag(C,false);
	return 0;
}

uint8_t olc6502::CLD() {
	SetFlag(D,false);
	return 0;
}

uint8_t olc6502::CLI() {
	SetFlag(I,false);
	return 0;
}

uint8_t olc6502::CLV() {
	SetFlag(V,false);
	return 0;
}

//compare A
uint8_t olc6502::CMP() {
	fetch();
	uint16_t res = (uint16_t)a - (uint16_t)fetched; 

	SetFlag(C,a >= fetched);
	SetFlag(N,res & 0x0080);
	SetFlag(Z,(res & 0x00FF) == 0x00);

	return 1;
}

// compare X
uint8_t olc6502::CPX() {
	fetch();
	uint16_t res = (uint16_t)x - (uint16_t)fetched; 

	SetFlag(C,x >= fetched);
	SetFlag(N,res & 0x0080);
	SetFlag(Z,(res & 0x00FF) == 0x00);

	return 0;
}

// compare Y
uint8_t olc6502::CPY() {
	fetch();
	uint16_t res = (uint16_t)y - (uint16_t)fetched; 

	SetFlag(C,y >= fetched);
	SetFlag(N,res & 0x0080);
	SetFlag(Z,(res & 0x00FF) == 0x00);

	return 0;
}

//decrement val in addres
uint8_t olc6502::DEC() {
	fetch();
	uint16_t res = (u_int16_t)fetched - 1;
	write(addr_abs,res & 0x00FF);
	SetFlag(N,res == 0x0000);
	SetFlag(Z,res & 0x0080);
	return 0;
}

//decrement X
uint8_t olc6502::DEX() {
	uint16_t res = (u_int16_t)x - 1;
	x = res & 0x00FF;
	SetFlag(Z, x == 0x00);
	SetFlag(N, x & 0x80);
	return 0;
}

//decrement Y
uint8_t olc6502::DEY() {
	uint16_t res = (u_int16_t)y - 1;
	y = res & 0x00FF;
	SetFlag(Z, y == 0x00);
	SetFlag(N, y & 0x80);
	return 0;
}

//Xor A and address(M)
uint8_t olc6502::EOR() {
	fetch();
	a = a ^ fetched;
	SetFlag(Z, a == 0x00);
	SetFlag(N, a & 0x80);
	return 1;
}

//Increment val in addres
uint8_t olc6502::INC() {
	fetch();
	uint16_t res = (uint16_t)fetched + 1;
	write(addr_abs,res & 0x00FF);
	SetFlag(N,res == 0x0000);
	SetFlag(Z,res & 0x0080);
	return 0;
}

// Instruction: Increment X Register
uint8_t olc6502::INX() {
	x++;
	SetFlag(Z, x == 0x00);
	SetFlag(N, x & 0x80);
	return 0;
}

// Increment Y Register
uint8_t olc6502::INY() {
	y++;
	SetFlag(Z, y == 0x00);
	SetFlag(N, y & 0x80);
	return 0;
}

// Instruction: Jump To Address
uint8_t olc6502::JMP() {
	pc = addr_abs;
	return 0;
}

// Instruction: Jump To Sub-Routine
uint8_t olc6502::JSR() {
	pc--; //Because the RTS instruction will increment the restored PC by one.

	write(0x0100 + stkp, (pc >> 8) & 0x00FF);
	stkp--;
	write(0x0100 + stkp, pc & 0x00FF);
	stkp--;

	pc = addr_abs;
	return 0;
}

uint8_t olc6502::LDA() {
	fetch();
	a = fetched;
	SetFlag(N,a & 0x80);
	SetFlag(Z,a == 0x00);
	return 1; //page change needs an extra cycle
}

uint8_t olc6502::LDX() {
	fetch();
	x = fetched;
	SetFlag(N,x & 0x80);
	SetFlag(Z,x == 0x00);
	return 1; //page change needs an extra cycle
}

uint8_t olc6502::LDY() {
	fetch();
	y = fetched;
	SetFlag(N,y & 0x80);
	SetFlag(Z,y == 0x00);
	SetFlag(N,false);
	return 1; //page change needs an extra cycle
}

uint8_t olc6502::LSR() {
	fetch();
	SetFlag(C,fetched & 0x0001);

	uint16_t res = fetched >> 1;
	SetFlag(Z,(res & 0x00FF) == 0x00);
	SetFlag(N,res & 0x0080);

	if(lookup[opcode].addrmode == &olc6502::IMP) {
		a = res & 0x00FF;
	}
	else {
		write(addr_abs,res & 0x00FF);
	}
	return 0;
}

// Arithmetic Shift Left
uint8_t olc6502::ASL()
{
	fetch();
	uint16_t res = (uint16_t)fetched << 1;
	SetFlag(C, (res & 0xFF00) > 0);
	SetFlag(Z, (res & 0x00FF) == 0x00);
	SetFlag(N, res & 0x0080);
	if (lookup[opcode].addrmode == &olc6502::IMP)
		a = res & 0x00FF;
	else
		write(addr_abs, res & 0x00FF);
	return 0;
}

//handle no opcode
uint8_t olc6502::NOP() {
	switch (opcode) {
	case 0x1C:
	case 0x3C:
	case 0x5C:
	case 0x7C:
	case 0xDC:
	case 0xFC:
		return 1;
		break;
	}
	return 0;
}

//bitwise OR
uint8_t olc6502::ORA()
{
	fetch();
	a = a | fetched;
	SetFlag(Z, a == 0x00);
	SetFlag(N, a & 0x80);
	return 1;
}

//overflows happens when u add 2 +ve gives -ve or 2 -ve gives postive
// pos and pos gives neg
// neg and neg gives pos
uint8_t olc6502::ADC() {
	fetch();
	
	uint16_t res = (uint16_t)a + (uint16_t)fetched + (uint16_t)GetFlag(C);

	bool a_sign = a & 0x80;
	bool fetched_sign = fetched & 0x80;
	bool res_sign = res & 0x80;

	SetFlag(N,res & 0x80);
	SetFlag(V,(a_sign ^ res_sign) & ~(a_sign ^ fetched_sign));
	SetFlag(Z,(res & 0x00FF)  == 0x00);
	SetFlag(C,res > 255);

	a = res & 0x00FF;
	return 1;
}

uint8_t olc6502::SBC() {
	fetch();
	
	/*sbc = A - operand - (1 - C)
		  = A + ~operand + 1 - 1 + C
		  = A + ~operand + C
	*/
	uint16_t value = (uint16_t)fetched ^ 0x00FF;//invert fetched 1s complement

	uint16_t res = (uint16_t)a + value + (uint16_t)GetFlag(C);
	
	bool a_sign = a & 0x80;
	bool fetched_sign = fetched & 0x80;
	bool res_sign = res & 0x80;

	SetFlag(N,res & 0x80);
	SetFlag(V,(a_sign ^ res_sign) & (res_sign ^ fetched_sign));
	SetFlag(Z,(res & 0x00FF)  == 0x00);
	SetFlag(C,res > 255);

	return 1;
}

/*
$0100 to $01FF range of stack
Stack grows downward
push a into stack
*/
uint8_t olc6502::PHA() {
	write(0x0100 + stkp,a);
	stkp--;
	return 0;
}

//store top of stack into a
uint8_t olc6502::PLA() {
	stkp++;
	a = read(0x0100 + stkp);
	SetFlag(Z,a == 0);
	SetFlag(N,a & 0x80);
	return 0;
}

uint8_t olc6502::PHP() {
	write(0x0100 + stkp,status | B | U);
	stkp--;
	
	SetFlag(B, 0);
	SetFlag(U, 0);

	return 0;
}

uint8_t olc6502::PLP() {
	stkp++;
	status = read(0x0100 + stkp);
	SetFlag(U,true);

	return 0;
}

uint8_t olc6502::ROL() {
	fetch();
	uint8_t res = (uint16_t)(fetched << 1) | GetFlag(C);
	SetFlag(C, res & 0xFF00);
	SetFlag(Z, (res & 0x00FF) == 0x0000);
	SetFlag(N, res & 0x0080);
	if (lookup[opcode].addrmode == &olc6502::IMP)
		a = res & 0x00FF;
	else
		write(addr_abs, res & 0x00FF);
	return 0;
}

uint8_t olc6502::ROR() {
	fetch();
	uint8_t res = (uint16_t)(GetFlag(C) << 7) | (fetched >> 1);
	SetFlag(C, fetched & 0x01);
	SetFlag(Z, (res & 0x00FF) == 0x00);
	SetFlag(N, res & 0x0080);
	if (lookup[opcode].addrmode == &olc6502::IMP)
		a = res & 0x00FF;
	else
		write(addr_abs, res & 0x00FF);
	return 0;
}

void olc6502::reset() {
	a = 0;
	x = 0;
	y = 0;
	
	status = 0x00 | U;
	stkp = 0xFD; //6502 reset always sets stkp here

	addr_abs = 0xFFFC; 
	/*
	The 6502 has something called a Reset Vector.
	The reset vector tells the CPU where the program should start executing after reset.
	The reset vector occupies two memory locations
	at 0xFFFC(low) and +1(high)
	*/
	uint16_t low_byte = read(addr_abs);
	uint16_t high_byte = read(addr_abs + 1);
	pc = (high_byte << 8) | low_byte;

	addr_abs = 0x0000;
	addr_rel = 0x00;
	fetched = 0x00;

	cycles = 8;
}

void olc6502::irq() {
	if(!GetFlag(I)) {
		//store high byte of pc
		write(0x0100 + stkp,(pc >> 8) & 0xFF);
		stkp--;

		// store low byte of pc
		write(0x0100 + stkp,pc & 0xFF);
		stkp--;

		//store status register
		SetFlag(I,true);
		SetFlag(U,true);
		SetFlag(B,false);

		write(0x0100 + stkp,status);
		stkp--;

		/*
		The developer places the 16-bit starting address of their IRQ handler routine at $FFFE and $FFFF
		*/
		addr_abs = 0xFFFE;
		uint16_t low_byte = read(addr_abs);
		uint16_t high_byte = read(addr_abs + 1);
		pc = (high_byte << 8) | low_byte;

		cycles = 7;
	}
}

//performs interupt despite I flag is enabled beacuse this has highher priority
void olc6502::nmi() {
	
	write(0x0100 + stkp,(pc >> 8) & 0xFF);
	stkp--;
	write(0x0100 + stkp,pc & 0xFF);
	stkp--;

	SetFlag(I,true);
	SetFlag(U,true);
	SetFlag(B,false);
	write(0x0100 + stkp,status);
	stkp--;

	addr_abs = 0xFFFA;
	uint16_t low_byte = read(addr_abs);
	uint16_t high_byte = read(addr_abs + 1);
	pc = (high_byte << 8) | low_byte;

	cycles = 8;
}

//return from interupt
uint8_t olc6502::RTI() {
	stkp++;
	status = read(0x0100 + stkp);
	status &= ~B; //unset cause if was software interupt get it to intial state
	status &= ~U;

	stkp++;
	uint16_t low_byte = read(0x0100 + stkp);

	stkp++;
	uint16_t high_byte = read(0x0100 + stkp);

	pc = (high_byte << 8) | low_byte;

	return 0;
}

//return from subroutine
uint8_t olc6502::RTS()
{
	stkp++;
	pc = (uint16_t)read(0x0100 + stkp);
	stkp++;
	pc |= (uint16_t)read(0x0100 + stkp) << 8;
	
	pc++;
	return 0;
}

//Set Carry Flag
uint8_t olc6502::SEC() {
	SetFlag(C, true);
	return 0;
}


// Set Decimal Flag
uint8_t olc6502::SED() {
	SetFlag(D, true);
	return 0;
}


// Set Interrupt Flag / Enable Interrupts
uint8_t olc6502::SEI() {
	SetFlag(I, true);
	return 0;
}


// Store Accumulator at Address
uint8_t olc6502::STA() {
	write(addr_abs, a);
	return 0;
}


// Store X Register at Address
uint8_t olc6502::STX() {
	write(addr_abs, x);
	return 0;
}


// Store Y Register at Address
uint8_t olc6502::STY() {
	write(addr_abs, y);
	return 0;
}

// Transfer A to X Register
uint8_t olc6502::TAX() {
	x = a;
	SetFlag(Z, x == 0x00);
	SetFlag(N, x & 0x80);
	return 0;
}


// Transfer A to Y Register
uint8_t olc6502::TAY() {
	y = a;
	SetFlag(Z, y == 0x00);
	SetFlag(N, y & 0x80);
	return 0;
}

// Transfer Stack Pointer to X Register
uint8_t olc6502::TSX() {
	x = stkp;
	SetFlag(Z, x == 0x00);
	SetFlag(N, x & 0x80);
	return 0;
}

// Transfer X Register to Accumulator
uint8_t olc6502::TXA() {
	a = x;
	SetFlag(Z, a == 0x00);
	SetFlag(N, a & 0x80);
	return 0;
}

// Transfer X Register to Stack Pointer
uint8_t olc6502::TXS() {
	stkp = x;
	return 0;
}

// Instruction: Transfer Y Register to A
uint8_t olc6502::TYA() {
	a = y;
	SetFlag(Z, a == 0x00);
	SetFlag(N, a & 0x80);
	return 0;
}

uint8_t olc6502::XXX() {
	return 0;
}

bool olc6502::complete() {
	return cycles == 0;
}

