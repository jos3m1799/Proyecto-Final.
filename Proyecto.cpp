#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>
#include <iomanip>

using namespace std;

struct Producto {
    int codigo;
    char nombre[50];
    int stock;
    double precio;
    int ventasAcumuladas;
    bool activo;
};

struct DetalleVenta {
    int codigoProducto;
    int cantidad;
    double subtotalProd;
};

struct Venta {
    int idVenta;
    int mes; // 1 a 12
    DetalleVenta detalles[10];
    int cantDetalles;
    double total;
};

void registrarProducto();
void listarProductos();
int buscarPorCodigo(int cod);
void buscarPorNombre();
void realizarVenta();
void reporteStockBajo();
void ordenarProductos(int criterio);
void reporteMatrizMes();
void exportarTxt();
void reiniciarInventario();
int leerEntero(string msg);


const string ARCH_PROD = "productos.dat";
const string ARCH_VENT = "ventas.dat";

int main() {
    int opcion;
    do {
        cout << "\n--- TIENDA DE CONSOLA (20 PTS) ---\n"
             << "1. Registrar Producto  2. Listar Productos   3. Buscar por Codigo\n"
             << "4. Buscar por Nombre   5. Realizar Venta     6. Reporte Stock Bajo\n"
             << "7. Ordenar Productos   8. Matriz Ventas/Mes  9. Exportar TXT\n"
             << "10. Reiniciar Todo     0. Salir\nSeleccione: ";
        try {
            if (!(cin >> opcion)) throw runtime_error("Entrada invalida");
            switch (opcion) {
                case 1: registrarProducto(); break;
                case 2: listarProductos(); break;
                case 3: { int c = leerEntero("Codigo: "); int pos = buscarPorCodigo(c); if(pos != -1) cout << "Existe.\n"; break; }
                case 4: buscarPorNombre(); break;
                case 5: realizarVenta(); break;
                case 6: reporteStockBajo(); break;
                case 7: { int crit = leerEntero("1.Precio Asc 2.Precio Desc 3.Stock Asc 4.Ventas Desc: "); ordenarProductos(crit); break; }
                case 8: reporteMatrizMes(); break;
                case 9: exportarTxt(); break;
                case 10: reiniciarInventario(); break;
            }
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
            cin.clear(); cin.ignore(10000, '\n');
        }
    } while (opcion != 0);
    return 0;
}

int leerEntero(string msg) {
    int n; cout << msg;
    if (!(cin >> n)) throw invalid_argument("Debe ser un numero entero.");
    return n;
}

void registrarProducto() {
    ofstream arch(ARCH_PROD, ios::binary | ios::app);
    if (!arch) throw runtime_error("Error al abrir archivo de productos.");
    Producto p;
    p.codigo = leerEntero("Codigo: ");
    if (buscarPorCodigo(p.codigo) != -1) { cout << "Codigo ya existe.\n"; return; }
    cout << "Nombre: "; cin.ignore(); cin.getline(p.nombre, 50);
    p.stock = leerEntero("Stock inicial: ");
    cout << "Precio (Q): "; cin >> p.precio;
    p.ventasAcumuladas = 0; p.activo = true;
    arch.write((char*)&p, sizeof(Producto));
    arch.close();
    cout << "Producto registrado con exito.\n";
}

void listarProductos() {
    ifstream arch(ARCH_PROD, ios::binary);
    if (!arch) return;
    Producto p;
    cout << "\nCOD\tNOMBRE\t\tSTOCK\tPRECIO\tVENTAS\n---------------------------------------\n";
    while (arch.read((char*)&p, sizeof(Producto))) {
        if (p.activo)
            cout << p.codigo << "\t" << p.nombre << "\t\t" << p.stock << "\tQ" << p.precio << "\t" << p.ventasAcumuladas << "\n";
    }
    arch.close();
}

int buscarPorCodigo(int cod) { 
    ifstream arch(ARCH_PROD, ios::binary);
    if (!arch) return -1;
    Producto p; int pos = 0;
    while (arch.read((char*)&p, sizeof(Producto))) {
        if (p.activo && p.codigo == cod) {
            arch.close(); return pos;
        }
        pos++;
    }
    arch.close(); return -1;
}

