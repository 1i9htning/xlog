#include <string>
#include <fstream>
#include <mutex>

class XLogger
{
    enum FormatType
    {
        BINARY = 2,
        OCTAL = 8,
        DECIMAL = 10,
        HEXADECIMAL = 16
    };

public:
    XLogger();
    XLogger(std::string fileName, std::string filePath);
    XLogger(std::string filePathAndName);
    ~XLogger();
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);

private:
    std::string Processing(const char *format, va_list args);
    std::string GetTime();
    void Write(std::string text);
    void ConvertFormat(std::string &originData, FormatType type);

    std::mutex writeLock;

    std::fstream fileStream;
};

namespace XLog
{
    static XLogger globalLogger;
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);
} // namespace XLog