
#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <cstdlib>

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
    int mes; 
    DetalleVenta detalles[10];
    int cantDetalles;
    double total;
};


int leerEntero(const string& msg);
double leerDouble(const string& msg);

void registrarProducto();
void listarProductos();
int buscarPorCodigo(int cod);
void buscarPorNombre();
void reporteStockBajo();
void ordenarProductos(int criterio);
void exportarTxt();
void reiniciarInventario();

void realizarVenta();
void reporteMatrizMes();

const string ARCH_PROD = "productos.dat";
const string ARCH_VENT = "ventas.dat";


int main() {
    int opcion = -1;
    do {
        cout << "\n=============================================\n"
             << "          TIENDA LA PROGRAMACION 1          \n"
             << "=============================================\n"
             << " 1. Registrar Producto    2. Listar Productos\n"
             << " 3. Buscar por Codigo     4. Buscar por Nombre\n"
             << " 5. Realizar Venta        6. Reporte Stock Bajo\n"
             << " 7. Ordenar Productos     8. Matriz Ventas/Mes\n"
             << " 9. Exportar TXT          10. Reiniciar Todo\n"
             << " 0. Salir\n"
             << "=============================================\n"
             << "Seleccione una opcion: ";
        try {
            if (!(cin >> opcion)) {
                throw runtime_error("Entrada invalida detectada en el menu principal.");
            }
            
            switch (opcion) {
                case 1: registrarProducto(); break;
                case 2: listarProductos(); break;
                case 3: { 
                    int c = leerEntero("Codigo a buscar: "); 
                    int pos = buscarPorCodigo(c); 
                    if(pos != -1) cout << "El producto existe en la posicion de archivo: " << pos << ".\n"; 
                    else cout << "Producto no registrado.\n";
                    break; 
                }
                case 4: buscarPorNombre(); break;
                case 5: realizarVenta(); break;
                case 6: reporteStockBajo(); break;
                case 7: { 
                    int crit = leerEntero("Criterios (1.Precio Asc | 2.Precio Desc | 3.Stock Asc | 4.Ventas Desc): "); 
                    if(crit < 1 || crit > 4) cout << "Criterio no valido.\n";
                    else ordenarProductos(crit); 
                    break; 
                }
                case 8: reporteMatrizMes(); break;
                case 9: exportarTxt(); break;
                case 10: reiniciarInventario(); break;
                case 0: 
                    cout << "\n=============================================\n";
                    cout << "Saliendo exitosamente del sistema...\n"; 
                    cout << "Proyecto creado por Jose Argueta\n";
                    cout << "=============================================\n";
                    break;
                default: cout << "Opcion invalida. Intente de nuevo.\n";
            }
        } catch (const exception &e) {
            cout << "\n[!] CONTROL DE ERROR INTERCEPTADO: " << e.what() << endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (opcion != 0);
    
    return 0;
}


int leerEntero(const string& msg) {
    int n;
    cout << msg;
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Debe ingresar un numero entero valido. " << msg;
    }
    return n;
}

double leerDouble(const string& msg) {
    double n;
    cout << msg;
    while (!(cin >> n) || n < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Debe ingresar un valor numerico positivo. " << msg;
    }
    return n;
}

void registrarProducto() {
    ofstream arch(ARCH_PROD, ios::binary | ios::app);
    if (!arch) throw runtime_error("Error de E/S: No se pudo abrir el archivo de productos.");
    
    Producto p;
    p.codigo = leerEntero("Codigo: ");
    if (buscarPorCodigo(p.codigo) != -1) { 
        cout << "Advertencia: El codigo ya existe en el sistema.\n"; 
        return; 
    }
    
    cout << "Nombre: "; 
    cin.ignore(); 
    cin.getline(p.nombre, 50);
    
    p.stock = leerEntero("Stock inicial: ");
    if(p.stock < 0) throw invalid_argument("El inventario inicial no puede ser un valor negativo.");
    
    p.precio = leerDouble("Precio (Q): ");
    p.ventasAcumuladas = 0; 
    p.activo = true;
    
    arch.write((char*)&p, sizeof(Producto));
    arch.close();
    cout << "Producto registrado con exito.\n";
}

void listarProductos() {
    ifstream arch(ARCH_PROD, ios::binary);
    if (!arch) {
        cout << "Aviso: No existen productos registrados actualmente.\n";
        return;
    }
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
    if (!arch) { cout << "Archivo de productos no disponible.\n"; return; }
    
    char nom[50]; 
    cout << "Nombre a buscar: "; 
    cin.ignore(); 
    cin.getline(nom, 50);
    
    Producto p; bool f = false;
    while (arch.read((char*)&p, sizeof(Producto))) {
        if (p.activo && strcmp(p.nombre, nom) == 0) {
            cout << "Encontrado! Cod: " << p.codigo << " Stock: " << p.stock << " Precio: Q" << p.precio << endl;
            f = true; break;
        }
    }
    if(!f) cout << "Producto no encontrado.\n";
    arch.close();
}

void reporteStockBajo() {
    ifstream arch(ARCH_PROD, ios::binary);
    if (!arch) return;
    Producto p; 
    cout << "\n--- PRODUCTOS BAJO STOCK (Menor a 5 unidades) ---\n";
    while(arch.read((char*)&p, sizeof(Producto))) {
        if(p.activo && p.stock < 5) cout << p.nombre << " -> Solo quedan: " << p.stock << "\n";
    }
    arch.close();
}

void ordenarProductos(int criterio) {
    Producto arr[100]; int n = 0;
    ifstream archIn(ARCH_PROD, ios::binary);
    if(!archIn) return;
    
    while(archIn.read((char*)&arr[n], sizeof(Producto)) && n < 100) { 
        if(arr[n].activo) n++; 
    }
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
    for(int i=0; i<n; i++) {
        cout << arr[i].nombre << " | Precio: Q" << arr[i].precio 
             << " | Stock: " << arr[i].stock << " | Ventas: " << arr[i].ventasAcumuladas << endl;
    }
}

void exportarTxt() {
    ifstream archB(ARCH_PROD, ios::binary);
    ofstream archT("reporte_inventario.txt");
    if(!archB || !archT) throw runtime_error("Error de exportacion: Archivos inaccesibles.");
    
    Producto p;
    archT << "--- REPORTE FINAL DE INVENTARIO ---\n";
    while(archB.read((char*)&p, sizeof(Producto))) {
        if(p.activo) archT << "Cod: " << p.codigo << " | " << p.nombre << " | Stock: " << p.stock << " | Precio: Q" << p.precio << "\n";
    }
    archB.close(); archT.close();
    cout << "Reporte exportado exitosamente a 'reporte_inventario.txt'\n";
}

void reiniciarInventario() {
    int conf = leerEntero("¿Esta seguro de borrar todo? (1=Si, 0=No): ");
    if(conf == 1) {
        ofstream p(ARCH_PROD, ios::trunc); p.close();
        ofstream v(ARCH_VENT, ios::trunc); v.close();
        cout << "Inventario y ventas reiniciados por completo.\n";
    }
}

void realizarVenta() {
    Venta v; 
    v.idVenta = rand() % 1000; 
    v.cantDetalles = 0; 
    v.total = 0;
    
    v.mes = leerEntero("Ingrese el mes de la venta (1-12): ");
    if (v.mes < 1 || v.mes > 12) throw out_of_range("El mes ingresado esta fuera del rango academico permitido (1-12).");

    int continuar = 1, cantArticulosTotales = 0;
    double subtotal = 0;

    fstream archProd(ARCH_PROD, ios::binary | ios::in | ios::out);
    if (!archProd) throw runtime_error("Fallo de Inventario: No se pudo verificar la existencia de stock.");

    while (continuar == 1 && v.cantDetalles < 10) {
        int cod = leerEntero("Codigo del producto: ");
        int pos = buscarPorCodigo(cod);
        if (pos == -1) { cout << "El producto no existe o fue dado de baja.\n"; continue; }

        Producto p;
        archProd.seekg(pos * sizeof(Producto));
        archProd.read((char*)&p, sizeof(Producto));

        int cant = leerEntero("Cantidad a comprar: ");
        if (cant <= 0) { cout << "Cantidad no permitida.\n"; continue; }
        if (cant > p.stock) { cout << "Stock insuficiente. Disponible en tienda: " << p.stock << endl; continue; }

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
    if (!archVent) throw runtime_error("Error de base de datos: No se pudo guardar la factura de venta.");
    archVent.write((char*)&v, sizeof(Venta));
    archVent.close();

    cout << "\n--- FACTURA DE VENTA ---\nSubtotal: Q" << subtotal << "\nDescuento aplicado: " << (descuento * 100) 
         << "%\nTotal final (+IVA): Q" << fixed << setprecision(2) << v.total << "\n";
}

void reporteMatrizMes() { 
    double ventasPorMes[12][50];
    memset(ventasPorMes, 0, sizeof(ventasPorMes));

    ifstream arch(ARCH_VENT, ios::binary);
    if (!arch) { cout << "No hay registro de ventas historicas todavia.\n"; return; }
    
    Venta v;
    while(arch.read((char*)&v, sizeof(Venta))) {
        if(v.mes < 1 || v.mes > 12) continue;
        for(int i = 0; i < v.cantDetalles; i++) {
            int posProd = buscarPorCodigo(v.detalles[i].codigoProducto);
            if(posProd != -1 && posProd < 50) {
                ventasPorMes[v.mes - 1][posProd] += v.detalles[i].subtotalProd;
            }
        }
    }
    arch.close();

    cout << "\n--- RECAUDACIÓN POR MES DE PRODUCTOS EN SISTEMA (MATRIZ) ---\nMes\tProd_Pos(0)\tProd_Pos(1)\tProd_Pos(2)\n";
    for(int m=0; m<12; m++) {
        cout << "Mes " << (m+1) << ":\tQ" << ventasPorMes[m][0] << "\t\tQ" << ventasPorMes[m][1] << "\t\tQ" << ventasPorMes[m][2] << "\n";
    }
}