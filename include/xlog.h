#include <string>
#include <fstream>
#include <mutex>

enum FormatType
{
    BINARY = 2,
    OCTAL = 8,
    DECIMAL = 10,
    HEXADECIMAL = 16
};

extern std::string GetTime();
extern void ConvertFormat(std::string &originData, FormatType type);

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

    void Info(const char *format, FormatType type, ...);
    void Warn(const char *format, FormatType type, ...);
    void Error(const char *format, FormatType type, ...);

private:
    void Write(std::string text);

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
    void Info(const char *format, FormatType type, ...);
    void Warn(const char *format, FormatType type, ...);
    void Error(const char *format, FormatType type, ...);
} // namespace XLog