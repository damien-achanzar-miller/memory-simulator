// *******************************************************************
//
//  hex.cpp
//  CSCI 463 Assignment 3 Part Two
//
//  Damien Achanzar - Miller (z2006009)
//
// *******************************************************************

#include "hex.h"
#include <sstream>
#include <iomanip>

/*
to_hex8
Returns exactly 2 hex digits for an 8-bit value.
static cast prevents printing as a char
*/
std::string hex::to_hex8(uint8_t i)
{
    std::ostringstream os;
    os << std::hex << std::setfill('0') << std::setw(2)
       << static_cast<uint16_t>(i);
    return os.str();
}

/*
to_hex32
Returns 8 hex digits for  32-bit value
*/
std::string hex::to_hex32(uint32_t i)
{
    std::ostringstream os;
    os << std::hex << std::setfill('0') << std::setw(8) << i;
    return os.str();
}

/*
to_hex0x32
Returns "0x" + 8 hex digits.
Must use to_hex32() per spec.
*/
std::string hex::to_hex0x32(uint32_t i)
{
    return std::string("0x") + to_hex32(i);
}
