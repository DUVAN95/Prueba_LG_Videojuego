#include "juego.h"

Juego::Juego(uint8_t N_Jugadores, uint8_t Primer_D, uint8_t segundo_D){
    this->N_Jugadores = N_Jugadores;
    this->Primer_D = Primer_D;
    this->segundo_D = segundo_D;
    this->Numero = 1;
    this->turno = 0;
    this->timeOut_turno = 3;
}

Juego::~Juego(){

}

void Juego::cambio_turno(){
    if(turno < N_Jugadores-1){
        turno ++;
    }else{
        turno = 0;
    }
}

uint8_t Juego::getTurno(){
    return turno;
}

uint8_t Juego::getN_Jugadores(){
    return N_Jugadores;
}

void Juego::setN_Jugadores(uint8_t N_Jugadores){
    this->N_Jugadores = N_Jugadores;
}



