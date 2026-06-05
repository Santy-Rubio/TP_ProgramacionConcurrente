#ifndef CONSUMIDOR_H_INCLUDED
#define CONSUMIDOR_H_INCLUDED

#include <thread>
#include <atomic>

class MessageQueue;
class VRAMPool;
class Logger;

class Consumidor
{
private:
    int idConsumidor;
    MessageQueue& cola;
    VRAMPool& vram;
    Logger& logger;

    std::thread hilo;
    std::atomic<bool> activo;

public:
    Consumidor(
        int id,
        MessageQueue& cola,
        VRAMPool& vram,
        Logger& logger
    );

    void consumir();
    void iniciar();
    void detener();
    void esperar();
};

#endif // CONSUMIDOR_H_INCLUDED
