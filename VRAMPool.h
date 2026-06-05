#ifndef VRAMPOOL_H
#define VRAMPOOL_H

#include "Job.h"
#include "Logger.h"
#include <mutex>
#include <condition_variable>

class VRAMPool
{
private:
    int slots_ocupados = 0;
    const int MAX_SLOTS = 5;

    std::mutex mtx_vram;
    std::mutex mtx_asignar;
    std::mutex mtx_liberar;
    std::condition_variable cv_slots;

public:
    VRAMPool() = default;

    void asignar(Job job, Logger& logger);
    void liberar(int id, Logger& logger);
};

#endif // VRAMPOOL_H
