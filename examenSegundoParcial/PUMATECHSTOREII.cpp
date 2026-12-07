// ============================================================
// UNAH - DIA-044 PROGRAMACION BASICA - II PARCIAL
// PROGRAMA #2 - TIENDA DE TECNOLOGIA "PUMA TECH STORE"
// Edras Celin Ramos 20211020157
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cstdlib>
using namespace std;

// ------------------------- CONSTANTES -------------------------
const double TASA_USD = 26.42;   // 1 USD = 26.42 Lps
const double ISV = 0.15;         // impuesto 15%
const double DESC_TRANSFER = 0.02; // descuento financiero por transferencia (2%)

// ------------------ VECTORES DE PRODUCTOS (12) ----------------
// Posicion 0..11. Todos los vectores comparten la misma posicion.
vector<int>    codigos    = {101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112};
vector<string> nombres    = {"Smartphone Puma A55", "iPhone Puma i13", "Puma Mini",
                             "PumaBook 15", "PumaGamer X", "PumaDesk",
                             "PumaTab", "PumaPad Air", "PumaPrint",
                             "Audifonos Bluetooth", "Mouse inalambrico", "Teclado mecanico"};
vector<int>    categoria  = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3}; // indice de categoria
vector<double> precios    = {6800, 19500, 1800, 18900, 32500, 14800,
                             7900, 16500, 4500, 650, 350, 1250};
vector<int>    inventario = {18, 8, 20, 10, 6, 7, 12, 6, 9, 30, 40, 15};
vector<int>    puntosProd = {120, 250, 60, 220, 350, 180, 140, 230, 90, 25, 15, 45};

// Vector de categorias
vector<string> nombreCat = {"Celulares", "Laptops", "Tablets", "Accesorios"};

// ------------------ VECTORES DE ESTADISTICAS ------------------
vector<int>    vendidos(12, 0);      // unidades vendidas por producto
vector<double> ingresos(12, 0.0);    // ingreso (neto sin ISV) por producto
vector<double> descAcum(12, 0.0);    // descuento acumulado por producto
vector<int>    metodoUsado(3, 0);    // veces usado: efectivo, transferencia, tarjeta
vector<string> nombreMetodo = {"Efectivo", "Transferencia", "Tarjeta"};

// Bancos disponibles para elegir
vector<string> bancos = {"Banco Atlantida", "Banco de Occidente", "BAC",
                         "Banco Ficohsa", "Banco Davivienda"};

// Acumuladores generales del dia
double totalDescuentos = 0, totalISV = 0, totalLps = 0;
double totalRecargos = 0, totalDescFin = 0;
int puntosGenerados = 0, puntosCanjeados = 0;

// ============================================================
//                 FUNCIONES DE VALIDACION
// ============================================================

