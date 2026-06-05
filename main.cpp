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

    // Configuración inicial de prueba (10 tareas cada uno)
    // Para Escenarios del TP: podés subir este número o meter más objetos Productor/Consumidor
    Productor productor1(1, cola, logger, 10);
    Productor productor2(2, cola, logger, 10);

    Consumidor consumidor1(1, cola, vram, logger);
    Consumidor consumidor2(2, cola, vram, logger);

    cout << "Iniciando simulacion..." << endl;

    productor1.iniciar();
    productor2.iniciar();

    consumidor1.iniciar();
    consumidor2.iniciar();

    productor1.esperar();
    productor2.esperar();

    cout << "Todos los productores finalizaron de generar Jobs." << endl;

    cola.finalizar();

    consumidor1.detener();
    consumidor2.detener();

    consumidor1.esperar();
    consumidor2.esperar();

    cout << "Simulacion finalizada de forma limpia." << endl;
    cout << "Total de tareas procesadas con exito: " << cola.obtenerTotalFinalizados() << endl;

    return 0;
}
