// ../Classes/audMultitrackSound/check.cpp, con cada sitio llamado a través de su hook.
// Initialise (0x00CFE940) no tiene hook: pendiente de aprobación, se compara la reconstrucción directa.
#define MULTITRACKSOUND_HOOKED
#define main BankMain
#include "../Classes/audMultitrackSound/check.cpp"
#undef main

int main() {
    char path[] = "hooked-multitrack", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