// Quita espacios al inicio y al final
string recortar(string s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Lee una linea; si se cierra la entrada termina el programa
string leerLinea() {
    string s;
    if (!getline(cin, s)) {
        cout << "\nEntrada finalizada. Saliendo del programa...\n";
        exit(0);
    }
    return recortar(s);
}

bool soloDigitos(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

bool tieneDigitos(const string& s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= '0' && s[i] <= '9') return true;
    return false;
}

// Entero dentro de un rango
int leerEntero(string msg, int minimo, int maximo) {
    while (true) {
        cout << msg;
        string s = leerLinea();
        if (!soloDigitos(s) || s.size() > 9) {
            cout << "  Error: ingrese un numero entero valido.\n";
            continue;
        }
        int v = atoi(s.c_str());
        if (v < minimo || v > maximo) {
            cout << "  Error: el valor debe estar entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        return v;
    }
}

// Numero decimal positivo (montos)
double leerMonto(string msg) {
    while (true) {
        cout << msg;
        string s = leerLinea();
        istringstream iss(s);
        double d;
        if (!(iss >> d) || !iss.eof() || d <= 0 || d > 100000000) {
            cout << "  Error: ingrese un monto valido mayor que 0.\n";
            continue;
        }
        return d;
    }
}

// Texto no vacio; si soloLetras es true no permite numeros
string leerTexto(string msg, bool soloLetras) {
    while (true) {
        cout << msg;
        string s = leerLinea();
        if (s.empty()) {
            cout << "  Error: no puede dejar el campo vacio.\n";
            continue;
        }
        if (s.size() > 40) {
            cout << "  Error: maximo 40 caracteres.\n";
            continue;
        }
        if (soloLetras && tieneDigitos(s)) {
            cout << "  Error: este campo no debe llevar numeros.\n";
            continue;
        }
        return s;
    }
}

// Muestra la lista de bancos y devuelve el nombre del banco elegido
string elegirBanco(string msg) {
    cout << msg << "\n";
    for (size_t i = 0; i < bancos.size(); i++)
        cout << "  " << (i + 1) << ". " << bancos[i] << "\n";
    int op = leerEntero("  Seleccione un banco: ", 1, (int)bancos.size());
    return bancos[op - 1];
}

// Devuelve 'S' o 'N'
char leerSN(string msg) {
    while (true) {
        cout << msg;
        string s = leerLinea();
        if (s == "S" || s == "s") return 'S';
        if (s == "N" || s == "n") return 'N';
        cout << "  Error: responda S o N.\n";
    }
}

// Devuelve 'M' o 'F'
char leerGenero() {
    while (true) {
        cout << "Genero (M = Masculino, F = Femenino): ";
        string s = leerLinea();
        if (s == "M" || s == "m") return 'M';
        if (s == "F" || s == "f") return 'F';
        cout << "  Error: escriba M o F.\n";
    }
}

// ============================================================
//                 FUNCIONES DE PRODUCTOS
// ============================================================

// Busca un codigo dentro del vector; devuelve la posicion o -1
int buscarCodigo(int cod) {
    for (size_t i = 0; i < codigos.size(); i++)
        if (codigos[i] == cod) return (int)i;
    return -1;
}

// Verifica si un producto (por posicion) esta en el carrito
bool enCarrito(const vector<int>& cIdx, int idx) {
    for (size_t i = 0; i < cIdx.size(); i++)
        if (cIdx[i] == idx) return true;
    return false;
}

bool todoAgotado() {
    for (size_t i = 0; i < inventario.size(); i++)
        if (inventario[i] > 0) return false;
    return true;
}

void mostrarMenu() {
    cout << "\n------------------ MENU DE PRODUCTOS ------------------\n";
    cout << left << setw(8) << "Codigo" << setw(13) << "Categoria" << setw(22) << "Producto"
         << right << setw(10) << "Precio" << setw(8) << "Stock" << setw(8) << "Puntos" << "\n";
    for (size_t i = 0; i < codigos.size(); i++) {
        cout << left << setw(8) << codigos[i] << setw(13) << nombreCat[categoria[i]]
             << setw(22) << nombres[i] << right << setw(10) << precios[i];
        if (inventario[i] == 0) cout << setw(8) << "AGOTADO";
        else cout << setw(8) << inventario[i];
        cout << setw(8) << puntosProd[i] << "\n";
    }
    cout << "-------------------------------------------------------\n";
}

// Llena el carrito (vectores cIdx y cCant) y descuenta inventario
void pedirProductos(vector<int>& cIdx, vector<int>& cCant) {
    while (true) {
        if (todoAgotado()) {
            cout << "\nYa no queda inventario disponible.\n";
            return;
        }
        mostrarMenu();
        int cod = leerEntero("Codigo del producto (0 = terminar compra): ", 0, 999);
        if (cod == 0) {
            if (cIdx.empty()) {
                cout << "  Debe seleccionar al menos un producto.\n";
                continue;
            }
            return;
        }
        int idx = buscarCodigo(cod);
        if (idx == -1) {
            cout << "  Error: el codigo no existe.\n";
            continue;
        }
        if (inventario[idx] == 0) {
            cout << "  Producto agotado.\n";
            continue;
        }
        int cant = leerEntero("Cantidad: ", 1, 1000);
        if (cant > inventario[idx]) {
            cout << "  Stock insuficiente. Disponible: " << inventario[idx] << "\n";
            continue;
        }
        // Descontar inventario automaticamente
        inventario[idx] -= cant;
        if (inventario[idx] == 0) cout << "  Producto agotado.\n";

        // Si ya estaba en el carrito, se suma la cantidad
        bool encontrado = false;
        for (size_t i = 0; i < cIdx.size(); i++) {
            if (cIdx[i] == idx) {
                cCant[i] += cant;
                encontrado = true;
            }
        }
        if (!encontrado) {
            cIdx.push_back(idx);
            cCant.push_back(cant);
        }
        cout << "  Agregado: " << cant << " x " << nombres[idx] << "\n";
        char mas = leerSN("Desea agregar otro producto? (S/N): ");
        if (mas == 'N') return;
    }
}

// ============================================================
//                 FUNCIONES DE DESCUENTOS
// ============================================================

// Porcentaje de descuento (en %) que aplica a UNA linea del carrito.
// Se suman: tipo de cliente + genero + edad + promociones.
double porcentajeLinea(int idx, int tipo, char genero, int edad,
                       bool gaming, bool movil, bool oficina, bool volumen) {
    double p = 0;
    int cat = categoria[idx]; // 0 Cel, 1 Lap, 2 Tab, 3 Acc

    // Por tipo de cliente
    if (tipo == 1 && cat == 3) p += 8;   // Estudiante: Accesorios
    if (tipo == 2 && cat == 1) p += 10;  // Profesional: Laptops y Computadoras
    if (tipo == 3 && cat == 2) p += 12;  // Corporativo: Tablets y Equipos

    // Por genero
    if (genero == 'F' && cat == 3) p += 10;  // Mujeres: Accesorios
    if (genero == 'M' && cat == 1) p += 5;   // Hombres: Laptops

    // Tercera edad: 10% general
    if (edad >= 60) p += 10;

    // Promociones especiales
    if (gaming && (idx == 4 || idx == 11)) p += 7;               // Laptop Gamer + Teclado
    if (movil && (cat == 0 || idx == 9)) p += 5;                 // Celular + Audifonos
    if (oficina && (idx == 5 || idx == 8)) p += 6;               // PumaDesk + PumaPrint
    if (volumen && cat == 3) p += 4;                             // mas de 3 accesorios
    return p;
}

// ============================================================
//                 METODOS DE PAGO
// ============================================================
void procesarPago(double totalConISV, int& metodo, double& totalPagar,
                  double& recargo, double& descFin, string& detalle) {
    cout << "\n--- METODO DE PAGO ---\n";
    cout << " 1. Efectivo\n 2. Transferencia (2% de descuento financiero)\n 3. Tarjeta de credito (recargo segun cuotas)\n";
    metodo = leerEntero("Seleccione una opcion: ", 1, 3);
    recargo = 0;
    descFin = 0;
    ostringstream det;
    det << fixed << setprecision(2);

    if (metodo == 1) {
        // ---------- EFECTIVO ----------
        totalPagar = totalConISV;
        cout << "Total a pagar: L." << totalPagar << "\n";
        double monto;
        while (true) {
            monto = leerMonto("Monto recibido: L.");
            if (monto + 0.0001 >= totalPagar) break;
            cout << "  Monto insuficiente. Faltan L." << (totalPagar - monto) << "\n";
        }
        det << "Efectivo | Recibido: L." << monto << " | Cambio: L." << (monto - totalPagar);
    } else if (metodo == 2) {
        // ---------- TRANSFERENCIA ----------
        descFin = totalConISV * DESC_TRANSFER;
        totalPagar = totalConISV - descFin;
        cout << "Descuento financiero (2%): L." << descFin << "\n";
        cout << "Total a transferir: L." << totalPagar << "\n";
        double monto;
        while (true) {
            monto = leerMonto("Monto transferido (debe ser exacto): L.");
            double dif = monto - totalPagar;
            if (dif < 0) dif = -dif;
            if (dif < 0.005) break;
            cout << "  El monto debe ser exacto: L." << totalPagar << "\n";
        }
        string ref = leerTexto("Numero de referencia: ", false);
        string bOri = elegirBanco("Banco origen:");
        string bDes = elegirBanco("Banco destino:");
        det << "Transferencia | Ref: " << ref << " | Origen: " << bOri << " | Destino: " << bDes;
    } else {
        // ---------- TARJETA DE CREDITO ----------
        string num;
        while (true) {
            cout << "Numero de tarjeta (16 digitos): ";
            num = leerLinea();
            if (soloDigitos(num) && num.size() == 16) break;
            cout << "  Error: debe tener exactamente 16 digitos.\n";
        }
        string banco = elegirBanco("Banco emisor:");
        cout << "Cuotas disponibles: 1 (0%), 3 (5%), 6 (8%), 12 (12%)\n";
        int cuotas, pct;
        while (true) {
            cuotas = leerEntero("Cuotas: ", 1, 12);
            if (cuotas == 1)  { pct = 0;  break; }
            if (cuotas == 3)  { pct = 5;  break; }
            if (cuotas == 6)  { pct = 8;  break; }
            if (cuotas == 12) { pct = 12; break; }
            cout << "  Error: elija 1, 3, 6 o 12 cuotas.\n";
        }
        recargo = totalConISV * pct / 100.0;
        totalPagar = totalConISV + recargo;
        cout << "Recargo por tarjeta (" << pct << "%): L." << recargo << "\n";
        cout << "Total a cargar: L." << totalPagar << " (" << cuotas << " cuota(s) de L."
             << (totalPagar / cuotas) << ")\n";
        det << "Tarjeta ****" << num.substr(12, 4) << " | Banco: " << banco
            << " | Cuotas: " << cuotas << " | Recargo: " << pct << "%";
    }
    detalle = det.str();
}

// ============================================================
//                 ATENDER UN CLIENTE (FACTURA)
// ============================================================
void atenderCliente(int numFactura) {
    cout << "\n=========== NUEVO CLIENTE ===========\n";
    string nombre = leerTexto("Nombre del cliente: ", true);
    char genero = leerGenero();
    int edad = leerEntero("Edad: ", 1, 110);
    cout << "Tipo de cliente:\n 1. Estudiante (8% Accesorios)\n 2. Profesional (10% Laptops y Computadoras)\n 3. Corporativo (12% Tablets y Equipos)\n";
    int tipo = leerEntero("Opcion: ", 1, 3);

    // ---- Carrito (vectores) ----
    vector<int> cIdx, cCant;
    pedirProductos(cIdx, cCant);
    if (cIdx.empty()) return; // no habia inventario

    int n = cIdx.size();

    // ---- Datos para promociones ----
    bool hayCelular = false;
    int unidadesAcc = 0;
    vector<int> catPresente(4, 0);
    for (int i = 0; i < n; i++) {
        int cat = categoria[cIdx[i]];
        catPresente[cat] = 1;
        if (cat == 0) hayCelular = true;
        if (cat == 3) unidadesAcc += cCant[i];
    }
    bool gaming  = enCarrito(cIdx, 4) && enCarrito(cIdx, 11);
    bool movil   = hayCelular && enCarrito(cIdx, 9);
    bool oficina = enCarrito(cIdx, 5) && enCarrito(cIdx, 8);
    bool volumen = unidadesAcc > 3;
    int categoriasDistintas = 0;
    for (int i = 0; i < 4; i++) categoriasDistintas += catPresente[i];

    // ---- Calculo por linea ----
    vector<double> bruto(n), pct(n), descLinea(n), neto(n);
    double subtotal = 0, sumaNeto = 0, sumaDescLinea = 0;
    int puntos = 0;
    for (int i = 0; i < n; i++) {
        int p = cIdx[i];
        bruto[i] = precios[p] * cCant[i];
        pct[i] = porcentajeLinea(p, tipo, genero, edad, gaming, movil, oficina, volumen);
        descLinea[i] = bruto[i] * pct[i] / 100.0;
        neto[i] = bruto[i] - descLinea[i];
        subtotal += bruto[i];
        sumaNeto += neto[i];
        sumaDescLinea += descLinea[i];
        puntos += puntosProd[p] * cCant[i];
    }

    // ---- Compra mayor (segun subtotal) + 3 categorias ----
    double pctMayor = 0;
    if (subtotal >= 10000) pctMayor = 4;
    else if (subtotal >= 5000) pctMayor = 2;
    if (categoriasDistintas >= 3) pctMayor += 3;
    double descMayor = sumaNeto * pctMayor / 100.0;
    double baseAntesCanje = sumaNeto - descMayor;

    // ---- Canje de puntos (antes del ISV) ----
    double valorCanje = 0;
    int ptsCanje = 0;
    if (puntos >= 100) {
        cout << "\nPuntos acumulados en esta compra: " << puntos << "\n";
        cout << "Canje: 100 pts = L.50 | 200 pts = L.120 | 300+ pts = L.200\n";
        char c = leerSN("Desea canjear puntos? (S/N): ");
        if (c == 'S') {
            if (puntos >= 300)      { ptsCanje = 300; valorCanje = 200; }
            else if (puntos >= 200) { ptsCanje = 200; valorCanje = 120; }
            else                    { ptsCanje = 100; valorCanje = 50; }
            if (valorCanje > baseAntesCanje) valorCanje = baseAntesCanje; // no puede superar el total
            cout << "Se canjean " << ptsCanje << " puntos por L." << valorCanje << "\n";
        }
    }
    double baseFinal = baseAntesCanje - valorCanje;

    // ---- ISV y totales ----
    double isv = baseFinal * ISV;
    double totalConISV = baseFinal + isv;

    // ---- Pago ----
    int metodo;
    double totalPagar, recargo, descFin;
    string detallePago;
    cout << "\nTotal con ISV: L." << totalConISV << "\n";
    procesarPago(totalConISV, metodo, totalPagar, recargo, descFin, detallePago);

    // ---- Actualizar estadisticas (vectores) ----
    double factor = baseFinal / sumaNeto; // reparte descuentos extra y canje entre las lineas
    for (int i = 0; i < n; i++) {
        int p = cIdx[i];
        double ingresoLinea = neto[i] * factor;
        vendidos[p] += cCant[i];
        ingresos[p] += ingresoLinea;
        descAcum[p] += bruto[i] - ingresoLinea;
    }
    metodoUsado[metodo - 1]++;
    totalDescuentos += subtotal - baseFinal;
    totalISV += isv;
    totalLps += totalPagar;
    totalRecargos += recargo;
    totalDescFin += descFin;
    puntosGenerados += puntos;
    puntosCanjeados += ptsCanje;

    // ---- Imprimir factura ----
    cout << "\n\n==================================================================\n";
    cout << "                    PUMA TECH STORE - FACTURA #" << numFactura << "\n";
    cout << "==================================================================\n";
    cout << "Cliente: " << nombre << " | Genero: " << genero << " | Edad: " << edad << "\n";
    string nombreTipo = (tipo == 1) ? "Estudiante" : (tipo == 2) ? "Profesional" : "Corporativo";
    cout << "Tipo de cliente: " << nombreTipo << "\n";
    cout << "------------------------------------------------------------------\n";
    cout << left << setw(22) << "Producto" << right << setw(5) << "Cant" << setw(11) << "Precio"
         << setw(12) << "Subtotal" << setw(7) << "Desc%" << setw(12) << "Neto" << "\n";
    cout << "------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << left << setw(22) << nombres[cIdx[i]] << right << setw(5) << cCant[i]
             << setw(11) << precios[cIdx[i]] << setw(12) << bruto[i]
             << setw(7) << pct[i] << setw(12) << neto[i] << "\n";
    }
    cout << "------------------------------------------------------------------\n";
    cout << left << setw(40) << "Subtotal:" << right << "L." << setw(12) << subtotal << "\n";
    cout << left << setw(40) << "Descuentos por producto:" << right << "-L." << setw(11) << sumaDescLinea << "\n";
    cout << left << setw(40) << ("Descuento compra mayor/categorias (" + string(pctMayor == (int)pctMayor ? to_string((int)pctMayor) : to_string(pctMayor)) + "%):")
         << right << "-L." << setw(11) << descMayor << "\n";
    cout << left << setw(40) << "Canje de puntos:" << right << "-L." << setw(11) << valorCanje << "\n";
    cout << left << setw(40) << "Base imponible:" << right << "L." << setw(12) << baseFinal << "\n";
    cout << left << setw(40) << "ISV 15%:" << right << "L." << setw(12) << isv << "\n";
    cout << left << setw(40) << "Total con ISV:" << right << "L." << setw(12) << totalConISV << "\n";
    if (descFin > 0)
        cout << left << setw(40) << "Descuento financiero (transferencia):" << right << "-L." << setw(11) << descFin << "\n";
    if (recargo > 0)
        cout << left << setw(40) << "Recargo por tarjeta:" << right << "L." << setw(12) << recargo << "\n";
    cout << "------------------------------------------------------------------\n";
    cout << left << setw(40) << "TOTAL A PAGAR (Lempiras):" << right << "L." << setw(12) << totalPagar << "\n";
    cout << left << setw(40) << "TOTAL A PAGAR (Dolares):" << right << "$ " << setw(12) << (totalPagar / TASA_USD)
         << "   (1 USD = " << TASA_USD << ")\n";
    cout << "------------------------------------------------------------------\n";
    cout << "Pago: " << detallePago << "\n";
    cout << "Puntos ganados: " << puntos << " | Puntos canjeados: " << ptsCanje
         << " | Puntos disponibles: " << (puntos - ptsCanje) << "\n";
    cout << "==================================================================\n";
    cout << "            Gracias por su compra!\n";
}

// ============================================================
//                 MODULO DE ESTADISTICAS
// ============================================================
// Recibe un ostream: sirve igual para cout (pantalla) y ofstream (TXT)
void mostrarEstadisticas(ostream& out) {
    out << fixed << setprecision(2);
    int N = codigos.size();

    // Buscar posiciones con ciclos sobre los vectores
    int mas = 0, menos = 0, mayIng = 0, mayDesc = 0, menInv = 0;
    for (int i = 1; i < N; i++) {
        if (vendidos[i] > vendidos[mas]) mas = i;
        if (vendidos[i] < vendidos[menos]) menos = i;
        if (ingresos[i] > ingresos[mayIng]) mayIng = i;
        if (descAcum[i] > descAcum[mayDesc]) mayDesc = i;
        if (inventario[i] < inventario[menInv]) menInv = i;
    }
    int metodoTop = 0;
    for (int i = 1; i < 3; i++)
        if (metodoUsado[i] > metodoUsado[metodoTop]) metodoTop = i;

    // Ganancia (ventas netas sin ISV) por categoria
    vector<double> gananciaCat(4, 0.0);
    for (int i = 0; i < N; i++) gananciaCat[categoria[i]] += ingresos[i];

    out << "\n==================================================\n";
    out << "      ESTADISTICAS DEL DIA - PUMA TECH STORE\n";
    out << "==================================================\n";
    out << "1.  Producto mas vendido: " << nombres[mas] << " (" << vendidos[mas] << " unidades)\n";
    out << "2.  Producto menos vendido: " << nombres[menos] << " (" << vendidos[menos] << " unidades)\n";
    out << "3.  Ganancia por categoria:\n";
    for (int i = 0; i < 4; i++)
        out << "      - " << left << setw(12) << nombreCat[i] << right << ": L." << gananciaCat[i] << "\n";
    out << "4.  Total descuentos: L." << totalDescuentos << "\n";
    out << "5.  Total ISV: L." << totalISV << "\n";
    out << "6.  Total vendido: L." << totalLps << " / $" << (totalLps / TASA_USD) << "\n";
    out << "7.  Metodo de pago mas utilizado: " << nombreMetodo[metodoTop]
        << " (" << metodoUsado[metodoTop] << " veces)\n";
    out << "8.  Producto con mayor ingreso: " << nombres[mayIng] << " (L." << ingresos[mayIng] << ")\n";
    out << "9.  Producto con mayor descuento acumulado: " << nombres[mayDesc]
        << " (L." << descAcum[mayDesc] << ")\n";
    out << "10. Producto con menor inventario restante: " << nombres[menInv]
        << " (" << inventario[menInv] << " unidades)\n";
    out << "11. Total de puntos generados: " << puntosGenerados << "\n";
    out << "12. Total de puntos canjeados: " << puntosCanjeados << "\n";
    out << "13. Total recargos por tarjeta: L." << totalRecargos << "\n";
    out << "14. Total descuentos financieros: L." << totalDescFin << "\n";
    out << "==================================================\n";
}

void guardarEstadisticas() {
    ofstream archivo("estadisticas_puma_tech.txt");
    if (!archivo) {
        cout << "Error: no se pudo crear el archivo.\n";
        return;
    }
    mostrarEstadisticas(archivo);
    archivo.close();
    cout << "Archivo guardado: estadisticas_puma_tech.txt\n";
}

// ============================================================
//                         PROGRAMA PRINCIPAL
// ============================================================
int main() {
    cout << fixed << setprecision(2);
    cout << "**************************************************\n";
    cout << "        BIENVENIDO A PUMA TECH STORE\n";
    cout << "**************************************************\n";

    int numFactura = 0;
    char otro;
    do {
        if (todoAgotado()) {
            cout << "\nNo queda inventario. No se pueden atender mas clientes.\n";
            break;
        }
        numFactura++;
        atenderCliente(numFactura);
        otro = leerSN("\nDesea ingresar otro cliente? (S/N): ");
    } while (otro == 'S');

    // Estadisticas al finalizar todas las ventas
    mostrarEstadisticas(cout);
    char guardar = leerSN("Desea descargar las estadisticas en un archivo TXT? (S/N): ");
    if (guardar == 'S') guardarEstadisticas();

    cout << "\nPrograma finalizado.\n";
    return 0;
}
