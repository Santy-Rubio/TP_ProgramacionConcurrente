#include "VRAMPool.h"
#include <thread>
#include <chrono>

using namespace std;

void VRAMPool::asignar(Job job, Logger& logger)
{
    lock_guard<mutex> lock_asig(mtx_asignar);

    {
        unique_lock<mutex> lock_estado(mtx_vram);
        cv_slots.wait(lock_estado, [this]() {
            return slots_ocupados < MAX_SLOTS;
        });

        slots_ocupados++;
    }

    logger.registrar(job, "ASIGNADO_VRAM");

    // Delays obligatorios de la cátedra (450ms)
    this_thread::sleep_for(chrono::milliseconds(450));
}

void VRAMPool::liberar(int id, Logger& logger)
{
    lock_guard<mutex> lock_lib(mtx_liberar);

    {
        lock_guard<mutex> lock_estado(mtx_vram);
        slots_ocupados--;
    }

    cv_slots.notify_one();

    Job dummy;
    dummy.id = id;
    dummy.prioridad = -1;
    logger.registrar(dummy, "LIBERADO_VRAM");

    // Delays obligatorios de la cátedra (250ms)
    this_thread::sleep_for(chrono::milliseconds(250));
}
