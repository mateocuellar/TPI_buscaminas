#include <windows.h>
#include <SFML/Graphics.hpp>
#include "menuPrincipal.h"
#include <clocale>
#include <cstdlib>
#include <ctime>
using namespace sf;

int main() {
    cout << "0. Arranco el main" << endl;
    srand(time(0));
    setlocale(LC_ALL, "spanish");

    RenderWindow window(VideoMode(VideoMode::getDesktopMode()), "Buscaminas", State::Fullscreen);
    cout << "1. Ventana creada" << endl;

    View vistaJuego(FloatRect({0.f, 0.f}, {1920.f, 1080.f}));
    window.setView(vistaJuego);

    cout << "1. Ventana creada" << endl;
    menuPrincipal menu;
    menu.ejecutar(window);
    cout << "2. Salio del menu" << endl;


    return 0;
}
