
#define OLC_PGE_APPLICATION
#include "olcPixelGameEngine.h"

#include "Bus.h"

#include <cstdint>
#include <sstream>
#include <iomanip>
#include <string>

// ---------------------------------------------------------
// DISPLAY CONFIGURATION
// ---------------------------------------------------------

constexpr int SCREEN_WIDTH = 32;
constexpr int SCREEN_HEIGHT = 24;
constexpr int PIXEL_SIZE = 16;

constexpr int DISPLAY_X = 20;
constexpr int DISPLAY_Y = 30;

constexpr uint16_t FRAMEBUFFER_START = 0x0200;

// ---------------------------------------------------------
// HELPER: FORMAT HEXADECIMAL VALUES
// ---------------------------------------------------------

std::string Hex(uint16_t value, int width)
{
    std::stringstream ss;

    ss << "$"
       << std::uppercase
       << std::hex
       << std::setw(width)
       << std::setfill('0')
       << value;

    return ss.str();
}

// ---------------------------------------------------------
// MAIN EMULATOR
// ---------------------------------------------------------

class Emulator : public olc::PixelGameEngine
{
private:

    Bus bus;

    // Track the last executed instruction
    uint16_t lastInstructionAddress = 0x0000;
    uint8_t lastOpcode = 0x00;

    bool hasExecutedInstruction = false;

    // -----------------------------------------------------
    // LOAD OUR 6502 TEST PROGRAM
    // -----------------------------------------------------

    void LoadTestProgram()
    {
        uint8_t program[] =
        {
            0xA9, 0x05,             // LDA #$05
            0x8D, 0x00, 0x06,       // STA $0600

            0xA2, 0x03,             // LDX #$03
            0x8E, 0x01, 0x06,       // STX $0601

            0xA0, 0x02,             // LDY #$02
            0x8C, 0x02, 0x06,       // STY $0602

            0xE8,                   // INX
            0xC8,                   // INY

            0x8A,                   // TXA
            0x18,                   // CLC
            0x69, 0x06,             // ADC #$06

            0x8D, 0x03, 0x06,       // STA $0603

            0xC9, 0x0A,             // CMP #$0A
            0xF0, 0x05,             // BEQ skip

            0xA9, 0xFF,             // LDA #$FF (skipped)
            0x8D, 0x04, 0x06,       // STA $0604 (skipped)

            0xA9, 0x42,             // LDA #$42
            0x8D, 0x05, 0x06,       // STA $0605

            0x4C, 0x26, 0x80        // JMP $8026
        };

        for (size_t i = 0; i < sizeof(program); i++)
        {
            bus.ram[0x8000 + i] = program[i];
        }

        // Reset vector = $8000
        bus.ram[0xFFFC] = 0x00;
        bus.ram[0xFFFD] = 0x80;
    }

    // -----------------------------------------------------
    // INITIALIZE FRAMEBUFFER
    // -----------------------------------------------------

    void InitializeFramebuffer()
    {
        for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
        {
            bus.ram[FRAMEBUFFER_START + i] = 0;
        }

        // Green border
        for (int x = 0; x < SCREEN_WIDTH; x++)
        {
            bus.ram[FRAMEBUFFER_START + x] = 3;

            bus.ram[
                FRAMEBUFFER_START +
                (SCREEN_HEIGHT - 1) * SCREEN_WIDTH + x
            ] = 3;
        }

        for (int y = 0; y < SCREEN_HEIGHT; y++)
        {
            bus.ram[FRAMEBUFFER_START + y * SCREEN_WIDTH] = 3;

            bus.ram[
                FRAMEBUFFER_START +
                y * SCREEN_WIDTH +
                SCREEN_WIDTH - 1
            ] = 3;
        }

        // Red center pixel
        int centerX = SCREEN_WIDTH / 2;
        int centerY = SCREEN_HEIGHT / 2;

        bus.ram[
            FRAMEBUFFER_START +
            centerY * SCREEN_WIDTH +
            centerX
        ] = 2;
    }

