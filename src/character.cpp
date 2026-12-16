#include "character.h"
#include "menuPrincipal.h"
#include "Juego.h"
#include <SFML/Graphics.hpp>
#include <optional>

using namespace std;
using namespace sf;

Character::Character(int _tipo, int _vida, int _armadura, int _maxUsoHabilidad) {

    tipo = _tipo;
    vidas = _vida;
    armadura = _armadura;
    maxUsoHabilidad = _maxUsoHabilidad;
    contadorHabilidad = 0;
}

bool Character::cargarTexturasPersonajes() {
    for (int i = 0; i < CANT_TEXTURAS; i++) {
        if (!vecTexturas[i].loadFromFile(rutaImagenes[i])) return false;
    }
    return true;
}

Character::getTipo() const {
        return tipo;
}

bool Cartografa::escanearRuta(const Map& mapa, int col, int fila) const {
    for (int dc = -1; dc <= 1; dc++) {
        for (int df = -1; df <= 1; df++) {
            int c = col + dc;
            int f = fila + df;
            if (c >= 0 && c < mapa.columnas && f >= 0 && f < mapa.filas) {
                int tm = mapa.tablero[c][f].tipoMina;
                if (tm == FUEGO || tm == HIELO || tm == RADIACION) {
                    return true;
                }
            }
        }
    }
    return false;
}


void Desactivador::procesarImpactoMina(int tipoMina) {
    if (tipoMina == FUEGO) {
        setArmadura(0);
        setVida(0);
    } else {
        recibirDanio();
    }
}

void Estabilizador::procesarImpactoMina(int tipoMina) {
    if (escudoHermetico && (tipoMina == COMUN || tipoMina == FUEGO)) {
        escudoHermetico = true;
        return;
    }
    recibirDanio();
}

void Cartografa::procesarImpactoMina(int tipoMina) {
    if (tipoMina == COMUN) {
        recibirDanio();
        recibirDanio();
    } else {
        recibirDanio();
    }
}

Character::~Character() {
}

string Character::getTexto(int tipo) const {
    return vecTextos[tipo];
}


bool Character::usarHabilidad(){
    if(contadorHabilidad >= maxUsoHabilidad){
        return false;
    }
    contadorHabilidad ++;
    return true;
}
Color Character::getColor(int color) const {
    return vecColores[color];
}
const Texture& Character::getTextura(int tipo) const {
    return vecTexturas[tipo];
}

void Character::recibirDanio(){
    if(Character::getArmadura()>0){
        Character::setArmadura(Character::getArmadura() - 1);
    } else {
        Character::setVida(Character::getVida() - 1);
    }
}

Desactivador::Desactivador() : Character(DESACTIVADOR, 1, 1, 2) {
    vecTextos[NOMBRE] = "Casper Null";
    vecTextos[HABILIDAD] = "BUSCAR Y DESACTIVAR";
    vecTextos[PASIVA] = "DESARMADOR";
    vecTextos[DESCRIPCION] = "Filtra la informacion falsa de las Minas\n"
                             "de Radiacion y muestra el numero real. \n"
                             "Tiene un intento de bandera erronea por \n"
                             "nivel sin penalizacion. \n\n"
                             "Es fragil: 1 vida menos y una Mina de Fuego \n"
                             "lo elimina al instante.\n";
    nombre = vecTextos[NOMBRE];

    rutaImagenes[FOTO] = "imagenes/personaje-casper-null.png";
    rutaImagenes[IDLE] = "img/texturaPersonajes/casper_null_idle_sheet.png";
    rutaImagenes[ANIMDANIO] = "img/texturaPersonajes/casper_null_danio_sheet.png";
    rutaImagenes[ANIMHABILIDAD] = "img/texturaPersonajes/casper_null_habilidad_sheet.png";
    rutaImagenes[HUD] = "img/texturaPersonajes/casper_null_hud.png";

    vecColores[colorHabilidad] = Color(225, 85, 40);
    vecColores[colorPasiva] = Color(220, 175, 60);
}

void Desactivador::habilidad() {
    if (!usarHabilidad()) return;
    cout << "CASPER NULL: Filtrando informacion falsa..." << endl;
}

Desactivador::~Desactivador() {
}

