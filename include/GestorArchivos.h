#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include <string>
#include "registroUsuario.h"
#include "ranking.h"

using namespace std;

class GestorArchivos {

    public:

        static bool guardarUsuario(const string& user, const string& pass);
        static void actualizarRanking(int idUser, const string& nombreUser, int puntos, int segundos, int lvl);
};

#endif