    // -----------------------------------------------------
    // EXECUTE ONE COMPLETE INSTRUCTION
    // -----------------------------------------------------

    void StepInstruction()
    {
        // Do not execute if CPU is in the middle of an
        // instruction. Our normal stepping keeps it at
        // instruction boundaries.

        if (bus.cpu.cycles != 0)
            return;

        lastInstructionAddress = bus.cpu.pc;

        // Read opcode before execution for debugger display
        lastOpcode = bus.ram[bus.cpu.pc];

        hasExecutedInstruction = true;

        // Execute one complete instruction
        do
        {
            bus.cpu.clock();

        } while (bus.cpu.cycles > 0);
    }

    // -----------------------------------------------------
    // DRAW FRAMEBUFFER
    // -----------------------------------------------------

    void DrawFramebuffer()
    {
        for (int y = 0; y < SCREEN_HEIGHT; y++)
        {
            for (int x = 0; x < SCREEN_WIDTH; x++)
            {
                uint8_t pixel = bus.ram[
                    FRAMEBUFFER_START +
                    y * SCREEN_WIDTH +
                    x
                ];

                olc::Pixel color = olc::BLACK;

                switch (pixel)
                {
                    case 0: color = olc::BLACK;  break;
                    case 1: color = olc::WHITE;  break;
                    case 2: color = olc::RED;    break;
                    case 3: color = olc::GREEN;  break;
                    case 4: color = olc::BLUE;   break;
                    case 5: color = olc::YELLOW; break;
                }

                FillRect(
                    DISPLAY_X + x * PIXEL_SIZE,
                    DISPLAY_Y + y * PIXEL_SIZE,
                    PIXEL_SIZE,
                    PIXEL_SIZE,
                    color
                );
            }
        }

        DrawRect(
            DISPLAY_X - 1,
            DISPLAY_Y - 1,
            SCREEN_WIDTH * PIXEL_SIZE + 2,
            SCREEN_HEIGHT * PIXEL_SIZE + 2,
            olc::WHITE
        );
    }

    // -----------------------------------------------------
    // DRAW CPU REGISTERS
    // -----------------------------------------------------

