CXX = g++
# Fixed the path spelling down below to match 'encrptdecrypt' with a lowercase 'd'
CXXFLAGS = -std=c++17 -g -Wall -I. -Isrc/app/encrptdecrypt -Isrc/app/filehandling -Isrc/app/processes

MAIN_TARGET = encrypt_decrypt
CRYPTION_TARGET = cryption

MAIN_SRC = main.cpp \
           src/app/processes/ProcessManagement.cpp \
           src/app/filehandling/IO.cpp \
           src/app/filehandling/ReadEnv.cpp \
           src/app/encrptdecrypt/Cryption.cpp

CRYPTION_SRC = src/app/encrptdecrypt/CryptionMain.cpp \
               src/app/encrptdecrypt/Cryption.cpp \
               src/app/filehandling/IO.cpp \
               src/app/filehandling/ReadEnv.cpp

MAIN_OBJ = $(MAIN_SRC:.cpp=.o)
CRYPTION_OBJ = $(CRYPTION_SRC:.cpp=.o)

all: $(MAIN_TARGET) $(CRYPTION_TARGET)

$(MAIN_TARGET): $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lssl -lcrypto -lsqlite3

$(CRYPTION_TARGET): $(CRYPTION_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lssl -lcrypto -lsqlite3

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(MAIN_OBJ) $(CRYPTION_OBJ) $(MAIN_TARGET).exe $(CRYPTION_TARGET).exe

.PHONY: clean all