#include <cstdarg>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <iostream>
#include "xlog.h"

XLogger::XLogger() {}

XLogger::XLogger(std::string tmp_fileName, std::string tmp_filePath)
{
    Initialize(tmp_fileName, tmp_filePath);
}

XLogger::XLogger(std::string filePathAndName)
{
    Initialize(filePathAndName);
}

XLogger::~XLogger()
{
    fileStream.close();
}

void XLogger::Initialize(std::string tmp_fileName, std::string tmp_filePath)
{
    fileStream.open(tmp_filePath + tmp_fileName, std::ios::out | std::ios::app);
}

void XLogger::Initialize(std::string filePathAndName)
{
    fileStream.open(filePathAndName, std::ios::out | std::ios::app);
}

void XLogger::Initialize()
{
    fileStream.open("./XLog.txt", std::ios::out | std::ios::app);
}

void XLogger::Info(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string text(buffer);
    std::string level("[Info]");
    std::string timestamp = GetTime();
    auto information = level + " " + timestamp + " " + text;
    std::cout << information << std::endl;
    Write(information);
}

void XLogger::Warn(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string text(buffer);
    std::string level("[Warn]");
    std::string timestamp = GetTime();
    auto information = level + " " + timestamp + " " + text;
    std::cout << information << std::endl;
    Write(information);
}

void XLogger::Error(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    std::string text(buffer);
    std::string level("[Erro]");
    std::string timestamp = GetTime();
    auto information = level + " " + timestamp + " " + text;
    std::cout << information << std::endl;
    Write(information);
}

void XLogger::Write(std::string text)
{
    std::lock_guard<std::mutex> guard(writeLock);
    fileStream << text << std::endl;
}

std::string GetTime()
{
    auto now = std::chrono::system_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch());
    auto time_from_epoch = ns.count();
    auto sec = time_from_epoch / 1000000000;
    auto ms = (time_from_epoch % 1000000000) / 1000000;
    auto us = (time_from_epoch - sec * 1000000000 - ms * 1000000) / 1000;
    auto ns_remainder = time_from_epoch - sec * 1000000000 - ms * 1000000 - us * 1000;

    auto timer = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&timer);

    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%H:%M:");
    oss << std::setfill('0') << std::setw(2) << sec % 60 << ".";
    oss << std::setfill('0') << std::setw(3) << ms << ".";
    oss << std::setfill('0') << std::setw(3) << us << ".";
    oss << std::setfill('0') << std::setw(3) << ns_remainder << "]";

    return oss.str();
}

void XLog::Initialize(std::string fileName, std::string filePath)
{
    globalLogger.Initialize(fileName, filePath);
}

void XLog::Initialize(std::string filePathAndName)
{
    globalLogger.Initialize(filePathAndName);
}

void XLog::Initialize()
{
    globalLogger.Initialize();
}

void XLog::Info(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    globalLogger.Info(buffer);
}

void XLog::Warn(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    globalLogger.Warn(buffer);
}

void XLog::Error(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    globalLogger.Error(buffer);
}