    void DrawCPURegisters()
    {
        int x = 550;
        int y = 30;

        DrawString(x, y, "6502 CPU DEBUGGER", olc::YELLOW, 2);

        y += 35;

        DrawString(x, y, "REGISTERS", olc::CYAN, 1);

        y += 22;

        DrawString(x, y, "A:  " + Hex(bus.cpu.a, 2), olc::WHITE);
        y += 18;

        DrawString(x, y, "X:  " + Hex(bus.cpu.x, 2), olc::WHITE);
        y += 18;

        DrawString(x, y, "Y:  " + Hex(bus.cpu.y, 2), olc::WHITE);
        y += 18;

        DrawString(x, y, "PC: " + Hex(bus.cpu.pc, 4), olc::WHITE);
        y += 18;

        DrawString(x, y, "SP: " + Hex(bus.cpu.stkp, 2), olc::WHITE);
        y += 18;

        DrawString(x, y, "STATUS: " + Hex(bus.cpu.status, 2), olc::WHITE);

        // -------------------------------------------------
        // STATUS FLAGS
        // -------------------------------------------------

        y += 35;

        DrawString(x, y, "STATUS FLAGS", olc::CYAN, 1);

        y += 22;

        // 6502 flag order: N V U B D I Z C

        const char* flagNames[] =
        {
            "N", "V", "U", "B", "D", "I", "Z", "C"
        };

        olc6502::FLAGS56502 flagBits[] =
        {
            olc6502::N,
            olc6502::V,
            olc6502::U,
            olc6502::B,
            olc6502::D,
            olc6502::I,
            olc6502::Z,
            olc6502::C
        };

        for (int i = 0; i < 8; i++)
        {
            bool active = bus.cpu.GetFlag(flagBits[i]);

            olc::Pixel flagColor =
                active ? olc::GREEN : olc::RED;

            DrawString(
                x + i * 25,
                y,
                flagNames[i],
                olc::WHITE
            );

            DrawString(
                x + i * 25,
                y + 18,
                active ? "1" : "0",
                flagColor,
                2
            );
        }

        // -------------------------------------------------
        // INSTRUCTION INFORMATION
        // -------------------------------------------------

        y += 55;

        DrawString(x, y, "INSTRUCTION", olc::CYAN, 1);

        y += 22;

        if (hasExecutedInstruction)
        {
            DrawString(
                x,
                y,
                "ADDRESS: " + Hex(lastInstructionAddress, 4),
                olc::WHITE
            );

            y += 18;

            DrawString(
                x,
                y,
                "OPCODE:  " + Hex(lastOpcode, 2),
                olc::WHITE
            );

            y += 18;

            DrawString(
                x,
                y,
                "NAME: " + bus.cpu.lookup[lastOpcode].name,
                olc::GREEN
            );
        }
        else
        {
            DrawString(x, y, "Press SPACE to begin", olc::WHITE);
        }

        // -------------------------------------------------
        // NEXT INSTRUCTION
        // -------------------------------------------------

        y += 40;

        DrawString(x, y, "NEXT INSTRUCTION", olc::CYAN, 1);

        y += 22;

        DrawString(
            x,
            y,
            "PC: " + Hex(bus.cpu.pc, 4),
            olc::WHITE
        );

        y += 18;

        DrawString(
            x,
            y,
            "BYTE: " + Hex(bus.ram[bus.cpu.pc], 2),
            olc::WHITE
        );

        // -------------------------------------------------
        // RAM TEST RESULTS
        // -------------------------------------------------

        y += 40;

        DrawString(x, y, "RAM TEST RESULTS", olc::CYAN, 1);

        y += 22;

        for (int i = 0; i < 6; i++)
        {
            DrawString(
                x,
                y,
                Hex(0x0600 + i, 4) +
                " = " +
                Hex(bus.ram[0x0600 + i], 2),
                olc::WHITE
            );

            y += 18;
        }

        // -------------------------------------------------
        // CONTROLS
        // -------------------------------------------------

        y += 25;

        DrawString(x, y, "CONTROLS", olc::YELLOW, 1);

        y += 20;

        DrawString(x, y, "SPACE : STEP ONE INSTRUCTION", olc::WHITE);

        y += 18;

        DrawString(x, y, "ESC   : EXIT", olc::WHITE);
    }

public:

    Emulator()
    {
        sAppName = "6502 Mini Console - Debugger";
    }

    // -----------------------------------------------------
    // INITIALIZE
    // -----------------------------------------------------

    bool OnUserCreate() override
    {
        LoadTestProgram();

        InitializeFramebuffer();

        // Initialize CPU using reset vector
        bus.cpu.reset();

        // Complete the reset cycles before allowing
        // instruction-by-instruction stepping.
        while (bus.cpu.cycles > 0)
        {
            bus.cpu.clock();
        }

        return true;
    }

    // -----------------------------------------------------
    // MAIN UPDATE LOOP
    // -----------------------------------------------------

    bool OnUserUpdate(float fElapsedTime) override
    {
        // Execute exactly one instruction on SPACE press
        if (GetKey(olc::Key::SPACE).bPressed)
        {
            StepInstruction();
        }

        Clear(olc::BLACK);

        DrawFramebuffer();

        DrawCPURegisters();

        return true;
    }
};

// ---------------------------------------------------------
// MAIN FUNCTION
// ---------------------------------------------------------

int main()
{
    Emulator emulator;

    if (emulator.Construct(1000, 500, 1, 1))
    {
        emulator.Start();
    }

    return 0;
}
