#include <systemc.h>

SC_MODULE(Memoria) {
    // Los PUERTOS de las entradas y salidas del chip que realicé:
    sc_in_clk clk;              // El reloj que marcará el paso.
    sc_in<bool> enable;         // El interruptor principal que usaremos, Enable.
    sc_in<bool> write;          // El control: 1 = Escribir, 0 = Leer.
    sc_in<sc_uint<8>> address;  // La dirección: ¿en qué casilla se guardó?, 8 bits.
    sc_in<sc_uint<8>> data_in;  // El dato que entra para guardarse.
    sc_out<sc_uint<8>> data_out;// El dato que sale cuando leemos.

    // LA MEMORIA INTERNA:
    // Este es el cuaderno con 256 renglones de 8 bits cada uno:
    sc_uint<8> mem[256];

    //LA LÓGICA DEL EJERCICIO:
    void proceso_memoria() {
        // Solo trabajamos si el "enable" está prendido.
        if (enable.read() == 1) {
            
            if (write.read() == 1) {
                // MODO ESCRITURA: Agarra el dato y guárdalo en la dirección indicada.
                mem[address.read()] = data_in.read();
                // Esto es opcional: Imprimir comentarios adicionales para depurar.
                // cout << "@" << sc_time_stamp() << " ESCRIBIENDO: " << data_in.read() << " en Dir: " << address.read() << endl;
            } 
            else {
                // MODO LECTURA: Busca en la dirección y pon el dato en la salida.
                data_out.write(mem[address.read()]);
            }
        }
    }

    // EL CONSTRUCTOR:
    SC_CTOR(Memoria) {
        // Usé SC_METHOD porque es lógica combinacional sincrónica:
        SC_METHOD(proceso_memoria);
        // Sensitive << clk.pos() significa que reacciona cuando el reloj sube
        sensitive << clk.pos();
    }
};
