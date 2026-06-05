#include "Consumidor.h"
#include "MessageQueue.h"
#include "VRAMPool.h"
#include "Logger.h"
#include "Job.h"
#include <chrono>

using namespace std;

Consumidor::Consumidor(
    int id,
    MessageQueue& cola,
    VRAMPool& vram,
    Logger& logger)
    : idConsumidor(id),
      cola(cola),
      vram(vram),
      logger(logger)
{
    activo = true;
}

void Consumidor::iniciar()
{
    hilo = thread(&Consumidor::consumir, this);
}

void Consumidor::detener()
{
    activo = false;
}

void Consumidor::esperar()
{
    if(hilo.joinable())
    {
        hilo.join();
    }
}

void Consumidor::consumir()
{
    Job job;
    while(activo && cola.pop(job))
    {
        vram.asignar(job, logger);

        // Tiempo mínimo obligatorio en GPU (600ms)
        this_thread::sleep_for(chrono::milliseconds(600));

        vram.liberar(job.id, logger);

        logger.registrar(job, "FINALIZADO");

        cola.incrementarFinalizados();
    }
}
