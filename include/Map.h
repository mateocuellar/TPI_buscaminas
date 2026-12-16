#ifndef MAP_H
#define MAP_H

#include <cstdlib>
#include <cmath>

using namespace std;

enum TipoMina { NINGUNA, COMUN, FUEGO, HIELO, RADIACION };

class Casilla {
public:

    int tipoMina;
    int minasAlrededor;
    bool revelada;
    bool tieneBandera;

    float tiempoEncierro;
    float tiempoFuego;
    int valorMostrado;
    bool tienePowerUp;
    bool powerUpRecogido;

    Casilla() : tipoMina(NINGUNA),  minasAlrededor(0), tiempoEncierro(0.f), tiempoFuego(0.f), revelada(false),
                tieneBandera(false), valorMostrado(0),
                tienePowerUp(false), powerUpRecogido(false) {}

    ///Agregar metodos privados de esta clase
};

class Map {
public:
    int filas;
    int columnas;
    Casilla tablero [21][11];

    Map(int cols = 21, int fils = 11);

    void generarProcedural(int colSegura, int filaSegura, int cantBombas);
    void calcularProximidad();
    void destaparRecursivo(int f, int c, int& puntos, float& tiempoAcum, bool& recogioPowerUp);

    void aplicarRadiacion();
    void actualizarFuego(float dt);
    bool todasSegurasReveladas() const;
    int contarBombasRestantes(int totalBombas) const;

    ///Agregar metodos privados de esta clase
};

#endif
