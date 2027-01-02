// ../Classes/CAnimPlayer/check.cpp, con cada sitio llamado a través de su hook.
#define ANIMPLAYER_HOOKED
#define main BankMain
#include "../Classes/CAnimPlayer/check.cpp"
#undef main

int main() {
    char path[] = "hooked-animplayer", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
