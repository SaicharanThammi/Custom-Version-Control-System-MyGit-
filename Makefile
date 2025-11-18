# Makefile for MyGit

CXX = g++
CXXFLAGS = -I . -std=c++17 -lssl -lcrypto -lz
SRC = mygit.cpp init.cpp hash_object.cpp cat_file.cpp write_tree.cpp utils.cpp add.cpp ls_tree.cpp commit.cpp log.cpp checkout.cpp
TARGET = ../mygit

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET) $(CXXFLAGS)

clean:
	rm -f $(TARGET)
