#include "X87.h"

#if defined(_M_IX86_FP) && _M_IX86_FP != 0
#error X87.cpp must be compiled with /arch:IA32.
#endif

namespace reiv::core::x87 {
float Load(const float& value) { return value; }
float Add(const float& left, const float& right) { return left + right; }
}
