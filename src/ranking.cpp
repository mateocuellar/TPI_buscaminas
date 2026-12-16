#include "ranking.h"
#include <cstring>
#include <iostream>
#include <cstdio>

using namespace std;
using namespace sf;

ranking::ranking() : textoTitulo(font), textoCabecera(font), etiquetaVolver(font) {
}

bool ranking::cargarRecursos() {
    return font.openFromFile("fuente.TTF");
}

void ranking::leerYProcesarRanking() {
    cantPuntajes = 0;

    FILE* p = fopen("Ranking.dat", "rb");
    if (p == nullptr) return;

    RegistroRankingBinario filtrados[100];
    int totalFiltrados = 0;

    RegistroRankingBinario reg;
    while (fread(&reg, sizeof(RegistroRankingBinario), 1, p) == 1) {
        bool encontrado = false;

        for (int i = 0; i < totalFiltrados; i++) {
            if (strcmp(filtrados[i].nombreUsuario, reg.nombreUsuario) == 0) {
                encontrado = true;
                if (reg.puntaje > filtrados[i].puntaje ||
                   (reg.puntaje == filtrados[i].puntaje && reg.tiempoSegundos < filtrados[i].tiempoSegundos)) {
                    filtrados[i] = reg;
                }
                break;
            }
        }

        if (!encontrado && totalFiltrados < 100) {
            filtrados[totalFiltrados] = reg;
            totalFiltrados++;
        }
    }
    fclose(p);

    for (int i = 0; i < totalFiltrados - 1; i++) {
        for (int j = 0; j < totalFiltrados - 1 - i; j++) {
            bool debeIntercambiar = false;

            if (filtrados[j].puntaje < filtrados[j + 1].puntaje) {
                debeIntercambiar = true;
            } else if (filtrados[j].puntaje == filtrados[j + 1].puntaje &&
                       filtrados[j].tiempoSegundos > filtrados[j + 1].tiempoSegundos) {
                debeIntercambiar = true;
            }

            if (debeIntercambiar) {
                RegistroRankingBinario aux = filtrados[j];
                filtrados[j] = filtrados[j + 1];
                filtrados[j + 1] = aux;
            }
        }
    }

    for (int i = 0; i < totalFiltrados && i < 5; i++) {
        listaPuntajes[cantPuntajes] = filtrados[i];
        cantPuntajes++;
    }
}


