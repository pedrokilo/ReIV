// ../Classes/crCreatureComponentExtraDofs/check-extradofs.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define EXTRADOFS_HOOKED
#define main BankMain
#include "../Classes/crCreatureComponentExtraDofs/check-extradofs.cpp"
#undef main

int main() {
    char path[] = "hooked-extradofs";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
