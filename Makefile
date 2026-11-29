CXX ?= g++
CXXFLAGS ?= -std=c++17 -O0 -fno-pie -Wall -Wextra
LDFLAGS ?= -no-pie

TARGET := build/main
SOURCES := app/main.cpp app/farm/farm.cpp app/farm/animal.cpp app/app/app.cpp app/app/handlers.cpp app/app/reader.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) app/farm/farm.h app/farm/animal.h app/farm/product.h app/app/app.h app/app/handlers.h
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

