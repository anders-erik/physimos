#pragma once


template <typename T>
struct Bitfield
{
    T bits = 0x00;

    void set(T flag)    { bits |= flag; }
    void unset(T flag)  { bits &= ~flag; }
    bool is(T flag)       { return flag == bits ? true : false; }
    bool has(T flag)       { return (flag && bits) > 0 ? true : false; } // NOTE: Not properly tested!
};