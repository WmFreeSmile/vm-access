TARGET=./target/test.exe

all: $(TARGET)

$(TARGET): ./src/test.bas
	fbc64 -x $(TARGET) -o ./target/test.o ./src/test.bas -a ../core/target/libvm-access.dll.a
	

clean:
	del .\target\test.exe