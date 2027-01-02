// ../Classes/sysTimeManager/check.cpp, con cada sitio llamado a través de su hook.
#define TIMEMANAGER_HOOKED
#define main BankMain
#include "../Classes/sysTimeManager/check.cpp"
#undef main

int main() {
    char path[] = "hooked-timemanager", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