void ranking::inicializarComponentes(RenderWindow& window) {
    Vector2u tamVentana = Vector2u(window.getView().getSize());
    float centroX = tamVentana.x / 2.f;

    textoTitulo.setString("TOP 5 HISTÓRICO - JUGADORES");
    textoTitulo.setCharacterSize(56);
    textoTitulo.setFillColor(Color::White);
    textoTitulo.setOutlineColor(Color::Black);
    textoTitulo.setOutlineThickness(3.f);
    textoTitulo.setPosition(Vector2f((tamVentana.x - textoTitulo.getGlobalBounds().size.x) / 2.f, 95.f));

    float anchoTabla = 1100.f;
    float inicioTablaX = centroX - (anchoTabla / 2.f);
    float inicioTablaY = 230.f;
    float altoFila = 68.f;
    float colPos[] = { 120.f, 540.f, 820.f, 1100.f };

    textoCabecera.setString("POS");
    textoCabecera.setCharacterSize(26);
    textoCabecera.setFillColor(Color(255, 107, 53));
    textoCabecera.setPosition(Vector2f(
        inicioTablaX + (colPos[0] - textoCabecera.getGlobalBounds().size.x) / 2.f,
        inicioTablaY + (altoFila - textoCabecera.getGlobalBounds().size.y) / 2.f - textoCabecera.getGlobalBounds().position.y
    ));

    cantFilasRanking = 0;

    filasRanking[cantFilasRanking].emplace(font, "JUGADOR", 26);
    filasRanking[cantFilasRanking]->setFillColor(Color(255, 107, 53));
    filasRanking[cantFilasRanking]->setPosition(Vector2f(
        inicioTablaX + colPos[0] + ((colPos[1] - colPos[0]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
        textoCabecera.getPosition().y
    ));
    cantFilasRanking++;

    filasRanking[cantFilasRanking].emplace(font, "TIEMPO", 26);
    filasRanking[cantFilasRanking]->setFillColor(Color(255, 107, 53));
    filasRanking[cantFilasRanking]->setPosition(Vector2f(
        inicioTablaX + colPos[1] + ((colPos[2] - colPos[1]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
        textoCabecera.getPosition().y
    ));
    cantFilasRanking++;

    filasRanking[cantFilasRanking].emplace(font, "PUNTAJE", 26);
    filasRanking[cantFilasRanking]->setFillColor(Color(255, 107, 53));
    filasRanking[cantFilasRanking]->setPosition(Vector2f(
        inicioTablaX + colPos[2] + ((colPos[3] - colPos[2]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
        textoCabecera.getPosition().y
    ));
    cantFilasRanking++;

    const int totalFilasMostrar = 5;
    for (int i = 0; i < totalFilasMostrar; i++) {
        float filaY = inicioTablaY + ((i + 1) * altoFila);
        bool hayDatos = (i < cantPuntajes);

        Color colorFila = Color(220, 225, 230);
        if (hayDatos) {
            if (i == 0) colorFila = Color(255, 215, 0);
            else if (i == 1) colorFila = Color(200, 215, 230);
            else if (i == 2) colorFila = Color(215, 140, 75);
        } else {
            colorFila = Color(130, 140, 150);
        }

        string strPos = "#" + to_string(i + 1);
        string strUser = hayDatos ? string(listaPuntajes[i].nombreUsuario) : "---";
        string strTiempo = hayDatos ? (to_string(listaPuntajes[i].tiempoSegundos) + "s") : "---";
        string strPuntos = hayDatos ? to_string(listaPuntajes[i].puntaje) : "---";

        filasRanking[cantFilasRanking].emplace(font, strPos, 24);
        filasRanking[cantFilasRanking]->setFillColor(colorFila);
        filasRanking[cantFilasRanking]->setPosition(Vector2f(
            inicioTablaX + (colPos[0] - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
            filaY + (altoFila - filasRanking[cantFilasRanking]->getGlobalBounds().size.y) / 2.f - filasRanking[cantFilasRanking]->getGlobalBounds().position.y
        ));
        cantFilasRanking++;

        filasRanking[cantFilasRanking].emplace(font, strUser, 24);
        filasRanking[cantFilasRanking]->setFillColor(colorFila);
        filasRanking[cantFilasRanking]->setPosition(Vector2f(
            inicioTablaX + colPos[0] + ((colPos[1] - colPos[0]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
            filaY + (altoFila - filasRanking[cantFilasRanking]->getGlobalBounds().size.y) / 2.f - filasRanking[cantFilasRanking]->getGlobalBounds().position.y
        ));
        cantFilasRanking++;

        filasRanking[cantFilasRanking].emplace(font, strTiempo, 24);
        filasRanking[cantFilasRanking]->setFillColor(colorFila);
        filasRanking[cantFilasRanking]->setPosition(Vector2f(
            inicioTablaX + colPos[1] + ((colPos[2] - colPos[1]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
            filaY + (altoFila - filasRanking[cantFilasRanking]->getGlobalBounds().size.y) / 2.f - filasRanking[cantFilasRanking]->getGlobalBounds().position.y
        ));
        cantFilasRanking++;

        filasRanking[cantFilasRanking].emplace(font, strPuntos, 24);
        filasRanking[cantFilasRanking]->setFillColor(colorFila);
        filasRanking[cantFilasRanking]->setPosition(Vector2f(
            inicioTablaX + colPos[2] + ((colPos[3] - colPos[2]) - filasRanking[cantFilasRanking]->getGlobalBounds().size.x) / 2.f,
            filaY + (altoFila - filasRanking[cantFilasRanking]->getGlobalBounds().size.y) / 2.f - filasRanking[cantFilasRanking]->getGlobalBounds().position.y
        ));
        cantFilasRanking++;
    }

    cantLineas = 0;
    float altoTotalTabla = altoFila * (totalFilasMostrar + 1);

    lineasContenedor[cantLineas].setSize(Vector2f(anchoTabla, altoTotalTabla));
    lineasContenedor[cantLineas].setPosition(Vector2f(inicioTablaX, inicioTablaY));
    lineasContenedor[cantLineas].setFillColor(Color(15, 22, 30, 220));
    lineasContenedor[cantLineas].setOutlineColor(Color(255, 107, 53, 200));
    lineasContenedor[cantLineas].setOutlineThickness(3.f);
    cantLineas++;

    lineasContenedor[cantLineas].setSize(Vector2f(anchoTabla, altoFila));
    lineasContenedor[cantLineas].setPosition(Vector2f(inicioTablaX, inicioTablaY));
    lineasContenedor[cantLineas].setFillColor(Color(255, 107, 53, 35));
    cantLineas++;

    for (int i = 1; i <= totalFilasMostrar; i++) {
        lineasContenedor[cantLineas].setSize(Vector2f(anchoTabla, 1.f));
        lineasContenedor[cantLineas].setPosition(Vector2f(inicioTablaX, inicioTablaY + (i * altoFila)));
        lineasContenedor[cantLineas].setFillColor(Color(255, 255, 255, 45));
        cantLineas++;
    }

    for (int i = 0; i < 3; i++) {
        lineasContenedor[cantLineas].setSize(Vector2f(1.f, altoTotalTabla));
        lineasContenedor[cantLineas].setPosition(Vector2f(inicioTablaX + colPos[i], inicioTablaY));
        lineasContenedor[cantLineas].setFillColor(Color(255, 255, 255, 45));
        cantLineas++;
    }

    btnVolver.setSize(Vector2f(280.f, 60.f));
    btnVolver.setPosition(Vector2f(centroX - 140.f, inicioTablaY + altoTotalTabla + 75.f));
    btnVolver.setFillColor(Color(255, 107, 53));

    etiquetaVolver.setString("Volver");
    etiquetaVolver.setCharacterSize(28);
    etiquetaVolver.setFillColor(Color::White);
    etiquetaVolver.setPosition(Vector2f(
        btnVolver.getPosition().x + (280.f - etiquetaVolver.getGlobalBounds().size.x) / 2.f,
        btnVolver.getPosition().y + (60.f - etiquetaVolver.getGlobalBounds().size.y) / 2.f - etiquetaVolver.getGlobalBounds().position.y
    ));
}

void ranking::mostrar(RenderWindow& window) {
    if (!cargarRecursos()) return;
    leerYProcesarRanking();
    inicializarComponentes(window);
    Texture texFondo;
    bool tieneFondo = texFondo.loadFromFile("img/fondo_menu.png");
    optional<Sprite> sprFondo;
    RectangleShape capaOscura(Vector2f(window.getView().getSize()));
    capaOscura.setFillColor(Color(10, 15, 22, 185));
    if (tieneFondo) {
        sprFondo.emplace(texFondo);
        Vector2u tamV = Vector2u(window.getView().getSize());
        Vector2u tamF = texFondo.getSize();
        sprFondo->setScale(Vector2f((float)tamV.x / tamF.x, (float)tamV.y / tamF.y));
    }
    Color colorBtn(255, 107, 53);
    Color colorHover(210, 75, 30);
    Color colorBorde(255, 180, 100);
    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<Event::Closed>())
                window.close();
            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
                if (keyPressed->code == Keyboard::Key::Escape) return;
            }
            if (const auto* mouseButton = event->getIf<Event::MouseButtonPressed>()) {
                if (mouseButton->button == Mouse::Button::Left) {
                    Vector2f mousePos = window.mapPixelToCoords(mouseButton->position);
                    if (btnVolver.getGlobalBounds().contains(mousePos)) {
                        return;
                    }
                }
            }
        }
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        if (btnVolver.getGlobalBounds().contains(mousePos)) {
            btnVolver.setFillColor(colorHover);
            btnVolver.setOutlineColor(colorBorde);
            btnVolver.setOutlineThickness(3.f);
        }
        else {
            btnVolver.setFillColor(colorBtn);
            btnVolver.setOutlineThickness(0.f);
        }
        window.clear(Color(24, 33, 43));
        if (tieneFondo) {
            window.draw(*sprFondo);
            window.draw(capaOscura);
        }
        for (int i = 0; i < cantLineas; i++) {
            window.draw(lineasContenedor[i]);
        }
        window.draw(textoTitulo);
        window.draw(textoCabecera);
        for (int i = 0; i < cantFilasRanking; i++) {
            window.draw(*filasRanking[i]);
        }
        window.draw(btnVolver);
        window.draw(etiquetaVolver);
        window.display();
    }
}

bool ranking::registrarPuntaje(int idUser, const string& nombreUser, int puntos, int segundos, int lvl) {
    RegistroRankingBinario nuevoRegistro;
    memset(&nuevoRegistro, 0, sizeof(RegistroRankingBinario));

    nuevoRegistro.idUsuario = idUser;
    strncpy(nuevoRegistro.nombreUsuario, nombreUser.c_str(), 19);
    nuevoRegistro.puntaje = puntos;
    nuevoRegistro.tiempoSegundos = segundos;
    nuevoRegistro.nivel = lvl;

    FILE* p = fopen("Ranking.dat", "ab");
    if (p == nullptr) return false;

    fwrite(&nuevoRegistro, sizeof(RegistroRankingBinario), 1, p);
    fclose(p);
    return true;
}



