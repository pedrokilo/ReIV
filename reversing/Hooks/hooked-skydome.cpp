// ../Classes/SkyDome/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define SKYDOME_HOOKED
#define main BankMain
#include "../Classes/SkyDome/check.cpp"
#undef main

int main() {
    char path[] = "hooked-skydome", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
