/*
  Edras Celin Ramos 
*/
#include <iostream>  // Permite utilizar cout y cin
#include <string>    // Permite utilizar variables de texto
#include <iomanip>   // Permite mostrar decimales con setprecision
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

    // Solicitar los datos personales del cliente
    cout << "Ingrese el nombre del cliente: ";
    getline(cin, nombreCliente);

    cout << "Ingrese el sexo (M/F): ";
    cin >> sexoCliente;

    // Verificar que el sexo ingresado sea valido
    if (sexoCliente != 'M' && sexoCliente != 'm' &&
        sexoCliente != 'F' && sexoCliente != 'f') {

        cout << "Sexo de cliente incorrecto." << endl;
        return 0;
    }

    cout << "Ingrese la edad: ";
    cin >> edadCliente;

    // Verificar que la edad este dentro del rango permitido
    if (edadCliente < 15 || edadCliente > 100) {
        cout << "Edad fuera de rango." << endl;
        return 0;
    }

    // Seleccionar el tipo de cliente
    cout << "\nTIPO DE CLIENTE" << endl;
    cout << "1. Cliente estrella" << endl;
    cout << "2. Cliente regular" << endl;
    cout << "3. Cliente nuevo" << endl;
    cout << "Seleccione: ";
    cin >> tipoCliente;

    // Validar la opcion seleccionada
    if (tipoCliente < 1 || tipoCliente > 3) {
        cout << "Tipo de cliente incorrecto." << endl;
        return 0;
    }

    // Seleccionar el dia de la semana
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

    // Comprobar que el dia seleccionado sea correcto
    if (diaSemana < 1 || diaSemana > 7) {
        cout << "Ingrese un numero entre 1 y 7." << endl;
        return 0;
    }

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

                cout << "\n--- VERDURAS ---" << endl;
                cout << "1. Tomates - L.10.00 por libra" << endl;
                cout << "2. Repollo - L.15.00 por libra" << endl;
                cout << "3. Papas - L.17.00 por libra" << endl;

                cout << "Seleccione: ";
                cin >> opcionVerduras;

                cout << "Ingrese las libras: ";
                cin >> cantidad;

                // No permitir cantidades iguales o menores a cero
                if (cantidad <= 0) {
                    cout << "Cantidad incorrecta." << endl;
                }
                else {

                    // Identificar la verdura seleccionada
                    switch (opcionVerduras) {

                        case 1:

                            // Comprobar si existe suficiente inventario
                            if (cantidad <= stockTomate) {

                                // Acumular la cantidad comprada
                                librasTomate += cantidad;

                                // Restar las libras del inventario
                                stockTomate -= cantidad;

                                // Calcular y acumular el subtotal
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

                        default:
                            cout << "Opcion para verduras incorrecta." << endl;
                    }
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

                cout << "\n--- CARNES ---" << endl;
                cout << "4. Carne molida - L.50.00" << endl;
                cout << "5. Carne de cerdo - L.70.00" << endl;
                cout << "6. Carne para asar - L.75.00" << endl;

                cout << "Seleccione: ";
                cin >> opcionCarnes;

                cout << "Ingrese las libras: ";
                cin >> cantidad;

                // Validar que la cantidad sea positiva
                if (cantidad <= 0) {
                    cout << "Cantidad incorrecta." << endl;
                }
                else {

                    // Identificar el tipo de carne
                    switch (opcionCarnes) {

                        case 4:

                            // Verificar disponibilidad de carne molida
                            if (cantidad <= stockCarneMolida) {

                                librasCarneMolida += cantidad;
                                stockCarneMolida -= cantidad;

                                // Calcular el subtotal de la compra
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

                        default:
                            cout << "Opcion de carne incorrecta." << endl;
                    }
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

                cout << "\n--- LICORES ---" << endl;
                cout << "7. Cerveza nacional - L.50.00" << endl;
                cout << "8. Cerveza extranjera - L.80.00" << endl;
                cout << "9. Vino - L.200.00" << endl;
                cout << "10. Vodka - L.100.00" << endl;

                cout << "Seleccione: ";
                cin >> opcionLicores;

                cout << "Ingrese la cantidad: ";
                cin >> cantidad;

                if (cantidad <= 0) {
                    cout << "Cantidad incorrecta." << endl;
                }
                else {

                    // Registrar el licor seleccionado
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

                        default:
                            cout << "Opcion de licor incorrecta." << endl;
                    }
                }

                break;
            }

            // Salir del menu y pasar a generar la factura
            case 'S':
            case 's':
                cout << "\nGenerando factura..." << endl;
                break;

            default:
                cout << "Opcion incorrecta." << endl;
        }

    } while (opcionMenu != 'S' && opcionMenu != 's');

    // ==========================================
    // 9. CALCULO DE LOS SUBTOTALES GENERALES
    // ==========================================

    // Sumar los subtotales de todas las verduras
    subtotalVerduras = subtotalTomates + subtotalRepollo + subtotalPapas;

    // Sumar los subtotales de todas las carnes
    subtotalCarnes = subtotalMolida + subtotalCerdo + subtotalAsar;

    // Multiplicar la cantidad de licores por sus respectivos precios
    subtotalLicores =
        cervezaNac * precioCervezaNac +
        cervezaExt * precioCervezaExt +
        vino * precioVino +
        vodka * precioVodka;

    // ==========================================
    // 10. DESCUENTO POR COMPRA DE CARNES
    // ==========================================

    // Contar cuantos tipos diferentes de carne compro el cliente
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

    // Si compro dos o mas tipos de carne, aplicar descuento
    if (contadorTiposCarnes >= 2) {

        // Si compro los tres tipos, aplicar descuento al cerdo
        if (librasCarneMolida > 0 && librasCarneCerdo > 0 &&
            librasCarneAsar > 0) {

            descuentoSegundoProducto = subtotalCerdo * 0.50;
        }

        // Si compro molida y cerdo, aplicar descuento al cerdo
        else if (librasCarneMolida > 0 && librasCarneCerdo > 0) {

            descuentoSegundoProducto = subtotalCerdo * 0.50;
        }

        // Si compro molida y asar, aplicar descuento a asar
        else if (librasCarneMolida > 0 && librasCarneAsar > 0) {

            descuentoSegundoProducto = subtotalAsar * 0.50;
        }

        // Si compro cerdo y asar, aplicar descuento a asar
        else if (librasCarneCerdo > 0 && librasCarneAsar > 0) {

            descuentoSegundoProducto = subtotalAsar * 0.50;
        }
    }

    // ==========================================
    // 11. DESCUENTO POR SIX-PACK
    // ==========================================

    // Sumar todas las cervezas compradas
    double totalCervezas = cervezaNac + cervezaExt;

    // Dividir entre 6 para conocer cuantos Six-Pack completos compro
    int sixPacks = (int)totalCervezas / 6;

    // Aplicar L.10 de descuento por cada Six-Pack
    double descuentoSixPack = sixPacks * 10;

    // ==========================================
    // 12. DESCUENTO SEGUN TIPO DE CLIENTE
    // ==========================================

    double descuentoTipoCliente = 0;

    // Cliente estrella: 4% en carnes y verduras
    if (tipoCliente == 1) {
        descuentoTipoCliente = (subtotalCarnes + subtotalVerduras) * 0.04;
    }

    // Cliente regular: 3% en carnes
    else if (tipoCliente == 2) {
        descuentoTipoCliente = subtotalCarnes * 0.03;
    }

    // Cliente nuevo: 2% en licores
    else if (tipoCliente == 3) {
        descuentoTipoCliente = subtotalLicores * 0.02;
    }

    // ==========================================
    // 13. DESCUENTO SEGUN DIA DE LA SEMANA
    // ==========================================

    double descuentoDiaSemana = 0;

    // Lunes y miercoles: descuento del 3% en todos los productos
    if (diaSemana == 1 || diaSemana == 3) {

        descuentoDiaSemana =
            (subtotalVerduras + subtotalCarnes + subtotalLicores) * 0.03;
    }

    // ==========================================
    // 14. DESCUENTO DE TERCERA EDAD
    // ==========================================

    double descuentoTerceraEdad = 0;

    // Los viernes, los clientes de 65 anos o mas reciben 10%
    if (diaSemana == 5 && edadCliente >= 65) {

        descuentoTerceraEdad =
            (subtotalVerduras + subtotalCarnes + subtotalLicores) * 0.10;
    }

    // ==========================================
    // 15. SUMA DE TODOS LOS DESCUENTOS
    // ==========================================

    // Sumar los descuentos obtenidos anteriormente
    double totalDescuentos =
        descuentoTipoCliente +
        descuentoDiaSemana +
        descuentoTerceraEdad +
        descuentoSegundoProducto +
        descuentoSixPack;

    // ==========================================
    // 16. CALCULO DE IMPUESTOS Y TOTAL A PAGAR
    // ==========================================

    // Sumar todos los productos antes de aplicar descuentos
    double subtotalGeneral =
        subtotalVerduras + subtotalCarnes + subtotalLicores;

    // Calcular el ISV general del 15% despues de los descuentos
    double isvGeneral =
        (subtotalGeneral - totalDescuentos) * 0.15;

    // Calcular el impuesto adicional del 3% sobre los licores
    double isvAdicionalLicores = subtotalLicores * 0.03;

    // Sumar todos los impuestos
    double totalImpuestos = isvGeneral + isvAdicionalLicores;

    // Restar los descuentos y sumar los impuestos
    double totalPagarLempiras =
        (subtotalGeneral - totalDescuentos) + totalImpuestos;

    // Convertir el total de lempiras a dolares
    double tipoCambioUSD = 24.50;

    double totalPagarDolares = totalPagarLempiras / tipoCambioUSD;

    // ==========================================
    // 17. GENERACION DE LA FACTURA
    // ==========================================

    // Mostrar los valores monetarios con dos decimales
    cout << fixed << setprecision(2);

    cout << "\n\n========================================" << endl;
    cout << "         FACTURA PUMA SUPER-MARKET" << endl;
    cout << "========================================" << endl;

    // Mostrar los datos del cliente
    cout << "Cliente: " << nombreCliente << endl;
    cout << "Sexo: " << sexoCliente << endl;
    cout << "Edad: " << edadCliente << endl;

    // Mostrar el detalle de las compras
    cout << "\n--------- DETALLE DE COMPRAS ---------" << endl;

    cout << "\nVERDURAS" << endl;
    cout << "Tomates: " << librasTomate << " lbs. L." << subtotalTomates << endl;
    cout << "Repollo: " << librasRepollo << " lbs. L." << subtotalRepollo << endl;
    cout << "Papas: " << librasPapas << " lbs. L." << subtotalPapas << endl;

    cout << "\nCARNES" << endl;
    cout << "Carne molida: " << librasCarneMolida << " lbs. L." << subtotalMolida << endl;
    cout << "Carne cerdo: " << librasCarneCerdo << " lbs. L." << subtotalCerdo << endl;
    cout << "Carne asar: " << librasCarneAsar << " lbs. L." << subtotalAsar << endl;

    cout << "\nLICORES" << endl;
    cout << "Cerveza nacional: " << cervezaNac << " L." << cervezaNac * precioCervezaNac << endl;
    cout << "Cerveza extranjera: " << cervezaExt << " L." << cervezaExt * precioCervezaExt << endl;
    cout << "Vino: " << vino << " L." << vino * precioVino << endl;
    cout << "Vodka: " << vodka << " L." << vodka * precioVodka << endl;

    // Mostrar el resumen economico
    cout << "\n--------- RESUMEN DE FACTURA ---------" << endl;

    cout << "Subtotal verduras: L." << subtotalVerduras << endl;
    cout << "Subtotal carnes: L." << subtotalCarnes << endl;
    cout << "Subtotal licores: L." << subtotalLicores << endl;

    cout << "Subtotal general: L." << subtotalGeneral << endl;

    // Mostrar los descuentos aplicados
    cout << "\nDESCUENTOS" << endl;

    cout << "Descuento tipo cliente: L." << descuentoTipoCliente << endl;
    cout << "Descuento dia: L." << descuentoDiaSemana << endl;
    cout << "Descuento tercera edad: L." << descuentoTerceraEdad << endl;
    cout << "Descuento segunda carne: L." << descuentoSegundoProducto << endl;
    cout << "Descuento Six-Pack: L." << descuentoSixPack << endl;

    cout << "Total descuentos: L." << totalDescuentos << endl;

    // Mostrar los impuestos calculados
    cout << "\nIMPUESTOS" << endl;

    cout << "ISV general 15%: L." << isvGeneral << endl;
    cout << "ISV adicional licores 3%: L." << isvAdicionalLicores << endl;
    cout << "Total impuestos: L." << totalImpuestos << endl;

    // Mostrar el resultado final de la compra
    cout << "\n========================================" << endl;
    cout << "TOTAL A PAGAR: L." << totalPagarLempiras << endl;
    cout << "TOTAL EN DOLARES: $" << totalPagarDolares << endl;
    cout << "========================================" << endl;

    cout << "\nGracias por su compra." << endl;

    return 0;
}
