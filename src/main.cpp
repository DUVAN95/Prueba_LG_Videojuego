#include "Juego/juego.h"
#include "Jugador/jugador.h"

#include <conio.h> // Lectura de teclado

#include <pthread.h>
#include <iostream>
#include <unistd.h>
#include <stdio.h>



#define proceso_Menu_Configuracion     0
#define proceso_Menu_Inicializar_Juego     1
#define proceso_Juego                  2

bool juego_Statico = false;

uint8_t proceso_Actual = proceso_Menu_Configuracion;
uint8_t opcion = 0;
bool Enter_Activado = false;


Juego* Juego_creado;
Jugador* jugadores;


// delcaracion de metodos
void Next_Proceso();
void Menu_Configuracion();
void Menu_Inicializar_Juego();
void ingresar_Datos_Juego();
uint8_t seleccion(uint8_t N_Opciones);
void visualizar_Juego();
String print_Campo(String contenido, bool barra);





/// Metodos de configuracion

void Next_Proceso(){
    switch (proceso_Actual){
        case proceso_Menu_Configuracion:
            
            Juego_creado = nullptr;
            jugadores = nullptr;
            delete Juego_creado;
            delete[] jugadores;

            proceso_Actual = proceso_Menu_Inicializar_Juego;
            break;
        case proceso_Menu_Inicializar_Juego:
            proceso_Actual = proceso_Juego;
            break;
        case proceso_Juego:
            proceso_Actual = proceso_Menu_Configuracion;
            break;
        default:
            break;
    }
}

void Menu_Configuracion(){
    system("cls");
    std::cout << "Menu de Configuracion de Juego\n";
    printf("   %c   Opcion 1: Juego Predeterminado con 4 jugadores y divisores 3 y 5)\n", opcion == 0 ?  '*':' ');
    printf("   %c   Opcion 2: Juego Personalizado\n", opcion == 1 ?  '*':' ');
}

void Menu_Inicializar_Juego()
{   
    // muestra en pantalla las opciones de configuracion predeterminadas por unos segundos
    if(opcion == 0){
        juego_Statico = true;
    }else{
        juego_Statico = false; 
    }

    if(juego_Statico){
        Juego_creado = new Juego (4, 3, 5);

        jugadores = new Jugador[4];

        jugadores[0] = Jugador("Andres");
        jugadores[1] = Jugador("Daniel");
        jugadores[2] = Jugador("Carmen");
        jugadores[3] = Jugador("Sandra");

        system("cls");
        std::cout << "*************************************************************************\n";
        std::cout << " *     Se ha cargado el Juego predeterminado con:                       *\n";
        std::cout << " *             Numero de jugadores: 4                                   *\n";
        std::cout << " *             Primer divisor: 3                                        *\n";
        std::cout << " *             Segundo divisor: 5                                       *\n";
        std::cout << " *             Jugadores: Andres, Daniel, Carmen, Sandra                *\n";
        std::cout << "*************************************************************************\n";
        std::cout << "****************** Presionar Enter para continuar ***********************\n";
    }else{
        
        system("cls");
        std::cout << "*************************************************************************\n";
        std::cout << " *     Ingrese los datos para personlizar el juego:                     *\n";
        std::cout << "*************************************************************************\n";
        ingresar_Datos_Juego();
    }
}


void ingresar_Datos_Juego(){
    // ingresar Numero de Jugadores
    
    int N_jugadores;
    std::cout << "Ingrese el numero de jugadores: ";
    std::cin >> N_jugadores;
    printf("Numero de jugadores: %d \n", N_jugadores);
    
    // ingresar primer Divisor
    int Primer_D;
    std::cout << "Ingrese el primer divisor: ";
    std::cin >> Primer_D;

    // ingresar segundo Divisor
    int Segundo_D;
    std::cout << "Ingrese el segundo divisor: ";    
    std::cin >> Segundo_D;

    // Inicializacion de Juego
    Juego_creado = new Juego ((uint8_t)N_jugadores, (uint8_t)Primer_D, (uint8_t)Segundo_D);

    // ---------- Inicializar Jugadores
    
    jugadores = new Jugador[Juego_creado->getN_Jugadores()];

    for(uint8_t i= 0; i < Juego_creado->getN_Jugadores(); i++){
        String Nombre;
        std::cout << "Ingrese el nombre del jugador " << (i+1) << " : ";
        std::cin >> Nombre;
        //printf("Nombre del jugador %d : %s \n", (i+1), Nombre.c_str());
        jugadores[i] = Jugador(Nombre);
    }    
}


