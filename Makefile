# 插件的 Makefile
CXX = clang++
CXXFLAGS = -std=c++17 -fPIC -shared  # -fPIC 和 -shared 是关键

# 输出文件名
TARGET = bracket_plugin.dylib 

all:
	$(CXX) $(CXXFLAGS) src/BracketMatch.cpp -o $(TARGET)