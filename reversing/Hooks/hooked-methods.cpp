// check-methods.cpp sin cambios, en modo "hooked": la reconstrucción se alcanza por
// el salto instalado sobre la original cargada en memoria propia.
#define main MethodsMain
#include "../CPed/check-methods.cpp"
#undef main

int main() {
    char path[] = "hooked-methods", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe", mode[] = "hooked";
    char* arguments[] = { path, exe, mode };
    return MethodsMain(3, arguments);
}
