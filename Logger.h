#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include "Job.h"

class Logger
{
private:
    std::mutex mtx_log;
    std::ofstream archivo_log;

    std::string obtenerTimestamp();

public:
    Logger();
    ~Logger();

    void registrar(Job job, std::string evento);
};

#endif // LOGGER_H

