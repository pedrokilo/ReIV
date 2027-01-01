// ../Classes/crmtRequest/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define REQUEST_HOOKED
#define main BankMain
#include "../Classes/crmtRequest/check.cpp"
#undef main

int main() {
    char path[] = "hooked-request";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