void buscarPorNombre() { 
    ifstream arch(ARCH_PROD, ios::binary);
    if (!arch) return;
    char nom[50]; cout << "Nombre a buscar: "; cin.ignore(); cin.getline(nom, 50);
    Producto p; bool f = false;
    while (arch.read((char*)&p, sizeof(Producto))) {
        if (p.activo && strcmp(p.nombre, nom) == 0) {
            cout << "Encontrado! Cod: " << p.codigo << " Stock: " << p.stock << " Precio: Q" << p.precio << endl;
            f = true; break;
        }
    }
    if(!f) cout << "No encontrado.\n";
    arch.close();
}

void realizarVenta() {
    Venta v; v.idVenta = rand() % 1000; v.cantDetalles = 0; v.total = 0;
    v.mes = leerEntero("Ingrese el mes de la venta (1-12): ");
    if (v.mes < 1 || v.mes > 12) throw out_of_range("Mes invalido.");

    int continuar = 1, cantArticulosTotales = 0;
    double subtotal = 0;

    fstream archProd(ARCH_PROD, ios::binary | ios::in | ios::out);
    if (!archProd) throw runtime_error("Error en inventario.");

    while (continuar == 1 && v.cantDetalles < 10) {
        int cod = leerEntero("Codigo del producto: ");
        int pos = buscarPorCodigo(cod);
        if (pos == -1) { cout << "No existe.\n"; continue; }

        Producto p;
        archProd.seekg(pos * sizeof(Producto));
        archProd.read((char*)&p, sizeof(Producto));

        int cant = leerEntero("Cantidad a comprar: ");
        if (cant > p.stock) { cout << "Stock insuficiente. Disponible: " << p.stock << endl; continue; }

        p.stock -= cant;
        p.ventasAcumuladas += cant;
        archProd.seekp(pos * sizeof(Producto));
        archProd.write((char*)&p, sizeof(Producto));

    
        v.detalles[v.cantDetalles] = {p.codigo, cant, cant * p.precio};
        subtotal += v.detalles[v.cantDetalles].subtotalProd;
        cantArticulosTotales += cant;
        v.cantDetalles++;

        continuar = leerEntero("¿Agregar otro producto? (1=Si, 0=No): ");
    }
    archProd.close();

    if (v.cantDetalles == 0) return;

    double descuento = 0;
    if (subtotal > 500) descuento += 0.05;      
    if (cantArticulosTotales % 5 == 0) descuento += 0.02; 

    double totalConDesc = subtotal * (1 - descuento);
    v.total = round((totalConDesc * 1.12) * 100.0) / 100.0; 

    ofstream archVent(ARCH_VENT, ios::binary | ios::app);
    archVent.write((char*)&v, sizeof(Venta));
    archVent.close();

    cout << "\n--- FACTURA ---\nSubtotal: Q" << subtotal << "\nDescuento: " << (descuento * 100) 
         << "%\nTotal (+IVA): Q" << fixed << setprecision(2) << v.total << "\n";
}
void reporteStockBajo() {
    ifstream arch(ARCH_PROD, ios::binary);
    Producto p; cout << "\n--- PRODUCTOS BAJO STOCK (Menor a 5 unidades) ---\n";
    while(arch.read((char*)&p, sizeof(Producto))) {
        if(p.activo && p.stock < 5) cout << p.nombre << " -> Solo quedan: " << p.stock << "\n";
    }
    arch.close();
}

void ordenarProductos(int criterio) {
    Producto arr[100]; int n = 0;
    ifstream archIn(ARCH_PROD, ios::binary);
    while(archIn.read((char*)&arr[n], sizeof(Producto)) && n < 100) { if(arr[n].activo) n++; }
    archIn.close();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            bool intercambiar = false;
            if (criterio == 1 && arr[i].precio > arr[j].precio) intercambiar = true;       
            if (criterio == 2 && arr[i].precio < arr[j].precio) intercambiar = true;       
            if (criterio == 3 && arr[i].stock > arr[j].stock) intercambiar = true;         
            if (criterio == 4 && arr[i].ventasAcumuladas < arr[j].ventasAcumuladas) intercambiar = true; 
            
            if (intercambiar) { swap(arr[i], arr[j]); }
        }
    }

    cout << "\n--- PRODUCTOS ORDENADOS ---\n";
    for(int i=0; i<n; i++) cout << arr[i].nombre << " | Precio: Q" << arr[i].precio << " | Stock: " << arr[i].stock << " | Ventas: " << arr[i].ventasAcumuladas << endl;
}

