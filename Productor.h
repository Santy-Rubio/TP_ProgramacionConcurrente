#ifndef PRODUCTOR_H_INCLUDED
#define PRODUCTOR_H_INCLUDED

#include <thread>
#include <atomic>

class MessageQueue;
class Logger;

class Productor
{
private:
    int idProductor;
    MessageQueue& cola;
    Logger& logger;

    std::thread hilo;
    int cantidadJobs;
    std::atomic<bool> activo;

public:
    Productor(
        int id,
        MessageQueue& cola,
        Logger& logger,
        int cantidadJobs
    );

    void producir();
    void iniciar();
    void esperar();
};

#endif // PRODUCTOR_H_INCLUDED
