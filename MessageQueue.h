#ifndef MESSAGEQUEUE_H
#define MESSAGEQUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include "Job.h"

class MessageQueue
{
private:
    std::priority_queue<Job, std::vector<Job>> cola;
    std::mutex mtx;
    std::condition_variable cv;
    bool terminado = false;
    int total_finalizados = 0; // Contador global de la Race Condition

    void verificarInanicion(); // Lógica de Anti-Starvation

public:
    void push(Job job);
    bool pop(Job& job);
    void finalizar();
    bool vacia();

    void incrementarFinalizados();
    int obtenerTotalFinalizados();
};

#endif // MESSAGEQUEUE_H
