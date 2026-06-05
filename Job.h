#ifndef JOB_H_INCLUDED
#define JOB_H_INCLUDED

#include <string>
#include <chrono>

struct Job
{
    int id;
    int prioridad; // 1 = Premium, 0 = Free
    std::string estado;
    std::chrono::steady_clock::time_point creado_at; // Para evitar Starvation

    // Criterio de ordenamiento para la priority_queue:
    // El Job con mayor prioridad va primero.
    bool operator<(const Job& otro) const {
        return prioridad < otro.prioridad;
    }
};

#endif // JOB_H_INCLUDED
