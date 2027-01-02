// ../Classes/audWrapperSound/check.cpp, con cada sitio llamado a través de su hook.
#define WRAPPERSOUND_HOOKED
#define main BankMain
#include "../Classes/audWrapperSound/check.cpp"
#undef main

int main() {
    char path[] = "hooked-wrappersound", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
