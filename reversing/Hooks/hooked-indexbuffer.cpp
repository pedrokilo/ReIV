// ../Classes/grcIndexBufferD3D/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define INDEXBUFFER_HOOKED
#define main BankMain
#include "../Classes/grcIndexBufferD3D/check.cpp"
#undef main

int main() {
    char path[] = "hooked-indexbuffer", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe";
    char* arguments[] = { path, exe };
    const int code = BankMain(2, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