Estabilizador::Estabilizador() : Character(ESTABILIZADOR, 2, 2, 1) {
    vecTextos[NOMBRE] = "Dunbar Yunque";
    vecTextos[HABILIDAD] = "MITIGAR";
    vecTextos[PASIVA] = "ESCUDO TERMICO";
    vecTextos[DESCRIPCION] = "El escudo absorbe por completo el impacto \n"
                             "de minas comunes y de fuego, \n"
                             "y es inmune al hielo. \n"
                             "Pero el tiempo limite se reduce 25% \n"
                             "y cada bandera mal puesta le baja el \n"
                             "puntaje del ranking.";
    nombre = vecTextos[NOMBRE];

    rutaImagenes[FOTO] = "imagenes/personaje-dunbar-yunque.png";
    rutaImagenes[IDLE] = "img/texturaPersonajes/dunbar_yunque_idle_sheet.png";
    rutaImagenes[ANIMDANIO] = "img/texturaPersonajes/dunbar_yunque_danio_sheet.png";
    rutaImagenes[ANIMHABILIDAD] = "img/texturaPersonajes/dunbar_yunque_habilidad_sheet.png";
    rutaImagenes[HUD] = "img/texturaPersonajes/dunbar_yunque_hud.png";

    vecColores[colorHabilidad] = Color(215, 130, 45);
    vecColores[colorPasiva] = Color(110, 195, 235);
}

void Estabilizador::habilidad() {
    if (!usarHabilidad()) return;
    setArmadura(getArmadura() + 1);
}

Estabilizador::~Estabilizador() {}

Cartografa::Cartografa() : Character(CARTOGRAFA, 2, 0, 3) {
    vecTextos[NOMBRE] = "Tess Knot";
    vecTextos[HABILIDAD] = "DESTREZA ANALITICA";
    vecTextos[PASIVA] = "ESCANEO";
    vecTextos[DESCRIPCION] = "Su escaneo avisa si una ruta puede causar \n"
                             "reaccion en cadena. \n"
                             "No tiene defensas: una mina comun \n"
                             "le resta 2 vidas, \n"
                             "no es inmune a ningun estado, \n"
                             "y el escaneo tiene 5 turnos de recarga.";
    nombre = vecTextos[NOMBRE];

    rutaImagenes[FOTO] = "imagenes/personaje-tess-knot.png";
    rutaImagenes[IDLE] = "img/texturaPersonajes/tess_knot_idle_sheet.png";
    rutaImagenes[ANIMDANIO] = "img/texturaPersonajes/tess_knot_danio_sheet.png";
    rutaImagenes[ANIMHABILIDAD] = "img/texturaPersonajes/tess_knot_habilidad_sheet.png";
    rutaImagenes[HUD] = "img/texturaPersonajes/tess_knot_hud.png";

    vecColores[colorHabilidad] = Color(50, 185, 175);
    vecColores[colorPasiva] = Color(80, 200, 110);
}

void Cartografa::habilidad() {
    if (!usarHabilidad()) return;
}

Cartografa::~Cartografa() {
    maxUsoHabilidad = 1;
}

void borrarPersonajes(Character* personajes[], int cantidad) {
    for (int i=0; i < cantidad; i++) {
        delete personajes[i];
    }
}

