#include <string>
#include <cstdlib>
#include <ctime>
extern "C" __declspec(dllexport) const char* generarPlaca() {
    static std::string placa;
    placa.clear();
    const char letras[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char numeros[] = "0123456789";
    srand((unsigned)time(0));
    for (int i = 0; i < 3; i++) placa += letras[rand() % 26];
    for (int i = 0; i < 3; i++) placa += numeros[rand() % 10];
    return placa.c_str();
}
