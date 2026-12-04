#pragma once


#include "lib/str.hh"


#define FILE_LINE_NUMBER ( Str("FILE: ") + Str(__FILE__) + Str(", LINE: ") + Str::SI(__LINE__))