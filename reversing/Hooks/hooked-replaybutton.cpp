// ../Classes/CReplayButton/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define REPLAYBUTTON_HOOKED
#define main BankMain
#include "../Classes/CReplayButton/check.cpp"
#undef main

int main() {
    char path[] = "hooked-replaybutton";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
