#include <cstdarg>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstring>
#include <iostream>
#include "xlog.h"

XLogger globalLogger;

// 定义 ANSI 转义序列以设置不同的颜色和样式

const std::string DEBUG_TEXT = "[Debug]";
const std::string INFO_TEXT = "[Info ]";
const std::string WARN_TEXT = "[Warn ]";
const std::string ERROR_TEXT = "[Error]";

#define RED_TEXT "\033[31m"
#define GREEN_TEXT "\033[32m"
#define YELLOW_TEXT "\033[33m"
#define BLUE_TEXT "\033[34m"
#define MAGENTA_TEXT "\033[35m"
#define CYAN_TEXT "\033[36m"
#define WHITE_TEXT "\033[37m"
#define RESET_TEXT "\033[0m"

XLogger::XLogger() : m_fileSize(0), m_sizeLimit(0) {}

XLogger::XLogger(std::string tmp_fileName, std::string tmp_filePath) : m_fileSize(0), m_sizeLimit(0)
{
    Initialize(tmp_fileName, tmp_filePath);
}

XLogger::XLogger(std::string filePathAndName) : m_fileSize(0), m_sizeLimit(0)
{
    Initialize(filePathAndName);
}

XLogger::~XLogger()
{
    m_fileStream.close();
}

void XLogger::Initialize(std::string tmp_fileName, std::string tmp_filePath)
{
    m_filePathAndName = tmp_filePath + tmp_fileName;
    m_fileStream.open(m_filePathAndName, std::ios::out | std::ios::app);
    printf("XLOG >>> %s\n", m_filePathAndName.c_str());
}

void XLogger::Initialize(std::string filePathAndName)
{
    m_filePathAndName = filePathAndName;
    m_fileStream.open(m_filePathAndName, std::ios::out | std::ios::app);
    printf("XLOG >>> %s\n", m_filePathAndName.c_str());
}

void XLogger::Initialize()
{
    m_filePathAndName = "./XLog.txt";
    m_fileStream.open(m_filePathAndName, std::ios::out | std::ios::app);
    printf("XLOG >>> %s\n", m_filePathAndName.c_str());
}

void XLogger::SetSizeLimit(unsigned long long size)
{
    m_sizeLimit = size;
}

void XLogger::Record_LevelOne(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    std::string timestamp = GetTime();
    auto information = INFO_TEXT + " " + timestamp + " " + text;

    if (printSwitch == true)
        std::cout << information << std::endl;
    Write(information);
}

void XLogger::Record_LevelTwo(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    std::string timestamp = GetTime();
    auto information = WARN_TEXT + " " + timestamp + " " + text;
    if (printSwitch == true)
        std::cout << YELLOW_TEXT << information << RESET_TEXT << std::endl;
    Write(information);
}

void XLogger::Record_LevelThree(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    std::string timestamp = GetTime();
    auto information = ERROR_TEXT + " " + timestamp + " " + text;
    if (printSwitch == true)
        std::cout << RED_TEXT << information << RESET_TEXT << std::endl;
    Write(information);
}

void XLogger::Record_LevelZero(const char *file, int line, const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    std::string timestamp = GetTime();
    std::string codePosition = GetCodePosition(file, line);
    auto information = DEBUG_TEXT + " " + timestamp + " " + codePosition + " " + text;
    if (printSwitch == true)
        std::cout << GREEN_TEXT << information << RESET_TEXT << std::endl;
    Write(information);
}

void XLogger::Write(std::string text)
{
    std::lock_guard<std::mutex> guard(m_writeLock);

    GetFileSize();
    if (m_sizeLimit > 0 && m_fileSize >= m_sizeLimit)
    {
        m_fileStream.close();
        m_fileStream.open(m_filePathAndName, std::ios::out);
    }

    m_fileStream << text << std::endl;
}

void XLogger::GetFileSize()
{
    m_fileStream.seekp(0, m_fileStream.end);
    m_fileSize = m_fileStream.tellp();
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

void XLog::SetSizeLimit(unsigned long long size)
{
    globalLogger.SetSizeLimit(size);
}

void XLog::Record_LevelOne(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    globalLogger.Record_LevelOne(text.c_str(), printSwitch);
}

void XLog::Record_LevelTwo(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    globalLogger.Record_LevelTwo(text.c_str(), printSwitch);
}

void XLog::Record_LevelThree(const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    globalLogger.Record_LevelThree(text.c_str(), printSwitch);
}

void XLog::Record_LevelZero(const char *file, int line, const char *format, bool printSwitch, ...)
{
    va_list args;
    va_start(args, printSwitch);
    std::string text = Processing(format, args);
    va_end(args);

    globalLogger.Record_LevelZero(file, line, text.c_str(), printSwitch);
}

std::string Processing(const char *format, va_list args)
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

void ConvertFormat(std::string &originData, FormatType type)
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
        originData = "///convert Record_LevelThree///";
        break;
    }

    originData = ss.str();
}

std::string GetTime()
{
    auto now = std::chrono::system_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch());
    auto time_from_epoch = ns.count();

    auto timer = std::chrono::system_clock::to_time_t(now);
    auto tm = *std::localtime(&timer);

    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%Y-%m-%d %H:%M:");
    oss << std::setfill('0') << std::setw(2) << tm.tm_sec << ".";
    auto ms = (time_from_epoch % 1000000000) / 1000000;
    oss << std::setfill('0') << std::setw(3) << ms << ".";
    auto us = (time_from_epoch % 1000000) / 1000;
    oss << std::setfill('0') << std::setw(3) << us << ".";
    auto ns_remainder = time_from_epoch % 1000;
    oss << std::setfill('0') << std::setw(3) << ns_remainder << "]";

    return oss.str();
}

std::string GetCodePosition(const char *file, int line)
{
    std::stringstream str_stream;
    str_stream << "[" << file << ":" << line << "]";
    return str_stream.str();
}