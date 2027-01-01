#include "X87.h"

#if defined(_M_IX86_FP) && _M_IX86_FP != 0
#error X87.cpp must be compiled with /arch:IA32.
#endif

namespace reiv::core::x87 {
float Load(const float& value) { return value; }
float Add(const float& left, const float& right) { return left + right; }
#pragma float_control(precise, off, push)
float AddUnrounded(const float& left, const float& right) { return left + right; }
#pragma float_control(pop)
float Multiply(const float& left, const float& right) { return left * right; }
std::uint32_t TruncatedProduct(std::uint32_t value, const float& left, const float& right) {
    return static_cast<std::uint32_t>(static_cast<long long>(static_cast<int>(value) * static_cast<long double>(left) * right));
}
void MultiplyInto(const float& left, const float& right, float& stored) { stored = left * right; }
double MultiplyWide(double left, const float& right) { return left * right; }
void NarrowInto(double value, float& stored) { stored = static_cast<float>(value); }
static const float TwoPow32 = 4294967296.0f;
void UnsignedMultiplyInto(std::uint32_t value, const float& right, float& stored) {
    const std::int32_t signedValue = static_cast<std::int32_t>(value);
    double product = signedValue;
    if (signedValue < 0) product += TwoPow32;
    product *= right;
    stored = static_cast<float>(product);
}
}
