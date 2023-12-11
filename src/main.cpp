#include "xlog.h"

int main()
{
    std::string test = "ABCDEFG";
    XLogger logger;
    logger.Initialize("Test.txt", "./");
    logger.Info("XXX: %s", test.c_str());
    logger.Warn("XXX: %bs", test.c_str());
    logger.Info("XXX: %os", test.c_str());
    logger.Warn("XXX: %ds", test.c_str());
    logger.Info("XXX: %hs", test.c_str());

    // // 局部记录器测试
    // XLogger logger;
    // logger.Initialize("Test.txt", "./");
    // logger.Info("%s", test.c_str());
    // logger.Info("%s", BINARY, test.c_str());
    // test = "ABCDEFG";
    // logger.Info("%s", OCTAL, test.c_str());
    // test = "ABCDEFG";
    // logger.Info("%s", DECIMAL, test.c_str());
    // test = "ABCDEFG";
    // logger.Info("%s", HEXADECIMAL, test.c_str());

    // printf("====================\n");

    // // 全局记录器测试
    // test = "ABCDEFG";
    // XLog::Initialize("C:/Users/Li9htning/Codes/XLog/XLog.txt");
    // XLog::Info("%s", test.c_str());
    // XLog::Info("%s", BINARY, test.c_str());
    // test = "ABCDEFG";
    // XLog::Info("%s", OCTAL, test.c_str());
    // test = "ABCDEFG";
    // XLog::Info("%s", DECIMAL, test.c_str());
    // test = "ABCDEFG";
    // XLog::Info("%s", HEXADECIMAL, test.c_str());
}