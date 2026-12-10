CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -MMD -MP
TARGET := taller.exe
SOURCES := main.cpp $(wildcard taller/*.cpp vehiculos/*.cpp mecanicos/*.cpp repuestos/*.cpp ordenes/*.cpp persistencia/*.cpp interfaz/*.cpp utilidades/*.cpp)
OBJECTS := $(SOURCES:.cpp=.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	powershell -NoProfile -Command "Get-ChildItem -Recurse -File | Where-Object { $$_.Extension -eq '.o' -or $$_.Extension -eq '.d' -or $$_.Name -eq '$(TARGET)' } | Remove-Item -Force"
