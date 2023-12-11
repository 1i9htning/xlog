#include <cstdarg>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstring>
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
    printf("XLOG >>> %s\n", (tmp_filePath + tmp_fileName).c_str());
}

void XLogger::Initialize(std::string filePathAndName)
{
    fileStream.open(filePathAndName, std::ios::out | std::ios::app);
    printf("XLOG >>> %s\n", filePathAndName.c_str());
}

void XLogger::Initialize()
{
    fileStream.open("./XLog.txt", std::ios::out | std::ios::app);
    printf("XLOG >>> %s\n", "./XLog.txt");
}

void XLogger::Info(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    std::string text = Processing(format, args);
    va_end(args);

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
    std::string text = Processing(format, args);
    va_end(args);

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
    std::string text = Processing(format, args);
    va_end(args);

    std::string level("[Erro]");
    std::string timestamp = GetTime();
    auto information = level + " " + timestamp + " " + text;
    std::cout << information << std::endl;
    Write(information);
}

std::string XLogger::Processing(const char *format, va_list args)
{
    std::stringstream str_stream;
    char c;
    while (c = *(format++))
    {
        if (c != '%')
        {
            str_stream << c;
            continue;
        }

        c = *(format++);

        if (c == 'b')
        {
            if (*(format) == 's')
            {
                c = *(format++);
                char *data = va_arg(args, char *);
                std::string convert_str(data);
                ConvertFormat(convert_str, BINARY);
                str_stream << convert_str;
            }
            else
            {
                int data = va_arg(args, int);
                for (int i = 7; i >= 0; --i)
                {
                    str_stream << ((data >> i) & 1);
                }
            }
        }
        else if (c == 'c')
        {
            int data = va_arg(args, int);
            char charData = static_cast<char>(data);
            str_stream << charData;
        }
        else if (c == 'd')
        {
            if (*(format) == 's')
            {
                c = *(format++);
                char *data = va_arg(args, char *);
                std::string convert_str(data);
                ConvertFormat(convert_str, DECIMAL);
                str_stream << convert_str;
            }
            else
            {
                int data = va_arg(args, int);
                str_stream << std::dec << data;
            }
        }
        else if (c == 'f')
        {
            double data = va_arg(args, double);
            str_stream << data;
        }
        else if (c == 'h')
        {
            if (*(format) == 's')
            {
                c = *(format++);
                char *data = va_arg(args, char *);
                std::string convert_str(data);
                ConvertFormat(convert_str, HEXADECIMAL);
                str_stream << convert_str;
            }
            else
            {
                int data = va_arg(args, int);
                str_stream << "0x" << std::hex << std::uppercase << data;
            }
        }
        else if (c == 'o')
        {
            if (*(format) == 's')
            {
                c = *(format++);
                char *data = va_arg(args, char *);
                std::string convert_str(data);
                ConvertFormat(convert_str, OCTAL);
                str_stream << convert_str;
            }
            else
            {
                int data = va_arg(args, int);
                str_stream << '0' << std::oct << data;
            }
        }
        else if (c == 's')
        {
            char *data = va_arg(args, char *);
            str_stream << data;
        }
    }
    return str_stream.str();
}

std::string XLogger::GetTime()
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

void XLogger::ConvertFormat(std::string &originData, FormatType type)
{
    std::stringstream ss;
    int num;

    switch (type)
    {
    case BINARY:
        for (char &c : originData)
        {
            num = static_cast<int>(c);
            for (int i = 7; i >= 0; i--)
            {
                ss << ((num >> i) & 1);
            }
            ss << " ";
        }
        break;

    case OCTAL:
        for (char &c : originData)
        {
            ss << "0" << std::oct << static_cast<int>(c) << " ";
        }
        break;

    case DECIMAL:
        for (char &c : originData)
        {
            ss << static_cast<int>(c) << " ";
        }
        break;

    case HEXADECIMAL:
        for (char &c : originData)
        {
            ss << "0x" << std::hex << std::uppercase << static_cast<int>(c) << " ";
        }
        break;

    default:
        originData = "///convert error///";
        break;
    }

    originData = ss.str();
}

void XLogger::Write(std::string text)
{
    std::lock_guard<std::mutex> guard(writeLock);
    fileStream << text << std::endl;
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