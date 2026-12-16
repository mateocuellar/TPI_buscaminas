#include "GestorArchivos.h"
#include <cstdio>   // FILE, fopen, fwrite, fclose
#include <cstring>  // strncpy

using namespace std;

bool GestorArchivos::guardarUsuario(const string& user, const string& pass) {
    RegistroUsuarioBinario nuevo = {0};
    strncpy(nuevo.nombre, user.c_str(), 19);
    strncpy(nuevo.password, pass.c_str(), 19);

    FILE* p = fopen("Usuarios.dat", "ab");
    if (p == nullptr) return false;

    bool escribio = (fwrite(&nuevo, sizeof(RegistroUsuarioBinario), 1, p) == 1);
    fclose(p);

    return escribio;
}


void GestorArchivos::actualizarRanking(int idUser, const string& nombreUser, int puntos, int segundos, int lvl) {

    ranking::registrarPuntaje(idUser, nombreUser, puntos, segundos, lvl);
}


