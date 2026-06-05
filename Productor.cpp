#include "Productor.h"
#include "MessageQueue.h"
#include "Logger.h"
#include "Job.h"
#include <cstdlib>
#include <chrono>

using namespace std;

Productor::Productor(
    int id,
    MessageQueue& cola,
    Logger& logger,
    int cantidadJobs)
    : idProductor(id),
      cola(cola),
      logger(logger),
      cantidadJobs(cantidadJobs)
{
    activo = true;
}

void Productor::iniciar()
{
    hilo = thread(&Productor::producir, this);
}

void Productor::esperar()
{
    if(hilo.joinable())
    {
        hilo.join();
    }
}

void Productor::producir()
{
    for(int i = 0; i < cantidadJobs; i++)
    {
        Job job;
        job.id = (idProductor * 10000) + i;

        // 70% Premium - 30% Free
        if(rand() % 100 < 70)
            job.prioridad = 1;
        else
            job.prioridad = 0;

        job.estado = "CREADO";

        logger.registrar(job, "CREADO");
        cola.push(job);
        logger.registrar(job, "EN_COLA");

        this_thread::sleep_for(chrono::milliseconds(100));
    }
    activo = false;
}
