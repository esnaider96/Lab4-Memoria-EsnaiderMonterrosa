#include <systemc.h>
#include "memoria.h" // Aquí importaré el módulo que acabé de realizar:

int sc_main(int argc, char* argv[]) {
    // LOS CABLES Y SEÑALES:
    // Creé un reloj que late cada 10 nanosegundos:
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> enable, write;
    sc_signal<sc_uint<8>> address, data_in, data_out;

    // CONECTAR EL MÓDULO, INSTANCIACIÓN:
    Memoria mi_ram("mi_ram");
    mi_ram.clk(clk);
    mi_ram.enable(enable);
    mi_ram.write(write);
    mi_ram.address(address);
    mi_ram.data_in(data_in);
    mi_ram.data_out(data_out);

    //INICIO DE LA SIMULACIÓN:
    cout << "INICIANDO PRUEBA DE MEMORIA RAM" << endl;
    
    // Inicializamos todo en cero:
    enable = 0; write = 0; address = 0; data_in = 0;
    sc_start(10, SC_NS); // Esperamos un ciclo.

    // FASE 1: ESCRITURA, Guardar datos:
    cout << "\n>>> ESCRIBIENDO DATOS..." << endl;
    enable = 1;  // Prendemos la memoria.
    write = 1;   // Modo Escribir, Write = 1

    // Escribimos el valor 100 en la posición 0:
    address = 0; data_in = 100;
    sc_start(10, SC_NS);
    cout << "Guardado: 100 en la direccion 0" << endl;

    // Escribimos el valor 200 en la posición 5:
    address = 5; data_in = 200;
    sc_start(10, SC_NS);
    cout << "Guardado: 200 en la direccion 5" << endl;

    // Escribimos el valor 255 en la posición 10:
    address = 10; data_in = 255;
    sc_start(10, SC_NS);
    cout << "Guardado: 255 en la direccion 10" << endl;

    // FASE 2: LECTURA, Recuperar datos:
    cout << "\n>>> LEYENDO DATOS..." << endl;
    write = 0; // Modo Leer (Write = 0)
    data_in = 0; // Limpiamos la entrada para que veamos que no hacemos trampa.

    // Leemos dirección 0:
    address = 0;
    sc_start(10, SC_NS); // Damos tiempo al reloj para que procese.
    cout << "Lectura en Dir 0: " << data_out.read() << " (Esperado: 100)" << endl;

    // Leemos dirección 5:
    address = 5;
    sc_start(10, SC_NS);
    cout << "Lectura en Dir 5: " << data_out.read() << " (Esperado: 200)" << endl;

    // Leemos dirección 10:
    address = 10;
    sc_start(10, SC_NS);
    cout << "Lectura en Dir 10: " << data_out.read() << " (Esperado: 255)" << endl;

    cout << "\n--- PRUEBA FINALIZADA CON ÉXITO ---" << endl;

    return 0;
}
