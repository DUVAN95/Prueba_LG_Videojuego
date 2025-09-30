#include "jugador.h"


Jugador::Jugador(String nombre)
{
    this->nombre = nombre;
    this->tiempo_pensar = 0;
}
Jugador::Jugador(){

}
Jugador::~Jugador(){

}

// setters  y getters
void Jugador::setNombre(String nombre){
    this->nombre = nombre;  
}

String Jugador::getNombre(){
    return nombre;
}
void Jugador::setTiempoPensar(uint8_t tiempo){
    this->tiempo_pensar = tiempo;
}

uint8_t Jugador::getTiempoPensar(){
    return tiempo_pensar;
}

// metodos
uint8_t Jugador::calcular_Resultado(uint8_t primer_D, uint8_t segundo_D, uint8_t Numero){
    
    uint8_t validador = 0;
    uint8_t divisible = no_divisible;

    if(Numero % primer_D == 0){
        validador += primer_D;
        divisible = divisible_primer_divisor;
    }
    if(Numero % segundo_D == 0){
        validador += segundo_D;
        divisible = divisible_segundo_divisor;
    }
    if(validador == (primer_D + segundo_D)){
        divisible = divisible_ambos_divisores;
    }

    return divisible;    
}

String Jugador::Responder(uint8_t primer_D, uint8_t segundo_D, uint8_t Numero){
    
    String palabra = "";
    
    switch (calcular_Resultado(primer_D, segundo_D, Numero))
    {
        case no_divisible:
            palabra = std::to_string(Numero);
            break;
        case divisible_primer_divisor:
            palabra = "Fizz";            
            break;
        case divisible_segundo_divisor:
            palabra = "Buzz";
            break;
        case divisible_ambos_divisores:
            palabra = "FizzBuzz";
            break;
        default:
            break;
    }
    //printf(" numero: %d --- primer_D: %d ---  segundo_D: %d --- modulo pd: %d --- modulo sd: %d", Numero, primer_D, segundo_D, Numero % primer_D, Numero % segundo_D);
    //printf("        Respuesta: %s\n", palabra.c_str());
    return palabra;

}
