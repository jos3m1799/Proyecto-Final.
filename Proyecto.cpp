#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// ==================== STRUCT ====================

struct Producto {
    int codigo;
    char nombre[50];
    float precio;
    int stock;
    bool activo;
};

// ==================== FUNCIONES ====================

void cargarProductos(vector<Producto>& productos);
void guardarProductos(vector<Producto>& productos);
void registrarProducto(vector<Producto>& productos);
void listarProductos(vector<Producto>& productos);
void buscarPorCodigo(vector<Producto>& productos);
void buscarPorNombre(vector<Producto>& productos);
void actualizarStock(vector<Producto>& productos);
void modificarPrecio(vector<Producto>& productos);
void eliminarProducto(vector<Producto>& productos);
void mostrarMenu();
int validarNumero();

// ==================== MENU ====================

void mostrarMenu() {
    cout << "\n======================================" << endl;
    cout << " SISTEMA DE GESTION DE PRODUCTOS " << endl;
    cout << "======================================" << endl;
    cout << "1. Registrar producto" << endl;
    cout << "2. Listar productos" << endl;
    cout << "3. Buscar producto por codigo" << endl;
    cout << "4. Buscar producto por nombre" << endl;
    cout << "5. Actualizar stock" << endl;
    cout << "6. Modificar precio" << endl;
    cout << "7. Eliminar/desactivar producto" << endl;
    cout << "8. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

// ==================== VALIDAR NUMERO ====================

int validarNumero() {
    int numero;

    while (true) {
        try {
            cin >> numero;

            if (cin.fail()) {
                throw runtime_error("Entrada invalida.");
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }
        catch (...) {
            cout << "Ingrese un numero valido: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// ==================== GUARDAR PRODUCTOS ====================

void guardarProductos(vector<Producto>& productos) {
    try {
        ofstream archivo("productos.dat", ios::binary);

        if (!archivo) {
            throw runtime_error("Error al abrir archivo.");
        }

        for (size_t i = 0; i < productos.size(); i++) {
            archivo.write(reinterpret_cast<char*>(&productos[i]), sizeof(Producto));
        }

        archivo.close();
    }
    catch (...) {
        cout << "Error al guardar productos." << endl;
    }
}

// ==================== CARGAR PRODUCTOS ====================

void cargarProductos(vector<Producto>& productos) {
    try {
        ifstream archivo("productos.dat", ios::binary);

        if (!archivo) {
            return;
        }

        Producto p;

        while (archivo.read(reinterpret_cast<char*>(&p), sizeof(Producto))) {
            productos.push_back(p);
        }

        archivo.close();
    }
    catch (...) {
        cout << "Error al cargar productos." << endl;
    }
}

// ==================== REGISTRAR PRODUCTO ====================

void registrarProducto(vector<Producto>& productos) {
    Producto nuevo;

    cout << "\nIngrese codigo: ";
    nuevo.codigo = validarNumero();

    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].codigo == nuevo.codigo) {
            cout << "El codigo ya existe." << endl;
            return;
        }
    }

    cout << "Ingrese nombre: ";
    cin.getline(nuevo.nombre, 50);

    cout << "Ingrese precio: ";
    cin >> nuevo.precio;

    cout << "Ingrese stock: ";
    cin >> nuevo.stock;

    cin.ignore();

    nuevo.activo = true;

    productos.push_back(nuevo);

    guardarProductos(productos);

    cout << "Producto registrado exitosamente." << endl;
}

// ==================== LISTAR PRODUCTOS ====================

void listarProductos(vector<Producto>& productos) {

    if (productos.empty()) {
        cout << "No hay productos registrados." << endl;
        return;
    }

    cout << "\n=========== PRODUCTOS ===========" << endl;

    for (size_t i = 0; i < productos.size(); i++) {

        if (productos[i].activo) {

            cout << "\nCodigo: " << productos[i].codigo << endl;
            cout << "Nombre: " << productos[i].nombre << endl;
            cout << "Precio: Q" << fixed << setprecision(2)
                 << productos[i].precio << endl;
            cout << "Stock: " << productos[i].stock << endl;
        }
    }
}

// ==================== BUSCAR POR CODIGO ====================

void buscarPorCodigo(vector<Producto>& productos) {

    int codigo;
    bool encontrado = false;

    cout << "Ingrese codigo: ";
    codigo = validarNumero();

    for (size_t i = 0; i < productos.size(); i++) {

        if (productos[i].codigo == codigo &&
            productos[i].activo) {

            cout << "\nProducto encontrado" << endl;
            cout << "Nombre: "
                 << productos[i].nombre << endl;
            cout << "Precio: Q"
                 << productos[i].precio << endl;
            cout << "Stock: "
                 << productos[i].stock << endl;

            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "Producto no encontrado." << endl;
    }
}

// ==================== BUSCAR POR NOMBRE ====================

void buscarPorNombre(vector<Producto>& productos) {

    string nombre;
    bool encontrado = false;

    cout << "Ingrese nombre: ";
    getline(cin, nombre);

    for (size_t i = 0; i < productos.size(); i++) {

        if (nombre == productos[i].nombre &&
            productos[i].activo) {

            cout << "\nProducto encontrado" << endl;
            cout << "Codigo: "
                 << productos[i].codigo << endl;
            cout << "Precio: Q"
                 << productos[i].precio << endl;
            cout << "Stock: "
                 << productos[i].stock << endl;

            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "Producto no encontrado." << endl;
    }
}

// ==================== ACTUALIZAR STOCK ====================

void actualizarStock(vector<Producto>& productos) {

    int codigo;

    cout << "Ingrese codigo del producto: ";
    codigo = validarNumero();

    for (size_t i = 0; i < productos.size(); i++) {

        if (productos[i].codigo == codigo &&
            productos[i].activo) {

            cout << "Nuevo stock: ";
            productos[i].stock = validarNumero();

            guardarProductos(productos);

            cout << "Stock actualizado." << endl;
            return;
        }
    }

    cout << "Producto no encontrado." << endl;
}

// ==================== MODIFICAR PRECIO ====================

void modificarPrecio(vector<Producto>& productos) {

    int codigo;

    cout << "Ingrese codigo: ";
    codigo = validarNumero();

    for (size_t i = 0; i < productos.size(); i++) {

        if (productos[i].codigo == codigo &&
            productos[i].activo) {

            cout << "Nuevo precio: ";
            cin >> productos[i].precio;

            guardarProductos(productos);

            cout << "Precio actualizado." << endl;
            return;
        }
    }

    cout << "Producto no encontrado." << endl;
}

// ==================== ELIMINAR PRODUCTO ====================

void eliminarProducto(vector<Producto>& productos) {

    int codigo;

    cout << "Ingrese codigo: ";
    codigo = validarNumero();

    for (size_t i = 0; i < productos.size(); i++) {

        if (productos[i].codigo == codigo &&
            productos[i].activo) {

            productos[i].activo = false;

            guardarProductos(productos);

            cout << "Producto desactivado." << endl;
            return;
        }
    }

    cout << "Producto no encontrado." << endl;
}

// ==================== MAIN ====================

int main() {

    vector<Producto> productos;

    cargarProductos(productos);

    int opcion;

    do {

        mostrarMenu();
        opcion = validarNumero();

        switch (opcion) {

            case 1:
                registrarProducto(productos);
                break;

            case 2:
                listarProductos(productos);
                break;

            case 3:
                buscarPorCodigo(productos);
                break;

            case 4:
                buscarPorNombre(productos);
                break;

            case 5:
                actualizarStock(productos);
                break;

            case 6:
                modificarPrecio(productos);
                break;

            case 7:
                eliminarProducto(productos);
                break;

             case 8:
                crearVenta(productos);
                break;

            case 9:
                cout << "\nGracias por usar el sistema."
         << endl;
                  break;

            default:
                cout << "Opcion invalida." << endl;
        }

    } while (opcion != 9);

    cout << "\nPrograma creado por Jose Argueta" << endl;

    return 0;
}