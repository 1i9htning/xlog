#include <string>
#include <fstream>
#include <mutex>

#define Info(format, ...) Info_Log(format, ##__VA_ARGS__)
#define Warn(format, ...) Warn_Log(format, ##__VA_ARGS__)
#define Error(format, ...) Error_Log(format, ##__VA_ARGS__)
#define Debug(format, ...) Debug_Log(__FILE__, __LINE__, format, ##__VA_ARGS__)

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
    void Info_Log(const char *format, ...);
    void Warn_Log(const char *format, ...);
    void Error_Log(const char *format, ...);
    void Debug_Log(const char *file, int line, const char *format, ...);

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
    void Info_Log(const char *format, ...);
    void Warn_Log(const char *format, ...);
    void Error_Log(const char *format, ...);
    void Debug_Log(const char *file, int line, const char *format, ...);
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