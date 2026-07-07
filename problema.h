#ifndef PROBLEMA_H   
#define PROBLEMA_H   

/* Tamaños maximos para las cadenas de texto */
#define TAM_CODIGO 20 /* Tamano maximo del codigo */
#define TAM_TEXTO 200 /* Tamano maximo de la desxripcion del problema*/
#define TAM_ESTADO 20 /* Tamano para poner si el problema esta pendiente o resuelto */


typedef struct Problema {
    char codigo[TAM_CODIGO];
    char descripcion[TAM_TEXTO];
    int incidentesAsociados;
    char causaRaiz[TAM_TEXTO];
    char solucionTemporal[TAM_TEXTO];
    char solucionDefinitiva[TAM_TEXTO];
    char estado[TAM_ESTADO];

    struct Problema *anterior; /* puntero al nodo anterior (lista doble) */
    struct Problema *siguiente; /* puntero al nodo siguiente (lista doble) */
} Problema;

/* Estructura que controla la lista completa */
typedef struct {
Problema *cabeza; /* Primer elemento */
    Problema *cola; /* Ultimo elemento */
    int total; /* Contador de problemas */
} ListaProblemas;

/* Inicializa una lista vacia */
void inicializarLista(ListaProblemas *lista);

/* Registra un problema reservando memoria e insertandolo al final */
int registrarProblema(ListaProblemas *lista, const char *codigo,const char *descripcion, int incidentesAsociados,const char *causaRaiz);

/* Busca un problema recorriendo la lista por su codigo */
Problema* buscarPorCodigo(ListaProblemas *lista, const char *codigo);

/* Busca un problema por codigo y lo imprime en pantalla */
void consultarProblema(ListaProblemas *lista, const char *codigo);
/* Modifica la causa raiz de un problema existente */
int actualizarCausaRaiz(ListaProblemas *lista, const char *codigo,
                         const char *nuevaCausaRaiz);

/* Registra la solucion temporal de un problema */
int registrarSolucionTemporal(ListaProblemas *lista, const char *codigo,
                               const char *solucionTemporal);

/* Registra la solucion definitiva y cambia el estado a Resuelto */
int registrarSolucionDefinitiva(ListaProblemas *lista, const char *codigo,
                                 const char *solucionDefinitiva);

/* Muestra unicamente los problemas con estado Pendiente */
void mostrarProblemasPendientes(ListaProblemas *lista);

/* Muestra la ficha con todos los datos de un problema */
void imprimirProblema(const Problema *p);

/* Libera la memoria de toda la lista al finalizar el programa */
void liberarLista(ListaProblemas *lista);

#endif 