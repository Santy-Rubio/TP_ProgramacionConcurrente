
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

#include "Productor.h"
#include "Consumidor.h"
#include "MessageQueue.h"
#include "VRAMPool.h"
#include "Logger.h"


using namespace std;


int main()

{

    MessageQueue cola;

    VRAMPool vram;

    Logger logger;


    /*

    ============================================================

    CONFIGURACIÓN A

    1 PRODUCTOR - 2 CONSUMIDORES

    Escenario: Baja recepción / Alta disponibilidad

    ============================================================

    */


    Productor productor1(1, cola, logger, 10);


    Consumidor consumidor1(1, cola, vram, logger);

    Consumidor consumidor2(2, cola, vram, logger);



    /*

    ============================================================

    CONFIGURACIÓN B

    3 PRODUCTORES - 1 CONSUMIDOR

    Escenario: Congestión / Cuello de botella


    Descomentar este bloque y comentar la Configuración A

    para ejecutar este escenario.

    ============================================================


    Productor productor1(1, cola, logger, 10);

    Productor productor2(2, cola, logger, 10);

    Productor productor3(3, cola, logger, 10);


    Consumidor consumidor1(1, cola, vram, logger);

    */



    /*

    ============================================================

    CONFIGURACIÓN C

    3 PRODUCTORES - 3 CONSUMIDORES

    Escenario: Alta concurrencia simétrica


    Descomentar este bloque y comentar la Configuración A

    para ejecutar este escenario.

    ============================================================


    Productor productor1(1, cola, logger, 10);

    Productor productor2(2, cola, logger, 10);

    Productor productor3(3, cola, logger, 10);


    Consumidor consumidor1(1, cola, vram, logger);

    Consumidor consumidor2(2, cola, vram, logger);

    Consumidor consumidor3(3, cola, vram, logger);

    */


    cout << "Iniciando simulacion..." << endl;


    /*

    ============================================================

    INICIO DE HILOS - CONFIGURACIÓN A

    ============================================================

    */


    productor1.iniciar();


    consumidor1.iniciar();

    consumidor2.iniciar();



    /*

    ============================================================

    INICIO DE HILOS - CONFIGURACIÓN B


    productor1.iniciar();

    productor2.iniciar();

    productor3.iniciar();


    consumidor1.iniciar();

    ============================================================

    */



    /*

    ============================================================

    INICIO DE HILOS - CONFIGURACIÓN C


    productor1.iniciar();

    productor2.iniciar();

    productor3.iniciar();


    consumidor1.iniciar();

    consumidor2.iniciar();

    consumidor3.iniciar();

    ============================================================

    */



    /*

    ============================================================

    ESPERA PRODUCTORES - CONFIGURACIÓN A

    ============================================================

    */


    productor1.esperar();



    /*

    ============================================================

    ESPERA PRODUCTORES - CONFIGURACIÓN B


    productor1.esperar();

    productor2.esperar();

    productor3.esperar();

    ============================================================

    */



    /*

    ============================================================

    ESPERA PRODUCTORES - CONFIGURACIÓN C


    productor1.esperar();

    productor2.esperar();

    productor3.esperar();

    ============================================================

    */



    cout << "Todos los productores finalizaron de generar Jobs." << endl;


    cola.finalizar();



    /*

    ============================================================

    ESPERA CONSUMIDORES - CONFIGURACIÓN A

    ============================================================

    */


    consumidor1.esperar();

    consumidor2.esperar();



    /*

    ============================================================

    ESPERA CONSUMIDORES - CONFIGURACIÓN B


    consumidor1.esperar();

    ============================================================

    */



    /*

    ============================================================

    ESPERA CONSUMIDORES - CONFIGURACIÓN C


    consumidor1.esperar();

    consumidor2.esperar();

    consumidor3.esperar();

    ============================================================

    */



    cout << "Simulacion finalizada de forma limpia." << endl;

    cout << "Total de tareas procesadas con exito: "

         << cola.obtenerTotalFinalizados()

         << endl;


    return 0;

}




