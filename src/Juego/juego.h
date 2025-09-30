// definicion de la clase Jugador

#ifndef JUEGO_H
#define JUEGO_H

#include <stdint.h>
#include <string>
using String = std::string;   // Alias para que String funcione


class Juego {
    public:
        Juego(uint8_t N_Jugadores, uint8_t Primer_D, uint8_t segundo_D);
        ~Juego();

        // atributos
        uint8_t Numero;
        uint8_t Primer_D;
        uint8_t segundo_D;

        // metodos
        uint8_t getTurno();
        void cambio_turno();
        uint8_t getN_Jugadores();
        void setN_Jugadores(uint8_t N_Jugadores);
        

    private:
        // atributos
        uint8_t N_Jugadores;
       


        uint8_t turno;
        uint8_t timeOut_turno;
};

#endif
