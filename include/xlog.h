#include <string>
#include <fstream>
#include <mutex>

extern std::string GetTime();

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
    static XLogger globalLogger;
    void Initialize(std::string fileName, std::string filePath);
    void Initialize(std::string filePathAndName);
    void Initialize();
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void Error(const char *format, ...);
} // namespace XLog
