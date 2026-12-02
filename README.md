# XLog

> C++ 日志库。

## 编译构建

```bash
# 构建测试程序
g++ -o bin/XLogTest -Iinc src/main.cpp src/xlog.cpp

# 构建动态链接库
g++ -o lib/libxlog.so -Iinc -fPIC -shared src/xlog.cpp

# 构建静态链接库
g++ -c -o lib/xlog.o -Iinc src/xlog.cpp
ar rcs lib/libxlog.a lib/xlog.o
rm lib/xlog.o
```

## 参数详解

- `%b` 二进制
- `%c` 字符
- `%d` 十进制
- `%f` 浮点数
- `%h` 十六进制
- `%o` 八进制
- `%s` 字符串
- `%bs` 二进制串
- `%os` 八进制串
- `%ds` 十进制串
- `%hs` 十六进制串
