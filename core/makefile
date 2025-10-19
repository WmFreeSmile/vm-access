TARGET=./target/vm-access.dll ./target/libvm-access.dll.a


all: $(TARGET)

$(TARGET): ./src/vm-access.cpp
	g++ -fPIC ./src/vm-access.cpp ../vmm/vmm.lib -shared -o ./target/vm-access.dll -Wl,--out-implib=./target/libvm-access.dll.a