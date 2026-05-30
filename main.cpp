#include <iostream>
#include <string>
#include <limits>
#include <ctime>
#include <windows.h>
#include "MySQLConexion.h"

using namespace std;

// =======================
// FUNCIONES AUXILIARES
// =======================
void limpiar_pantalla() {
    cout << "\033[2J\033[H";
}

void gotoxy(int x, int y) {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}

void esperar(int ms) {
    for(clock_t t = clock(); (clock() - t) * 1000 / CLOCKS_PER_SEC < ms;);
}

enum Colors {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3, RED = 4,
    MAGENTA = 5, BROWN = 6, LGREY = 7, DGREY = 8,
    LBLUE = 9, LGREEN = 10, LCYAN = 11, LRED = 12,
    LMAGENTA = 13, YELLOW = 14, WHITE = 15
};

void Color(int Background, int Text) {
    HANDLE Console = GetStdHandle(STD_OUTPUT_HANDLE);
    int New_Color = Text + (Background * 16);
    SetConsoleTextAttribute(Console, New_Color);
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// =======================
// CLASES
// =======================
class Libro {
private:
    int id;
    string titulo, autor, editorial;
    int anio_publicacion, cantidad;

public:
    Libro() : id(0), titulo(""), autor(""), editorial(""), anio_publicacion(0), cantidad(0) {}

    Libro(int id, string titulo, string autor, string editorial, int anio_publicacion, int cantidad) {
        this->id = id;
        this->titulo = titulo;
        this->autor = autor;
        this->editorial = editorial;
        this->anio_publicacion = anio_publicacion;
        this->cantidad = cantidad;
    }
};

class Usuario {
private:
    int id;
    string nombre, apellido, telefono, correo;

public:
    Usuario() : id(0), nombre(""), apellido(""), telefono(""), correo("") {}

    Usuario(int id, string nombre, string apellido, string telefono, string correo) {
        this->id = id;
        this->nombre = nombre;
        this->apellido = apellido;
        this->telefono = telefono;
        this->correo = correo;
    }
};

class Prestamo {
private:
    int id, id_libro, id_usuario;
    string fecha_prestamo, fecha_devolucion, estado;

public:
    Prestamo() : id(0), id_libro(0), id_usuario(0), fecha_prestamo(""), fecha_devolucion(""), estado("") {}

    Prestamo(int id, int id_libro, int id_usuario, string fecha_prestamo, string fecha_devolucion, string estado) {
        this->id = id;
        this->id_libro = id_libro;
        this->id_usuario = id_usuario;
        this->fecha_prestamo = fecha_prestamo;
        this->fecha_devolucion = fecha_devolucion;
        this->estado = estado;
    }
};

// =======================
// CRUD LIBROS
// =======================
void agregarLibro(MySQLConexion &db) {
    string titulo, autor, editorial;
    int anio, cantidad;

    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== AGREGAR LIBRO ===\n\n";
    Color(BLACK, WHITE);

    cin.ignore();

    cout << "Titulo: ";
    getline(cin, titulo);

    cout << "Autor: ";
    getline(cin, autor);

    cout << "Editorial: ";
    getline(cin, editorial);

    cout << "Anio de publicacion: ";
    cin >> anio;

    cout << "Cantidad: ";
    cin >> cantidad;

    string query = "INSERT INTO libros(titulo, autor, editorial, anio_publicacion, cantidad) VALUES('" +
                   titulo + "','" + autor + "','" + editorial + "'," + to_string(anio) + "," + to_string(cantidad) + ")";

    if(db.executeQuery(query)) {
        Color(BLACK, LGREEN);
        cout << "\nLibro agregado correctamente.\n";
    } else {
        Color(BLACK, LRED);
        cout << "\nError al agregar libro.\n";
    }

    Color(BLACK, WHITE);
    pausar();
}

void mostrarLibros(MySQLConexion &db) {
    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== LISTA DE LIBROS ===\n\n";
    Color(BLACK, WHITE);

    MYSQL_RES *res = db.executeSelect("SELECT * FROM libros");
    MYSQL_ROW row;

    while((row = mysql_fetch_row(res))) {
        cout << "ID: " << row[0] << endl;
        cout << "Titulo: " << row[1] << endl;
        cout << "Autor: " << row[2] << endl;
        cout << "Editorial: " << row[3] << endl;
        cout << "Anio: " << row[4] << endl;
        cout << "Cantidad: " << row[5] << endl;
        cout << "-------------------------\n";
    }

    mysql_free_result(res);
    pausar();
}

void buscarLibro(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del libro a buscar: ";
    cin >> id;

    MYSQL_RES *res = db.executeSelect("SELECT * FROM libros WHERE id = " + to_string(id));
    MYSQL_ROW row = mysql_fetch_row(res);

    if(row) {
        cout << "\nTitulo: " << row[1] << endl;
        cout << "Autor: " << row[2] << endl;
        cout << "Editorial: " << row[3] << endl;
        cout << "Anio: " << row[4] << endl;
        cout << "Cantidad: " << row[5] << endl;
    } else {
        cout << "\nLibro no encontrado.\n";
    }

    mysql_free_result(res);
    pausar();
}

void modificarLibro(MySQLConexion &db) {
    int id, anio, cantidad;
    string titulo, autor, editorial;

    limpiar_pantalla();
    cout << "ID del libro a modificar: ";
    cin >> id;
    cin.ignore();

    cout << "Nuevo titulo: ";
    getline(cin, titulo);

    cout << "Nuevo autor: ";
    getline(cin, autor);

    cout << "Nueva editorial: ";
    getline(cin, editorial);

    cout << "Nuevo anio: ";
    cin >> anio;

    cout << "Nueva cantidad: ";
    cin >> cantidad;

    string query = "UPDATE libros SET titulo='" + titulo + "', autor='" + autor +
                   "', editorial='" + editorial + "', anio_publicacion=" + to_string(anio) +
                   ", cantidad=" + to_string(cantidad) + " WHERE id=" + to_string(id);

    if(db.executeQuery(query)) cout << "\nLibro modificado correctamente.\n";
    else cout << "\nError al modificar libro.\n";

    pausar();
}

void eliminarLibro(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del libro a eliminar: ";
    cin >> id;

    if(db.executeQuery("DELETE FROM libros WHERE id=" + to_string(id)))
        cout << "\nLibro eliminado correctamente.\n";
    else
        cout << "\nError al eliminar libro.\n";

    pausar();
}

// =======================
// CRUD USUARIOS
// =======================
void agregarUsuario(MySQLConexion &db) {
    string nombre, apellido, telefono, correo;

    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== AGREGAR USUARIO ===\n\n";
    Color(BLACK, WHITE);

    cin.ignore();

    cout << "Nombre: ";
    getline(cin, nombre);

    cout << "Apellido: ";
    getline(cin, apellido);

    cout << "Telefono: ";
    getline(cin, telefono);

    cout << "Correo: ";
    getline(cin, correo);

    string query = "INSERT INTO usuarios(nombre, apellido, telefono, correo) VALUES('" +
                   nombre + "','" + apellido + "','" + telefono + "','" + correo + "')";

    if(db.executeQuery(query)) cout << "\nUsuario agregado correctamente.\n";
    else cout << "\nError al agregar usuario.\n";

    pausar();
}

void mostrarUsuarios(MySQLConexion &db) {
    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== LISTA DE USUARIOS ===\n\n";
    Color(BLACK, WHITE);

    MYSQL_RES *res = db.executeSelect("SELECT * FROM usuarios");
    MYSQL_ROW row;

    while((row = mysql_fetch_row(res))) {
        cout << "ID: " << row[0] << endl;
        cout << "Nombre: " << row[1] << endl;
        cout << "Apellido: " << row[2] << endl;
        cout << "Telefono: " << row[3] << endl;
        cout << "Correo: " << row[4] << endl;
        cout << "-------------------------\n";
    }

    mysql_free_result(res);
    pausar();
}

void buscarUsuario(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del usuario a buscar: ";
    cin >> id;

    MYSQL_RES *res = db.executeSelect("SELECT * FROM usuarios WHERE id=" + to_string(id));
    MYSQL_ROW row = mysql_fetch_row(res);

    if(row) {
        cout << "\nNombre: " << row[1] << endl;
        cout << "Apellido: " << row[2] << endl;
        cout << "Telefono: " << row[3] << endl;
        cout << "Correo: " << row[4] << endl;
    } else {
        cout << "\nUsuario no encontrado.\n";
    }

    mysql_free_result(res);
    pausar();
}

void modificarUsuario(MySQLConexion &db) {
    int id;
    string nombre, apellido, telefono, correo;

    limpiar_pantalla();
    cout << "ID del usuario a modificar: ";
    cin >> id;
    cin.ignore();

    cout << "Nuevo nombre: ";
    getline(cin, nombre);

    cout << "Nuevo apellido: ";
    getline(cin, apellido);

    cout << "Nuevo telefono: ";
    getline(cin, telefono);

    cout << "Nuevo correo: ";
    getline(cin, correo);

    string query = "UPDATE usuarios SET nombre='" + nombre + "', apellido='" + apellido +
                   "', telefono='" + telefono + "', correo='" + correo + "' WHERE id=" + to_string(id);

    if(db.executeQuery(query)) cout << "\nUsuario modificado correctamente.\n";
    else cout << "\nError al modificar usuario.\n";

    pausar();
}

void eliminarUsuario(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del usuario a eliminar: ";
    cin >> id;

    if(db.executeQuery("DELETE FROM usuarios WHERE id=" + to_string(id)))
        cout << "\nUsuario eliminado correctamente.\n";
    else
        cout << "\nError al eliminar usuario.\n";

    pausar();
}

// =======================
// CRUD PRESTAMOS
// =======================
void registrarPrestamo(MySQLConexion &db) {
    int id_libro, id_usuario;
    string fecha_prestamo, fecha_devolucion;

    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== REGISTRAR PRESTAMO ===\n\n";
    Color(BLACK, WHITE);

    cout << "ID libro: ";
    cin >> id_libro;

    cout << "ID usuario: ";
    cin >> id_usuario;

    cin.ignore();

    cout << "Fecha prestamo (YYYY-MM-DD): ";
    getline(cin, fecha_prestamo);

    cout << "Fecha devolucion (YYYY-MM-DD): ";
    getline(cin, fecha_devolucion);

    string query = "INSERT INTO prestamos(id_libro, id_usuario, fecha_prestamo, fecha_devolucion, estado) VALUES(" +
                   to_string(id_libro) + "," + to_string(id_usuario) + ",'" +
                   fecha_prestamo + "','" + fecha_devolucion + "','Prestado')";

    if(db.executeQuery(query)) {
        db.executeQuery("UPDATE libros SET cantidad = cantidad - 1 WHERE id=" + to_string(id_libro));
        cout << "\nPrestamo registrado correctamente.\n";
    } else {
        cout << "\nError al registrar prestamo.\n";
    }

    pausar();
}

void mostrarPrestamos(MySQLConexion &db) {
    limpiar_pantalla();
    Color(BLACK, LCYAN);
    cout << "=== LISTA DE PRESTAMOS ===\n\n";
    Color(BLACK, WHITE);

    string query =
        "SELECT prestamos.id, libros.titulo, usuarios.nombre, usuarios.apellido, "
        "prestamos.fecha_prestamo, prestamos.fecha_devolucion, prestamos.estado "
        "FROM prestamos "
        "INNER JOIN libros ON prestamos.id_libro = libros.id "
        "INNER JOIN usuarios ON prestamos.id_usuario = usuarios.id";

    MYSQL_RES *res = db.executeSelect(query);
    MYSQL_ROW row;

    while((row = mysql_fetch_row(res))) {
        cout << "ID prestamo: " << row[0] << endl;
        cout << "Libro: " << row[1] << endl;
        cout << "Usuario: " << row[2] << " " << row[3] << endl;
        cout << "Fecha prestamo: " << row[4] << endl;
        cout << "Fecha devolucion: " << row[5] << endl;
        cout << "Estado: " << row[6] << endl;
        cout << "-------------------------\n";
    }

    mysql_free_result(res);
    pausar();
}

void buscarPrestamo(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del prestamo a buscar: ";
    cin >> id;

    string query =
        "SELECT prestamos.id, libros.titulo, usuarios.nombre, usuarios.apellido, "
        "prestamos.fecha_prestamo, prestamos.fecha_devolucion, prestamos.estado "
        "FROM prestamos "
        "INNER JOIN libros ON prestamos.id_libro = libros.id "
        "INNER JOIN usuarios ON prestamos.id_usuario = usuarios.id "
        "WHERE prestamos.id=" + to_string(id);

    MYSQL_RES *res = db.executeSelect(query);
    MYSQL_ROW row = mysql_fetch_row(res);

    if(row) {
        cout << "\nID prestamo: " << row[0] << endl;
        cout << "Libro: " << row[1] << endl;
        cout << "Usuario: " << row[2] << " " << row[3] << endl;
        cout << "Fecha prestamo: " << row[4] << endl;
        cout << "Fecha devolucion: " << row[5] << endl;
        cout << "Estado: " << row[6] << endl;
    } else {
        cout << "\nPrestamo no encontrado.\n";
    }

    mysql_free_result(res);
    pausar();
}

void devolverLibro(MySQLConexion &db) {
    int id_prestamo, id_libro;

    limpiar_pantalla();
    cout << "ID del prestamo a devolver: ";
    cin >> id_prestamo;

    cout << "ID del libro: ";
    cin >> id_libro;

    string query = "UPDATE prestamos SET estado='Devuelto' WHERE id=" + to_string(id_prestamo);

    if(db.executeQuery(query)) {
        db.executeQuery("UPDATE libros SET cantidad = cantidad + 1 WHERE id=" + to_string(id_libro));
        cout << "\nLibro devuelto correctamente.\n";
    } else {
        cout << "\nError al devolver libro.\n";
    }

    pausar();
}

void eliminarPrestamo(MySQLConexion &db) {
    int id;
    limpiar_pantalla();
    cout << "ID del prestamo a eliminar: ";
    cin >> id;

    if(db.executeQuery("DELETE FROM prestamos WHERE id=" + to_string(id)))
        cout << "\nPrestamo eliminado correctamente.\n";
    else
        cout << "\nError al eliminar prestamo.\n";

    pausar();
}

// =======================
// MENUS
// =======================
void menuLibros(MySQLConexion &db) {
    int opcion;

    do {
        limpiar_pantalla();
        Color(BLACK, YELLOW);
        cout << "=== MENU LIBROS ===\n\n";
        Color(BLACK, WHITE);

        cout << "1. Agregar libro\n";
        cout << "2. Mostrar libros\n";
        cout << "3. Buscar libro\n";
        cout << "4. Modificar libro\n";
        cout << "5. Eliminar libro\n";
        cout << "0. Volver\n";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: agregarLibro(db); break;
            case 2: mostrarLibros(db); break;
            case 3: buscarLibro(db); break;
            case 4: modificarLibro(db); break;
            case 5: eliminarLibro(db); break;
        }

    } while(opcion != 0);
}

