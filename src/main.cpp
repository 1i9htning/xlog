#include "xlog.h"
#include <iostream>

std::string test = "ABCDEFG";

int main()
{
    XLogger logger;
    logger.Initialize("Test.txt", "./");
    logger.Debug("Local testing: %bs", test.c_str());
    logger.Info("Local testing: %os", test.c_str());
    logger.Warn("Local testing: %ds", test.c_str());
    logger.Error("Local testing: %hs", test.c_str());
    logger.Info_Silent("Local testing: %bs", test.c_str());
    logger.Info_Silent("Local testing: %os", test.c_str());
    logger.Warn_Silent("Local testing: %ds", test.c_str());
    logger.Error_Silent("Local testing: %hs", test.c_str());

    printf("====================\n");

    // 全局记录器测试
    XLog::Initialize("C:/Users/Li9htning/Codes/XLog/XLog.txt");
    XLog::Debug("Global testing: %bs", test.c_str());
    XLog::Info("Global testing: %os", test.c_str());
    XLog::Warn("Global testing: %ds", test.c_str());
    XLog::Error("Global testing: %hs", test.c_str());
    XLog::Debug_Silent("Global testing: %bs", test.c_str());
    XLog::Info_Silent("Global testing: %os", test.c_str());
    XLog::Warn_Silent("Global testing: %ds", test.c_str());
    XLog::Error_Silent("Global testing: %hs", test.c_str());
}