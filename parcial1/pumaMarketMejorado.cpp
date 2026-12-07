/*
  Edras Celin Ramos 20211020157
*/
#include <iostream>  // Permite utilizar cout y cin
#include <string>    // Permite utilizar variables de texto
#include <iomanip>   // Permite mostrar decimales con setprecision
#include <limits>    // Permite limpiar entradas invalidas de cin
using namespace std;

int main() {

    // ==========================================
    // 1. REGISTRO DE DATOS DEL CLIENTE
    // ==========================================

    string nombreCliente;
    char sexoCliente;
    int edadCliente, tipoCliente, diaSemana;

    cout << "======================================" << endl;
    cout << "       PUMA SUPER-MARKET" << endl;
    cout << "======================================" << endl;

    // Solicitar el nombre del cliente
    cout << "Ingrese el nombre del cliente: ";
    getline(cin, nombreCliente);

    // Validar sexo hasta que ingrese M, m, F o f
    do {
        cout << "Ingrese el sexo (M/F): ";
        cin >> sexoCliente;

        if (sexoCliente != 'M' && sexoCliente != 'm' &&
            sexoCliente != 'F' && sexoCliente != 'f') {
            cout << "Sexo de cliente incorrecto. Intente de nuevo." << endl;
        }
    } while (sexoCliente != 'M' && sexoCliente != 'm' &&
             sexoCliente != 'F' && sexoCliente != 'f');

    // Validar edad hasta que este entre 15 y 100
    do {
        cout << "Ingrese la edad (15 a 100): ";
        cin >> edadCliente;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            edadCliente = -1;
        }

        if (edadCliente < 15 || edadCliente > 100) {
            cout << "Edad fuera de rango. Debe estar entre 15 y 100." << endl;
        }
    } while (edadCliente < 15 || edadCliente > 100);

    // Seleccionar y validar el tipo de cliente
    do {
        cout << "\nTIPO DE CLIENTE" << endl;
        cout << "1. Cliente estrella" << endl;
        cout << "2. Cliente regular" << endl;
        cout << "3. Cliente nuevo" << endl;
        cout << "Seleccione: ";
        cin >> tipoCliente;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            tipoCliente = 0;
        }

        if (tipoCliente < 1 || tipoCliente > 3) {
            cout << "Tipo de cliente incorrecto. Seleccione 1, 2 o 3." << endl;
        }
    } while (tipoCliente < 1 || tipoCliente > 3);

    // Seleccionar y validar el dia de la semana
    do {
        cout << "\nDIA DE LA SEMANA" << endl;
        cout << "1. Lunes" << endl;
        cout << "2. Martes" << endl;
        cout << "3. Miercoles" << endl;
        cout << "4. Jueves" << endl;
        cout << "5. Viernes" << endl;
        cout << "6. Sabado" << endl;
        cout << "7. Domingo" << endl;
        cout << "Seleccione: ";
        cin >> diaSemana;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            diaSemana = 0;
        }

        if (diaSemana < 1 || diaSemana > 7) {
            cout << "Dia incorrecto. Ingrese un numero entre 1 y 7." << endl;
        }
    } while (diaSemana < 1 || diaSemana > 7);

    // ==========================================
    // 2. DECLARACION DE PRECIOS
    // ==========================================

    // Precios de verduras por libra
    double precioTomate = 10;
    double precioRepollo = 15;
    double precioPapas = 17;

    // Precios de carnes por libra
    double precioCarneMolida = 50;
    double precioCarneCerdo = 70;
    double precioCarneAsar = 75;

    // Precios de licores por unidad
    double precioCervezaNac = 50;
    double precioCervezaExt = 80;
    double precioVino = 200;
    double precioVodka = 100;

    // ==========================================
    // 3. DECLARACION DEL INVENTARIO
    // ==========================================

    // Cantidades disponibles de verduras
    double stockTomate = 100;
    double stockRepollo = 60;
    double stockPapas = 115;

    // Cantidades disponibles de carnes
    double stockCarneMolida = 100;
    double stockCarneCerdo = 100;
    double stockCarneAsar = 100;

    // ==========================================
    // 4. VARIABLES PARA REGISTRAR LAS COMPRAS
    // ==========================================

    // Cantidad de libras de verduras compradas
    double librasTomate = 0;
    double librasRepollo = 0;
    double librasPapas = 0;

    // Cantidad de libras de carnes compradas
    double librasCarneMolida = 0;
    double librasCarneCerdo = 0;
    double librasCarneAsar = 0;

    // Cantidad de licores comprados
    double cervezaNac = 0;
    double cervezaExt = 0;
    double vino = 0;
    double vodka = 0;

    // Variables para almacenar los subtotales
    double subtotalVerduras = 0;
    double subtotalCarnes = 0;
    double subtotalLicores = 0;

    // Subtotales individuales de verduras
    double subtotalTomates = 0;
    double subtotalRepollo = 0;
    double subtotalPapas = 0;

    // Subtotales individuales de carnes
    double subtotalMolida = 0;
    double subtotalCerdo = 0;
    double subtotalAsar = 0;

    // ==========================================
    // 5. MENU PRINCIPAL DE COMPRAS
    // ==========================================

    char opcionMenu;

    // El ciclo permite realizar varias compras
    // hasta que el usuario seleccione la opcion S
    do {

        cout << "\n======================================" << endl;
        cout << "          MENU DE PRODUCTOS" << endl;
        cout << "======================================" << endl;

        cout << "V. Verduras" << endl;
        cout << "C. Carnes" << endl;
        cout << "L. Licores" << endl;
        cout << "S. Salir y generar factura" << endl;

        cout << "Seleccione una opcion: ";
        cin >> opcionMenu;

        // SWITCH permite seleccionar la categoria
        // de productos que el cliente desea comprar
        switch (opcionMenu) {

            // ==================================
            // 6. COMPRA DE VERDURAS
            // ==================================

            case 'V':
            case 'v': {

                int opcionVerduras;
                double cantidad;

                do {
                    cout << "\n--- VERDURAS ---" << endl;
                    cout << "1. Tomates - L.10.00 por libra" << endl;
                    cout << "2. Repollo - L.15.00 por libra" << endl;
                    cout << "3. Papas - L.17.00 por libra" << endl;
                    cout << "Seleccione (1-3): ";
                    cin >> opcionVerduras;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        opcionVerduras = 0;
                    }

                    if (opcionVerduras < 1 || opcionVerduras > 3) {
                        cout << "Opcion para verduras incorrecta. Intente de nuevo." << endl;
                    }
                } while (opcionVerduras < 1 || opcionVerduras > 3);

                do {
                    cout << "Ingrese las libras: ";
                    cin >> cantidad;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cantidad = -1;
                    }

                    if (cantidad <= 0) {
                        cout << "Cantidad incorrecta. Ingrese un numero mayor a 0." << endl;
                    }
                } while (cantidad <= 0);

                switch (opcionVerduras) {

                    case 1:
                        if (cantidad <= stockTomate) {
                            librasTomate += cantidad;
                            stockTomate -= cantidad;
                            subtotalTomates += cantidad * precioTomate;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;

                    case 2:
                        if (cantidad <= stockRepollo) {
                            librasRepollo += cantidad;
                            stockRepollo -= cantidad;
                            subtotalRepollo += cantidad * precioRepollo;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;

                    case 3:
                        if (cantidad <= stockPapas) {
                            librasPapas += cantidad;
                            stockPapas -= cantidad;
                            subtotalPapas += cantidad * precioPapas;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;
                }

                break;
            }

            // ==================================
            // 7. COMPRA DE CARNES
            // ==================================

            case 'C':
            case 'c': {

                int opcionCarnes;
                double cantidad;

                do {
                    cout << "\n--- CARNES ---" << endl;
                    cout << "4. Carne molida - L.50.00" << endl;
                    cout << "5. Carne de cerdo - L.70.00" << endl;
                    cout << "6. Carne para asar - L.75.00" << endl;
                    cout << "Seleccione (4-6): ";
                    cin >> opcionCarnes;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        opcionCarnes = 0;
                    }

                    if (opcionCarnes < 4 || opcionCarnes > 6) {
                        cout << "Opcion de carne incorrecta. Intente de nuevo." << endl;
                    }
                } while (opcionCarnes < 4 || opcionCarnes > 6);

                do {
                    cout << "Ingrese las libras: ";
                    cin >> cantidad;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cantidad = -1;
                    }

                    if (cantidad <= 0) {
                        cout << "Cantidad incorrecta. Ingrese un numero mayor a 0." << endl;
                    }
                } while (cantidad <= 0);

                switch (opcionCarnes) {

                    case 4:
                        if (cantidad <= stockCarneMolida) {
                            librasCarneMolida += cantidad;
                            stockCarneMolida -= cantidad;
                            subtotalMolida += cantidad * precioCarneMolida;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;

                    case 5:
                        if (cantidad <= stockCarneCerdo) {
                            librasCarneCerdo += cantidad;
                            stockCarneCerdo -= cantidad;
                            subtotalCerdo += cantidad * precioCarneCerdo;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;

                    case 6:
                        if (cantidad <= stockCarneAsar) {
                            librasCarneAsar += cantidad;
                            stockCarneAsar -= cantidad;
                            subtotalAsar += cantidad * precioCarneAsar;
                            cout << "Compra registrada." << endl;
                        }
                        else {
                            cout << "Cantidad supera el stock." << endl;
                        }
                        break;
                }

                break;
            }

            // ==================================
            // 8. COMPRA DE LICORES
            // ==================================

            case 'L':
            case 'l': {

                int opcionLicores;
                double cantidad;

                // Verificar que el cliente sea mayor de edad
                if (edadCliente < 18) {
                    cout << "PROHIBIDO: Venta de licores denegada a menores de 18 anos." << endl;
                    break;
                }

                do {
                    cout << "\n--- LICORES ---" << endl;
                    cout << "7. Cerveza nacional - L.50.00" << endl;
                    cout << "8. Cerveza extranjera - L.80.00" << endl;
                    cout << "9. Vino - L.200.00" << endl;
                    cout << "10. Vodka - L.100.00" << endl;
                    cout << "Seleccione (7-10): ";
                    cin >> opcionLicores;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        opcionLicores = 0;
                    }

                    if (opcionLicores < 7 || opcionLicores > 10) {
                        cout << "Opcion de licor incorrecta. Intente de nuevo." << endl;
                    }
                } while (opcionLicores < 7 || opcionLicores > 10);

                do {
                    cout << "Ingrese la cantidad: ";
                    cin >> cantidad;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cantidad = -1;
                    }

                    if (cantidad <= 0) {
                        cout << "Cantidad incorrecta. Ingrese un numero mayor a 0." << endl;
                    }
                } while (cantidad <= 0);

                switch (opcionLicores) {

                    case 7:
                        cervezaNac += cantidad;
                        cout << "Compra registrada." << endl;
                        break;

                    case 8:
                        cervezaExt += cantidad;
                        cout << "Compra registrada." << endl;
                        break;

                    case 9:
                        vino += cantidad;
                        cout << "Compra registrada." << endl;
                        break;

                    case 10:
                        vodka += cantidad;
                        cout << "Compra registrada." << endl;
                        break;
                }

                break;
            }

            // Salir del menu y pasar a generar la factura
            case 'S':
            case 's':
                cout << "\nGenerando factura..." << endl;
                break;

            default:
                cout << "Opcion incorrecta. Ingrese V, C, L o S." << endl;
        }

    } while (opcionMenu != 'S' && opcionMenu != 's');

    // ==========================================
    // 9. CALCULO DE LOS SUBTOTALES GENERALES
    // ==========================================

    subtotalVerduras = subtotalTomates + subtotalRepollo + subtotalPapas;
    subtotalCarnes = subtotalMolida + subtotalCerdo + subtotalAsar;

    subtotalLicores =
        cervezaNac * precioCervezaNac +
        cervezaExt * precioCervezaExt +
        vino * precioVino +
        vodka * precioVodka;

    // ==========================================
    // 10. DESCUENTO POR COMPRA DE CARNES
    // ==========================================

    int contadorTiposCarnes = 0;
    double descuentoSegundoProducto = 0;

    if (librasCarneMolida > 0) {
        contadorTiposCarnes++;
    }

    if (librasCarneCerdo > 0) {
        contadorTiposCarnes++;
    }

    if (librasCarneAsar > 0) {
        contadorTiposCarnes++;
    }

    if (contadorTiposCarnes >= 2) {

        if (librasCarneMolida > 0 && librasCarneCerdo > 0 &&
            librasCarneAsar > 0) {
            descuentoSegundoProducto = subtotalCerdo * 0.50;
        }
        else if (librasCarneMolida > 0 && librasCarneCerdo > 0) {
            descuentoSegundoProducto = subtotalCerdo * 0.50;
        }
        else if (librasCarneMolida > 0 && librasCarneAsar > 0) {
            descuentoSegundoProducto = subtotalAsar * 0.50;
        }
        else if (librasCarneCerdo > 0 && librasCarneAsar > 0) {
            descuentoSegundoProducto = subtotalAsar * 0.50;
        }
    }

    // ==========================================
    // 11. DESCUENTO POR SIX-PACK
    // ==========================================

    double totalCervezas = cervezaNac + cervezaExt;
    int sixPacks = (int)totalCervezas / 6;
    double descuentoSixPack = sixPacks * 10;

    // ==========================================
    // 12. DESCUENTO SEGUN TIPO DE CLIENTE
    // ==========================================

    double descuentoTipoCliente = 0;

    if (tipoCliente == 1) {
        descuentoTipoCliente = (subtotalCarnes + subtotalVerduras) * 0.04;
    }
    else if (tipoCliente == 2) {
        descuentoTipoCliente = subtotalCarnes * 0.03;
    }
    else if (tipoCliente == 3) {
        descuentoTipoCliente = subtotalLicores * 0.02;
    }

    // ==========================================
    // 13. DESCUENTO SEGUN DIA DE LA SEMANA
    // ==========================================

    double descuentoDiaSemana = 0;

    if (diaSemana == 1 || diaSemana == 3) {
        descuentoDiaSemana =
            (subtotalVerduras + subtotalCarnes + subtotalLicores) * 0.03;
    }

    // ==========================================
    // 14. DESCUENTO DE TERCERA EDAD
    // ==========================================

    double descuentoTerceraEdad = 0;

    if (diaSemana == 5 && edadCliente >= 65) {
        descuentoTerceraEdad =
            (subtotalVerduras + subtotalCarnes + subtotalLicores) * 0.10;
    }

    // ==========================================
    // 15. SUMA DE TODOS LOS DESCUENTOS
    // ==========================================

    double totalDescuentos =
        descuentoTipoCliente +
        descuentoDiaSemana +
        descuentoTerceraEdad +
        descuentoSegundoProducto +
        descuentoSixPack;

    // ==========================================
    // 16. CALCULO DE IMPUESTOS Y TOTAL A PAGAR
    // ==========================================

    double subtotalGeneral =
        subtotalVerduras + subtotalCarnes + subtotalLicores;

    double isvGeneral =
        (subtotalGeneral - totalDescuentos) * 0.15;

    double isvAdicionalLicores = subtotalLicores * 0.03;

    double totalImpuestos = isvGeneral + isvAdicionalLicores;

    double totalPagarLempiras =
        (subtotalGeneral - totalDescuentos) + totalImpuestos;

    double tipoCambioUSD = 24.50;
    double totalPagarDolares = totalPagarLempiras / tipoCambioUSD;

    // ==========================================
    // 17. GENERACION DE LA FACTURA
    // ==========================================

    cout << fixed << setprecision(2);

    cout << "\n\n========================================" << endl;
    cout << "         FACTURA PUMA SUPER-MARKET" << endl;
    cout << "========================================" << endl;

    cout << "Cliente: " << nombreCliente << endl;
    cout << "Sexo: " << sexoCliente << endl;
    cout << "Edad: " << edadCliente << endl;

    cout << "\n--------- DETALLE DE COMPRAS ---------" << endl;

    if (subtotalGeneral == 0) {
        cout << "No se realizaron compras." << endl;
    }

    // Mostrar verduras solo si hubo compras en esa categoria
    if (subtotalVerduras > 0) {
        cout << "\nVERDURAS" << endl;
        if (librasTomate > 0) {
            cout << "Tomates: " << librasTomate << " lbs. L." << subtotalTomates << endl;
        }
        if (librasRepollo > 0) {
            cout << "Repollo: " << librasRepollo << " lbs. L." << subtotalRepollo << endl;
        }
        if (librasPapas > 0) {
            cout << "Papas: " << librasPapas << " lbs. L." << subtotalPapas << endl;
        }
    }

    // Mostrar carnes solo si hubo compras en esa categoria
    if (subtotalCarnes > 0) {
        cout << "\nCARNES" << endl;
        if (librasCarneMolida > 0) {
            cout << "Carne molida: " << librasCarneMolida << " lbs. L." << subtotalMolida << endl;
        }
        if (librasCarneCerdo > 0) {
            cout << "Carne cerdo: " << librasCarneCerdo << " lbs. L." << subtotalCerdo << endl;
        }
        if (librasCarneAsar > 0) {
            cout << "Carne asar: " << librasCarneAsar << " lbs. L." << subtotalAsar << endl;
        }
    }

    // Mostrar licores solo si hubo compras en esa categoria
    if (subtotalLicores > 0) {
        cout << "\nLICORES" << endl;
        if (cervezaNac > 0) {
            cout << "Cerveza nacional: " << cervezaNac << " L." << cervezaNac * precioCervezaNac << endl;
        }
        if (cervezaExt > 0) {
            cout << "Cerveza extranjera: " << cervezaExt << " L." << cervezaExt * precioCervezaExt << endl;
        }
        if (vino > 0) {
            cout << "Vino: " << vino << " L." << vino * precioVino << endl;
        }
        if (vodka > 0) {
            cout << "Vodka: " << vodka << " L." << vodka * precioVodka << endl;
        }
    }

    // Mostrar el resumen economico
    cout << "\n--------- RESUMEN DE FACTURA ---------" << endl;

    if (subtotalVerduras > 0) {
        cout << "Subtotal verduras: L." << subtotalVerduras << endl;
    }
    if (subtotalCarnes > 0) {
        cout << "Subtotal carnes: L." << subtotalCarnes << endl;
    }
    if (subtotalLicores > 0) {
        cout << "Subtotal licores: L." << subtotalLicores << endl;
    }

    cout << "Subtotal general: L." << subtotalGeneral << endl;

    // Mostrar solo los descuentos aplicados
    if (totalDescuentos > 0) {
        cout << "\nDESCUENTOS" << endl;

        if (descuentoTipoCliente > 0) {
            cout << "Descuento tipo cliente: L." << descuentoTipoCliente << endl;
        }
        if (descuentoDiaSemana > 0) {
            cout << "Descuento dia: L." << descuentoDiaSemana << endl;
        }
        if (descuentoTerceraEdad > 0) {
            cout << "Descuento tercera edad: L." << descuentoTerceraEdad << endl;
        }
        if (descuentoSegundoProducto > 0) {
            cout << "Descuento segunda carne: L." << descuentoSegundoProducto << endl;
        }
        if (descuentoSixPack > 0) {
            cout << "Descuento Six-Pack: L." << descuentoSixPack << endl;
        }

        cout << "Total descuentos: L." << totalDescuentos << endl;
    }

    // Mostrar los impuestos calculados
    cout << "\nIMPUESTOS" << endl;

    cout << "ISV general 15%: L." << isvGeneral << endl;
    if (isvAdicionalLicores > 0) {
        cout << "ISV adicional licores 3%: L." << isvAdicionalLicores << endl;
    }
    cout << "Total impuestos: L." << totalImpuestos << endl;

    // Mostrar el resultado final de la compra
    cout << "\n========================================" << endl;
    cout << "TOTAL A PAGAR: L." << totalPagarLempiras << endl;
    cout << "TOTAL EN DOLARES: $" << totalPagarDolares << endl;
    cout << "========================================" << endl;

    cout << "\nGracias por su compra." << endl;

    return 0;
}