Character* seleccionPersonaje(RenderWindow& window) {
    Vector2u tamVentana = Vector2u(window.getView().getSize());

    Texture texturaFondo;
    Font font, fontText;

    if (!texturaFondo.loadFromFile("img/fondo_menu.png")) return nullptr;
    if (!font.openFromFile("fuente.TTF")) return nullptr;
    if (!fontText.openFromFile("fuentetextos.TTF")) return nullptr;

    RectangleShape capaOscura;
    capaOscura.setSize(Vector2f(tamVentana.x, tamVentana.y));
    capaOscura.setFillColor(Color(0, 0, 0, 80));

    Sprite fondo(texturaFondo);
    Vector2u tamFondo = texturaFondo.getSize();
    fondo.setScale(Vector2f(
        tamVentana.x / (float)tamFondo.x,
        tamVentana.y / (float)tamFondo.y
    ));
    fondo.setPosition(Vector2f(0,0));
    const int CANT_PERSONAJES = 3;
    Character* personajes[CANT_PERSONAJES] = {
        new Desactivador(),
        new Estabilizador(),
        new Cartografa()
    };

    for (int i=0; i < CANT_PERSONAJES; i++) {
        if (!personajes[i]->cargarTexturasPersonajes()) {
            cout << "Error cargando recursos de " << personajes[i]->getTexto(NOMBRE) << endl;
            borrarPersonajes(personajes, CANT_PERSONAJES);
            return nullptr;
        }
    }

    Color colorNormal(255, 107, 53);
    Color colorHover(210, 75, 30);
    Color colorBorde(255, 180, 100);

    float anchoBoton = 800.f, altoBoton = 250.f;
    float margen = 20.f;
    float anchoImg = altoBoton - (margen * 2.f);
    float altoImg = altoBoton - (margen * 2.f);
    float espaciado = 280.f;


    float altoTotal = (altoBoton * 3.f) + ((espaciado - altoBoton) * 2.f);
    float primeraY = (tamVentana.y - altoTotal) / 2.f;

    RectangleShape botones[CANT_PERSONAJES];
    optional<Text> nombres[CANT_PERSONAJES];
    optional<Text> descripciones[CANT_PERSONAJES];
    optional<Sprite> sprites[CANT_PERSONAJES];

    for (int i = 0; i < CANT_PERSONAJES; i++) {
        float y = primeraY + i * espaciado;
        float xBoton = (tamVentana.x - anchoBoton) / 2.f;

        botones[i].setSize(Vector2f(anchoBoton, altoBoton));
        botones[i].setPosition(Vector2f(xBoton, y));
        botones[i].setFillColor(colorNormal);

        nombres[i].emplace(font, personajes[i]->getTexto(NOMBRE), 34);
        nombres[i]->setPosition(Vector2f(xBoton + anchoImg + (margen * 2.f), y + margen));

        descripciones[i].emplace(fontText, personajes[i]->getTexto(DESCRIPCION), 22);
        descripciones[i]->setPosition(Vector2f(xBoton + anchoImg + (margen * 2.f), y + margen + 38.f));

        sprites[i].emplace(personajes[i]->getTextura(FOTO));
        Vector2u tam = personajes[i]->getTextura(FOTO).getSize();
        sprites[i]->setScale(Vector2f(anchoImg / tam.x, altoImg / tam.y));
        sprites[i]->setPosition(Vector2f(xBoton + margen, y + margen));
    }

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
                if (keyPressed->code == Keyboard::Key::Escape) {
                    borrarPersonajes(personajes, CANT_PERSONAJES);
                    return nullptr;
                }
            }

            if (const auto* mouseButton = event->getIf<Event::MouseButtonPressed>()) {
                if (mouseButton->button == Mouse::Button::Right) {
                    borrarPersonajes(personajes, CANT_PERSONAJES);
                    return nullptr;
                }
                if (mouseButton->button == Mouse::Button::Left) {
                    Vector2f mousePos = window.mapPixelToCoords(mouseButton->position);
                    for (int i=0; i < CANT_PERSONAJES; i++) {
                        if (botones[i].getGlobalBounds().contains(mousePos)) {
                            for (int j=0; j < CANT_PERSONAJES; j++)
                                if (j != i) delete personajes[j];
                            cout << "se selecciono a " << personajes[i]->getTexto(NOMBRE) << endl;
                            return personajes[i];
                        }
                    }
                }
            }
        }

        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        for (int i=0; i < CANT_PERSONAJES; i++) {
            if (botones[i].getGlobalBounds().contains(mousePos)) {
                botones[i].setFillColor(colorHover);
                botones[i].setOutlineColor(colorBorde);
                botones[i].setOutlineThickness(3.f);

            } else {
                botones[i].setFillColor(colorNormal);
                botones[i].setOutlineThickness(0.f);
            }
        }

        window.clear(Color(24, 33, 43));
        window.draw(fondo);
        window.draw(capaOscura);

        for (int i=0; i < CANT_PERSONAJES; i++) {

            window.draw(botones[i]);
            window.draw(*sprites[i]);
            dibujarConSombra(window, *nombres[i], 2.f);
            dibujarConSombra(window, *descripciones[i], 2.f);

        }
        window.display();
    }

    borrarPersonajes(personajes, CANT_PERSONAJES);
    return nullptr;
}

void Character::recargarHabilidad() {
    if (contadorHabilidad > 0) {
        contadorHabilidad--;
    }
}

int Character::getUsosRestantes() const {
    return maxUsoHabilidad - contadorHabilidad;
}

