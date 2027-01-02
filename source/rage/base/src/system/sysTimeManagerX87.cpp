#include "sysTimeManager.h"

// Las partes de Update que el original hace en x87: tienen que respetar la precisión y el
// redondeo de la FPU y levantar sus mismas excepciones.
#if defined(_M_IX86_FP) && _M_IX86_FP != 0
#error sysTimeManagerX87.cpp must be compiled with /arch:IA32.
#endif

// El original multiplica el entero de 64 bits sin redondearlo antes a doble (FILD; FMUL), cosa
// que MSVC solo emite sin la semántica precisa de coma flotante.
#pragma float_control(precise, off)

namespace reiv { namespace rage {
__declspec(noinline) void sysTimeManager::ElapsedSeconds(const std::int64_t& delta, const float& scale,
                                                         float& stored) {
    stored = static_cast<float>(static_cast<double>(delta) * scale);
}

__declspec(noinline) void sysTimeManager::CopyX87(const float& from, float& to) {
    volatile double wide = from;
    to = static_cast<float>(wide);
}
} }
