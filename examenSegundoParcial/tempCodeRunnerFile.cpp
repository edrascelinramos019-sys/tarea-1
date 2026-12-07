
// ------------------ VECTORES DE ESTADISTICAS ------------------
vector<int>    vendidos(12, 0);      // unidades vendidas por producto
vector<double> ingresos(12, 0.0);    // ingreso (neto sin ISV) por producto
vector<double> descAcum(12, 0.0);    // descuento acumulado por producto
vector<int>    metodoUsado(3, 0);    // veces usado: efectivo, transferencia, tarjeta
vector<string> nombreMetodo = {"Efectivo", "Transferencia", "Tarjeta"};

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