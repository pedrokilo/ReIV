#pragma once

namespace reiv::core::x87 {
// FLD right, FLD left, FCOMIP: true when left > right (unordered is false). Sets the
// same status bits as the original FCOMIP; FCOM would also change C0-C3.
// X87Compare.cpp must be compiled with /arch:SSE (FCOMIP needs P6, not SSE2).
bool Greater(const double& left, const float& right);
}
