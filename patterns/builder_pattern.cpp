#include <iostream>
using namespace std;

class Computer {

private:
    string cpu;
    int ram;
    int storage;
    string gpu;
    string os;

public:

    Computer(string c, int r, int s,
             string g, string o) {

        cpu = c;
        ram = r;
        storage = s;
        gpu = g;
        os = o;
    }

    void showConfiguration() {

        cout << "CPU: " << cpu << endl;
        cout << "RAM: " << ram << " GB" << endl;
        cout << "Storage: " << storage << " GB" << endl;
        cout << "GPU: " << gpu << endl;
        cout << "OS: " << os << endl;
    }
};
class ComputerBuilder {

private:

    string cpu = "";
    int ram = 0;
    int storage = 0;
    string gpu = "Integrated Graphics";
    string os = "Windows";

public:

    ComputerBuilder& setCPU(string c) {
        cpu = c;
        return *this; //this is a pointer to the current object.
    }

//2. Why return a reference?

// Because it allows method chaining!  instead of calling  again and again, we can call the next method on the same object.
// builder.setCPU("Intel i9")
//        .setRAM(32)
//        .setStorage(2048)
//        .setGPU("RTX 5090");


// Each method returns the same builder object, allowing us to call the next method.

// This technique is called Method Chaining.

    ComputerBuilder& setRAM(int r) {
        ram = r;
        return *this;
    }

    ComputerBuilder& setStorage(int s) {
        storage = s;
        return *this;
    }

    ComputerBuilder& setGPU(string g) {
        gpu = g;
        return *this;
    }

    ComputerBuilder& setOS(string o) {
        os = o;
        return *this;
    }

    Computer build() {
        return Computer(cpu, ram, storage, gpu, os);
    }
};

int main() {

    ComputerBuilder builder;

    Computer gamingPC = builder
        .setCPU("Intel i9")
        .setRAM(32)
        .setStorage(2048)
        .setGPU("RTX 5090")
        .setOS("Windows")
        .build();

    gamingPC.showConfiguration();

    return 0;
}