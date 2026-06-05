#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std;

Logger::Logger()
{
    archivo_log.open("sistema.log", ios::out | ios::app);
}

Logger::~Logger()
{
    if (archivo_log.is_open()) {
        archivo_log.close();
    }
}

string Logger::obtenerTimestamp()
{
    auto ahora = chrono::system_clock::now();
    auto tiempo_c = chrono::system_clock::to_time_t(ahora);
    auto partes = chrono::duration_cast<chrono::milliseconds>(ahora.time_since_epoch()) % 1000;

    tm ltm;
#if defined(_MSC_VER)
    localtime_s(&ltm, &tiempo_c);
#else
    ltm = *localtime(&tiempo_c);
#endif

    stringstream ss;
    ss << setfill('0')
       << setw(2) << ltm.tm_hour << ":"
       << setw(2) << ltm.tm_min << ":"
       << setw(2) << ltm.tm_sec << "."
       << setw(3) << partes.count();

    return ss.str();
}

void Logger::registrar(Job job, string evento)
{
    lock_guard<mutex> lock(mtx_log);

    string timestamp = obtenerTimestamp();
    stringstream ss;

    string prio_str = (job.prioridad == -1) ? "N/A" : (job.prioridad == 2 ? "FREE_ENVEJECIDO" : (job.prioridad == 1 ? "PREMIUM" : "FREE"));

    ss << "[" << timestamp << "] - Job ID: " << job.id
       << " - Prioridad: " << prio_str
       << " - Evento: " << evento;

    string linea_final = ss.str();

    cout << linea_final << endl;

    if (archivo_log.is_open()) {
        archivo_log << linea_final << endl;
    }
}
