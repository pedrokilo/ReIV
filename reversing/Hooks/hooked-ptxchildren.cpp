// ../Classes/ptxRulePropListChildren/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define PTXCHILDREN_HOOKED
#define main BankMain
#include "../Classes/ptxRulePropListChildren/check.cpp"
#undef main

int main() {
    char path[] = "hooked-ptxchildren";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
