// ../Classes/CPostFX/check-cpostfx.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define CPOSTFX_HOOKED
#define main BankMain
#include "../Classes/CPostFX/check-cpostfx.cpp"
#undef main

int main() {
    char path[] = "hooked-cpostfx";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
