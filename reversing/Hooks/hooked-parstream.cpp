// ../Classes/parStreamOutXml/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define PARSTREAM_HOOKED
#define main BankMain
#include "../Classes/parStreamOutXml/check.cpp"
#undef main

int main() {
    char path[] = "hooked-parstream";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
