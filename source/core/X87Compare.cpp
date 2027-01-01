#include "X87Compare.h"

#if !defined(_M_IX86_FP) || _M_IX86_FP != 1
#error X87Compare.cpp must be compiled with /arch:SSE.
#endif

namespace reiv::core::x87 {
bool Greater(const double& left, const float& right) { return left > right; }
}
