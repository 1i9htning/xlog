#pragma once
#include <string>
#include <fstream>
#include <mutex>

#define Info(format, ...) Info_Log(format, true, ##__VA_ARGS__)
#define Warn(format, ...) Warn_Log(format, true, ##__VA_ARGS__)
#define Error(format, ...) Error_Log(format, true, ##__VA_ARGS__)
#define Debug(format, ...) Debug_Log(__FILE__, __LINE__, format, true, ##__VA_ARGS__)

#define Info_Silent(format, ...) Info_Log(format, false, ##__VA_ARGS__)
#define Warn_Silent(format, ...) Warn_Log(format, false, ##__VA_ARGS__)
#define Error_Silent(format, ...) Error_Log(format, false, ##__VA_ARGS__)
#define Debug_Silent(format, ...) Debug_Log(__FILE__, __LINE__, format, false, ##__VA_ARGS__)

class XLogger
{
public:
    XLogger();
    XLogger(std::string fileName, std::string filePath);
    XLogger(std::string filePathAndName);
    ~XLogger();
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void SetSizeLimit(unsigned long long size);
    void Info_Log(const char *format, bool printSwitch, ...);
    void Warn_Log(const char *format, bool printSwitch, ...);
    void Error_Log(const char *format, bool printSwitch, ...);
    void Debug_Log(const char *file, int line, const char *format, bool printSwitch, ...);

private:
    void Write(std::string text);
    void GetFileSize();

    std::string m_filePathAndName;
    unsigned long long m_sizeLimit;
    unsigned long long m_fileSize;

    std::mutex m_writeLock;

    std::fstream m_fileStream;
};

namespace XLog
{
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void SetSizeLimit(unsigned long long size);
    void Info_Log(const char *format, bool printSwitch, ...);
    void Warn_Log(const char *format, bool printSwitch, ...);
    void Error_Log(const char *format, bool printSwitch, ...);
    void Debug_Log(const char *file, int line, const char *format, bool printSwitch, ...);
} // namespace XLog

enum FormatType
{
    BINARY = 2,
    OCTAL = 8,
    DECIMAL = 10,
    HEXADECIMAL = 16
};

extern std::string Processing(const char *format, va_list args);
extern void ConvertFormat(std::string &originData, FormatType type);
extern std::string GetTime();
extern std::string GetCodePosition(const char *file, int line);