// check-routines.cpp sin cambios, en modo "hooked": la reconstrucción se alcanza por
// el salto instalado sobre la original cargada en memoria propia.
#define main RoutinesMain
#include "../CPed/check-routines.cpp"
#undef main

int main() {
    char path[] = "hooked-routines", exe[] = "D:\\GTA IV\\Grand Theft Auto IV - copia\\GTAIV.exe", mode[] = "hooked";
    char* arguments[] = { path, exe, mode };
    return RoutinesMain(3, arguments);
}
