#pragma once
#include <cstdint>

// x87 operations needed to match the original bit for bit: an x87 load quiets
// signaling NaNs, and x87 arithmetic ignores MXCSR DAZ/FTZ. X87.cpp must be
// compiled with /arch:IA32; keep these functions out of line (no /GL).
namespace reiv::core::x87 {
// FLD of a single; the caller stores the returned ST0.
float Load(const float& value);
// FLD left, FADD right under the current x87 precision and rounding control.
float Add(const float& left, const float& right);
// FLD left, FADD right, leaving the sum in ST0 without the store to single that
// Add performs. For callers that return the ST0 result unchanged.
float AddUnrounded(const float& left, const float& right);
// FLD left, FMUL right under the current x87 precision and rounding control.
float Multiply(const float& left, const float& right);
// FILD value, FMUL left, FMUL right on ST0, converted to a truncated integer;
// returns the low 32 bits.
std::uint32_t TruncatedProduct(std::uint32_t value, const float& left, const float& right);
// FLD left, FMUL right, FSTP straight to stored: a denormal product is never
// loaded back, which would raise the x87 denormal flag.
void MultiplyInto(const float& left, const float& right, float& stored);
// ST0 value returned by a callee times a single, under the current precision
// control, returned in ST0. A product of two singles is exact in a double.
double MultiplyWide(double left, const float& right);
// FSTP of an ST0 value to a single, under the current rounding control.
void NarrowInto(double value, float& stored);
// FILD of value as signed, FADD 2^32 when its top bit is set (unsigned conversion
// under the current precision control), FMUL right, FSTP to stored.
void UnsignedMultiplyInto(std::uint32_t value, const float& right, float& stored);
}
