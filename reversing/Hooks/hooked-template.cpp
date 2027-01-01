// ../Classes/rageShaderMaterialTemplate/check.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define TEMPLATE_HOOKED
#define main BankMain
#include "../Classes/rageShaderMaterialTemplate/check.cpp"
#undef main

int main() {
    char path[] = "hooked-template";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
