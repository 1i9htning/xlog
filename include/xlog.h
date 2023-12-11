#include <string>
#include <fstream>
#include <mutex>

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
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);

private:
    void Write(std::string text);

    std::mutex writeLock;

    std::fstream fileStream;
};

namespace XLog
{
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);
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