#ifndef RANKING_H
#define RANKING_H

#include <SFML/Graphics.hpp>
#include <string>

using namespace std;
using namespace sf;

struct RegistroRankingBinario {
    int idPuntaje;
    int idUsuario;
    char nombreUsuario[20];
    int puntaje;
    int tiempoSegundos;
    int nivel;
};

class ranking {
private:
    Font font;
    Text textoTitulo;
    Text textoCabecera;

    optional<Text> filasRanking[23];
    int cantFilasRanking = 0;

    RectangleShape btnVolver;
    Text etiquetaVolver;

    RegistroRankingBinario listaPuntajes[5];
    int cantPuntajes = 0;

    RectangleShape lineasContenedor[10];
    int cantLineas = 0;

    bool cargarRecursos();
    void inicializarComponentes(RenderWindow& window);
    void leerYProcesarRanking();

public:
    ranking();
    void mostrar(RenderWindow& window);

    static bool registrarPuntaje(int idUser, const string& nombreUser, int puntos, int segundos, int lvl);
};

#endif