void visualizar_Juego(){
    system("cls");
    printf(" *************************************************************************\n");
    printf(" *     Jugador 1  jugador 2  Jugador 3     ....    ....                  *\n");
    printf(" *     Respuesta  Respuesta  Respuesta     ....    ....                  *\n");
    printf(" *************************************************************************\n");
    printf("\n\n\n");
   
    printf(" ****************************** turno: %d *******************************************\n", Juego_creado->getTurno() + 1 );
    
    // impirimir barra superior
    for (uint8_t i = 0; i < Juego_creado->getN_Jugadores(); i++){
        printf("%s", print_Campo("", true).c_str());
    }
    printf("\n");
    
    // imprimir nombres de jugadores
    printf("*\n*");
    for (uint8_t i = 0; i < Juego_creado->getN_Jugadores(); i++){
        printf("%s", print_Campo(jugadores[i].getNombre(), false).c_str());
    }
    printf("\n");


    // imporimir respuestas
    printf("*");
    for (uint8_t i = 0; i < Juego_creado->getN_Jugadores(); i++){
        if(Juego_creado->getTurno() == i){
            printf("%s", print_Campo(jugadores[i].Responder(Juego_creado->Primer_D, Juego_creado->segundo_D, Juego_creado->Numero), false).c_str());
        }else{
            printf("%s", print_Campo("", false).c_str());
        }
    }
    printf("\n");

    printf("*\n");
    // impirimir barra inferior
    for (uint8_t i = 0; i < Juego_creado->getN_Jugadores(); i++){
        printf("%s", print_Campo("", true).c_str());
    }
    printf("\n\n\n");

    std::cout << "****************** Presionar Enter para Reiniciar ***********************\n";

    
}

//// Spaciado matricial por numero de caracteres segun el numero de jugadores
// cada campo tendra un espacio de 15 caracteres.
String print_Campo(String contenido, bool barra){
    int caracteres_faltantes = 15 - contenido.length();
    int Esp_bordes = caracteres_faltantes / 2;  

    String Bordes = "";
    for(int i = 0; i < Esp_bordes; i++){
        if(barra){
            Bordes +=  "*";
        }else{
            Bordes +=  " ";
        }
    }

    return Bordes + contenido + Bordes;
}


// Multitareas -----
pthread_t thread_rotacion;
pthread_t thread_pantalla;
pthread_t thread_lectura_comandos;

void *visualizacion_Pantalla(void* args){
    printf("inicio multi Visuualizacion .....\n");
    for(;;){
        switch (proceso_Actual)
        {
            case proceso_Menu_Configuracion:
                Menu_Configuracion();  
                break;
            case proceso_Menu_Inicializar_Juego:
                Menu_Inicializar_Juego();
                if(opcion == 0){
                    while(Enter_Activado == false){
                        // espera por enter
                    }
                    Enter_Activado = false;
                }else{
                    Next_Proceso();
                }
                break;
            case proceso_Juego:
                // proceso_Actual = proceso_Menu_Configuracion;
                // visualizacion del juego
                visualizar_Juego();             
                break;
            
            default:
                break;
        }

        if(proceso_Actual == proceso_Juego){
            usleep(600000); 
        }else{
            sleep(1);   
        }
        
    }
}


void *rotacion_Turno(void* args){
    for(;;){

        if(proceso_Actual == proceso_Juego){
            Juego_creado->Numero++;
            Juego_creado->cambio_turno();
            sleep(2);
        }else{
            usleep(250000);
        }
    }
}

uint8_t seleccion(uint8_t N_Opciones){
    
    int Tecla = getch();
    switch (Tecla)
    {
        case 72:
            if(opcion > 0){
                opcion--;
            }
            break;
        case 80:
            if(opcion < N_Opciones-1){
                opcion++;
            }
            break;
        case 13:
            // pasar al siguiente proceso
            // enter
            Enter_Activado = true;;
            Next_Proceso();
            return opcion;
            break;

        default:
            break;
    }
    return opcion;
}


void *lectura_comandos(void* args){
    printf("inicio multi teclado .....\n");
    for(;;){
        switch (proceso_Actual){
            case proceso_Menu_Configuracion:
                opcion = seleccion(2) == 1 ? true : false;
                break;
            case proceso_Menu_Inicializar_Juego:
                if(opcion == 0){ // en el juego estatico esta parte espera por el enter
                    opcion = seleccion(0); // espera por enter;
                }
                break;
            
            case proceso_Juego:
                opcion = seleccion(0); // espera por enter;
                break;
            
            default:
                break;
        }

    }
}


int main()
{
    printf("\n\n\n *********************** Iniciando Juego FizzBuzz ****************** \n");
    
   

    pthread_create(&thread_rotacion, NULL, rotacion_Turno, NULL);
    pthread_create(&thread_pantalla, NULL, visualizacion_Pantalla, NULL);
    pthread_create(&thread_lectura_comandos, NULL, lectura_comandos, NULL);
    
    pthread_join(thread_rotacion,NULL);
    pthread_join(thread_pantalla,NULL);
    pthread_join(thread_lectura_comandos,NULL);




    //return 0;
}