void menuUsuarios(MySQLConexion &db) {
    int opcion;

    do {
        limpiar_pantalla();
        Color(BLACK, YELLOW);
        cout << "=== MENU USUARIOS ===\n\n";
        Color(BLACK, WHITE);

        cout << "1. Agregar usuario\n";
        cout << "2. Mostrar usuarios\n";
        cout << "3. Buscar usuario\n";
        cout << "4. Modificar usuario\n";
        cout << "5. Eliminar usuario\n";
        cout << "0. Volver\n";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: agregarUsuario(db); break;
            case 2: mostrarUsuarios(db); break;
            case 3: buscarUsuario(db); break;
            case 4: modificarUsuario(db); break;
            case 5: eliminarUsuario(db); break;
        }

    } while(opcion != 0);
}

void menuPrestamos(MySQLConexion &db) {
    int opcion;

    do {
        limpiar_pantalla();
        Color(BLACK, YELLOW);
        cout << "=== MENU PRESTAMOS ===\n\n";
        Color(BLACK, WHITE);

        cout << "1. Registrar prestamo\n";
        cout << "2. Mostrar prestamos\n";
        cout << "3. Buscar prestamo\n";
        cout << "4. Devolver libro\n";
        cout << "5. Eliminar prestamo\n";
        cout << "0. Volver\n";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: registrarPrestamo(db); break;
            case 2: mostrarPrestamos(db); break;
            case 3: buscarPrestamo(db); break;
            case 4: devolverLibro(db); break;
            case 5: eliminarPrestamo(db); break;
        }

    } while(opcion != 0);
}

// =======================
// MAIN
// =======================
int main() {
    MySQLConexion db("root", "jorge123", "biblioteca");

    if(!db.open()) {
        cout << "Error de conexion a MySQL.\n";
        return 1;
    }

    int opcion;

    do {
        limpiar_pantalla();
        Color(BLACK, LCYAN);
        cout << "=====================================\n";
        cout << "     SISTEMA DE BIBLIOTECA\n";
        cout << "=====================================\n\n";
        Color(BLACK, WHITE);

        cout << "1. Gestionar libros\n";
        cout << "2. Gestionar usuarios\n";
        cout << "3. Gestionar prestamos\n";
        cout << "0. Salir\n";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: menuLibros(db); break;
            case 2: menuUsuarios(db); break;
            case 3: menuPrestamos(db); break;
            case 0:
                cout << "\nSaliendo del sistema...\n";
                esperar(800);
                break;
            default:
                cout << "\nOpcion invalida.\n";
                pausar();
                break;
        }

    } while(opcion != 0);

    db.close();

    return 0;
}