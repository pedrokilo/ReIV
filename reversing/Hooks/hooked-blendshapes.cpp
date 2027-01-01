// ../Classes/crCreatureComponentBlendShapes/check-blendshapes.cpp, con cada sitio no bloqueado llamado a través de su hook.
#define BLENDSHAPES_HOOKED
#define main BankMain
#include "../Classes/crCreatureComponentBlendShapes/check-blendshapes.cpp"
#undef main

int main() {
    char path[] = "hooked-blendshapes";
    char* arguments[] = { path };
    const int code = BankMain(1, arguments);
    std::printf("%s hooked\n", code ? "FAIL" : "PASS");
    return code;
}
