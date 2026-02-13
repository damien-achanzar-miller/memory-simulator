// *******************************************************************
//
//  memory.cpp
//  CSCI 463 Assignment 3 Part Two
//
//  Damien Achanzar - Miller (z2006009)
//
// *******************************************************************

#include "memory.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdint>

/*
Constructor
Creates memory of size s bytes.
Rounds size to multiple of 16.
Initializes all bytes to 0xA5.
*/
memory::memory(uint32_t s)
{
    s = (s + 15) & 0xfffffff0;
    mem.resize(s, 0xa5);
}

/*
Destructor
Nothing needed (vector cleans itself).
*/
memory::~memory()
{
}

/*
check_illegal
Returns true if addr is outside memory.
Prints warning if invalid.
*/
bool memory::check_illegal(uint32_t addr) const
{
    if (addr >= mem.size())
    {
        std::cout << "WARNING: Address out of range: "
                  << hex::to_hex0x32(addr) << std::endl;
        return true;
    }
    return false;
}

/*
get_size
Returns total memory size in bytes.
*/
uint32_t memory::get_size() const
{
    return static_cast<uint32_t>(mem.size());
}

/*
get8
Returns byte at addr.
Returns 0 if addr invalid.
*/
uint8_t memory::get8(uint32_t addr) const
{
    if (check_illegal(addr))
        return 0;

    return mem[addr];
}

/*
get16 (little endian)
Combines 2 bytes into 16-bit value.
low byte at addr, high byte at addr+1
*/
uint16_t memory::get16(uint32_t addr) const
{
    uint16_t b0 = get8(addr);
    uint16_t b1 = get8(addr + 1);

    return static_cast<uint16_t>(b0 | (b1 << 8));
}

/*
get32 (little endian)
Combines 4 bytes into 32-bit value.
*/
uint32_t memory::get32(uint32_t addr) const
{
    uint32_t w0 = get16(addr);
    uint32_t w1 = get16(addr + 2);

    return w0 | (w1 << 16);
}

/*
get8_sx
Reads byte and sign-extends to 32-bit.
*/
int32_t memory::get8_sx(uint32_t addr) const
{
    return static_cast<int8_t>(get8(addr));
}

/*
get16_sx
Reads 16-bit and sign-extends.
*/
int32_t memory::get16_sx(uint32_t addr) const
{
    return static_cast<int16_t>(get16(addr));
}

/*
get32_sx
Reads 32-bit signed value.
*/
int32_t memory::get32_sx(uint32_t addr) const
{
    return get32(addr);
}

/*
set8
Writes byte if addr valid.
*/
void memory::set8(uint32_t addr, uint8_t val)
{
    if (check_illegal(addr))
        return;

    mem[addr] = val;
}

/*
set16 (little endian)
Stores low byte first, high byte second.
*/
void memory::set16(uint32_t addr, uint16_t val)
{
    set8(addr, static_cast<uint8_t>(val & 0xff));
    set8(addr + 1, static_cast<uint8_t>((val >> 8) & 0xff));
}

/*
set32 (little endian)
Stores low 16 bits first, high 16 bits second.
*/
void memory::set32(uint32_t addr, uint32_t val)
{
    set16(addr, static_cast<uint16_t>(val & 0xffff));
    set16(addr + 2, static_cast<uint16_t>((val >> 16) & 0xffff));
}

/*
dump
Prints entire memory.
Left = hex bytes
Right = ASCII characters
Non-printable = '.'
*/
void memory::dump() const
{
    for (uint32_t base = 0; base < mem.size(); base += 16)
    {
        std::cout << hex::to_hex32(base) << ": ";

        for (uint32_t i = 0; i < 16; ++i)
            std::cout << hex::to_hex8(get8(base + i)) << " ";

        std::cout << "*";

        for (uint32_t i = 0; i < 16; ++i)
        {
            uint8_t ch = get8(base + i);
            ch = std::isprint(ch) ? ch : '.';
            std::cout << static_cast<char>(ch);
        }

        std::cout << "*" << std::endl;
    }
}

/*
load_file
Reads binary file into memory.
Stores bytes sequentially.
Fails if file too large.
*/
bool memory::load_file(const std::string &fname)
{
    std::ifstream infile(fname, std::ios::in | std::ios::binary);

    if (!infile)
    {
        std::cerr << "Can't open file '" << fname
                  << "' for reading." << std::endl;
        return false;
    }

    infile >> std::noskipws;

    uint8_t b;

    for (uint32_t addr = 0; infile >> b; ++addr)
    {
        if (check_illegal(addr))
        {
            std::cerr << "Program too big." << std::endl;
            infile.close();
            return false;
        }

        mem[addr] = b;
    }

    infile.close();
    return true;
}
