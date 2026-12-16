#ifndef REGISTROUSUARIO_H
#define REGISTROUSUARIO_H

#include <SFML/Graphics.hpp>
#include <string>
#include <optional>
#include <cstdio>

using namespace std;
using namespace sf;

struct RegistroUsuarioBinario {
    char nombre[20];
    char password[20];
};

class registroUsuario {
private:
    Font font;

    optional<RectangleShape> cajaTextoUsuario;
    optional<RectangleShape> cajaTextoPassword;
    optional<RectangleShape> cajaTextoConfirmPassword;
    optional<RectangleShape> btnAceptar;
    optional<RectangleShape> btnVolver;

    optional<Text> textoTitulo;
    optional<Text> textoUsuario;
    optional<Text> textoPassword;
    optional<Text> textoConfirmPassword;
    optional<Text> textoContenidoUsuario;
    optional<Text> textoContenidoPassword;
    optional<Text> textoContenidoConfirmPassword;
    optional<Text> etiquetaAceptar;
    optional<Text> etiquetaVolver;

    string stringUsuario;
    string stringPassword;
    string stringConfirmPassword;
    int campoSeleccionado=0;

    bool cargarRecursos();
    void inicializarComponentes(RenderWindow& window, const string& tituloPantalla);


    bool guardarUsuarioNuevo(const string& user, const string& pass);
    bool verificarCredenciales(const string& user, const string& pass);

public:
    registroUsuario();

    string getUsuarioActual() const { return stringUsuario; }
    bool mostrarLogin(RenderWindow& window);
    bool mostrarRegistro(RenderWindow& window);

};

#endif
