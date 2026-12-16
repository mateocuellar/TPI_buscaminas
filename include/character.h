#ifndef CHARACTER_H
#define CHARACTER_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Map.h"

using namespace std;
using namespace sf;

const int NOMBRE = 0, HABILIDAD = 1, PASIVA = 2, DESCRIPCION = 3, CANT_TEXTOS = 4;
const int FOTO = 0, IDLE = 1, ANIMDANIO = 2, ANIMHABILIDAD = 3, HUD = 4, CANT_TEXTURAS = 5;
const int colorHabilidad = 0, colorPasiva = 1, CANT_COLORES = 2;

const int DESACTIVADOR = 0;
const int ESTABILIZADOR = 1;
const int CARTOGRAFA = 2;

class Character {
protected:
    int tipo;
    string nombre;
    int vidas;

    string vecTextos[CANT_TEXTOS];
    int armadura;
    int maxUsoHabilidad;
    int contadorHabilidad = 0;

    string rutaImagenes[CANT_TEXTURAS];
    Texture vecTexturas[CANT_TEXTURAS];
    Color vecColores[CANT_COLORES];

public:
    Character(int tipo, int vida, int armadura, int maxUsoHabilidad);

    string getTexto(int tipo) const;
    int getVida() const { return vidas; }
    int getArmadura() const { return armadura; }
    const Texture& getTextura(int tipo) const;

    void setArmadura(int arm) { armadura = arm; }
    void setVida(int v) { vidas = v; }
    int getContadorHabilidad() const { return contadorHabilidad; }
    bool usarHabilidad();
    void recargarHabilidad();
    int getUsosRestantes() const;

    virtual void procesarImpactoMina(int tipoMina) = 0;
    virtual void habilidad() = 0;
    int getTipo() const;
    virtual bool escanearRuta(const Map& mapa, int col, int fila) const { return false; }
    void recibirDanio();
    bool cargarTexturasPersonajes();
    Color getColor(int color) const;
    virtual ~Character();
};

class Desactivador : public Character {
public:
    Desactivador();
    void procesarImpactoMina(int tipoMina) override;
    void habilidad() override;
    ~Desactivador();
};

class Estabilizador : public Character {
public:
    bool escudoHermetico;
    Estabilizador();
    void procesarImpactoMina(int tipoMina) override;
    void habilidad() override;
    ~Estabilizador();
};

class Cartografa : public Character {
public:
    Cartografa();
    void procesarImpactoMina(int tipoMina) override;
    bool escanearRuta(const Map& mapa, int col, int fila) const override;
    void habilidad() override;
    ~Cartografa();
};



Character* seleccionPersonaje(RenderWindow& window);

#endif

