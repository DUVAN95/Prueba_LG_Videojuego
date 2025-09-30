// definicion de la clase Jugador

#ifndef JUGADOR_H
#define JUGADOR_H

#include <stdint.h>
#include <string>
using String = std::string;   // Alias para que String funcione

#define no_divisible                    0
#define divisible_primer_divisor        1
#define divisible_segundo_divisor       2
#define divisible_ambos_divisores       3


class Jugador {
    public:
        Jugador(String nombre);
        Jugador();
        ~Jugador(); 

        // setters  y getters
        void setNombre(String nombre);
        String getNombre();
        void setTiempoPensar(uint8_t tiempo);
        uint8_t getTiempoPensar();

        // metodos
        String Responder(uint8_t primer_D, uint8_t segundo_D, uint8_t Numero);
    
    private:
        // atributos
        String nombre;
        uint8_t tiempo_pensar;
        // metodos
        uint8_t calcular_Resultado(uint8_t primer_D, uint8_t segundo_D, uint8_t Numero);
};

#endif
