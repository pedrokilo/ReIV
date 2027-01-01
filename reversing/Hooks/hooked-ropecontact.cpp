// ../Classes/phRopeContact/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define ROPECONTACT_HOOKED
#define main BankMain
#include "../Classes/phRopeContact/check.cpp"
#undef main

int main() {
    char path[] = "hooked-ropecontact";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
