#pragma once

// x87 operations needed to match the original bit for bit: an x87 load quiets
// signaling NaNs, and x87 arithmetic ignores MXCSR DAZ/FTZ. X87.cpp must be
// compiled with /arch:IA32; keep these functions out of line (no /GL).
namespace reiv::core::x87 {
// FLD of a single; the caller stores the returned ST0.
float Load(const float& value);
// FLD left, FADD right under the current x87 precision and rounding control.
float Add(const float& left, const float& right);
}
