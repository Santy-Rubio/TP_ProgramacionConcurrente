#include "MessageQueue.h"

using namespace std;
using namespace std::chrono;

void MessageQueue::push(Job job)
{
    {
        lock_guard<mutex> lock(mtx);
        job.creado_at = steady_clock::now();
        cola.push(job);
    }
    cv.notify_one();
}

void MessageQueue::verificarInanicion()
{
    if (cola.empty()) return;

    vector<Job> temporales;
    auto ahora = steady_clock::now();

    while (!cola.empty()) {
        Job j = cola.top();
        cola.pop();

        if (j.prioridad == 0) {
            auto transcurrido = duration_cast<milliseconds>(ahora - j.creado_at).count();
            if (transcurrido >= 5000) {
                j.prioridad = 2; // Sube prioridad temporalmente para ganarle a Premium
            }
        }
        temporales.push_back(j);
    }

    for (const auto& j : temporales) {
        cola.push(j);
    }
}

bool MessageQueue::pop(Job& job)
{
    unique_lock<mutex> lock(mtx);

    verificarInanicion();

    cv.wait(lock, [this]() {
        return !cola.empty() || terminado;
    });

    if (cola.empty() && terminado) {
        return false;
    }

    job = cola.top();
    cola.pop();
    return true;
}

void MessageQueue::finalizar()
{
    {
        lock_guard<mutex> lock(mtx);
        terminado = true;
    }
    cv.notify_all();
}

bool MessageQueue::vacia()
{
    lock_guard<mutex> lock(mtx);
    return cola.empty();
}

void MessageQueue::incrementarFinalizados()
{
    lock_guard<mutex> lock(mtx);
    total_finalizados++;
}

int MessageQueue::obtenerTotalFinalizados()
{
    lock_guard<mutex> lock(mtx);
    return total_finalizados;
}
