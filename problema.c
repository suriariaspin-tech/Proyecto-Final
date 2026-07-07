/* Nombres: Suri Arias, Joel Cruz y Nicolas Menendez
Fecha: 05/07/2026
Descripcion: Logica de la lista doblemente enlazada para gestionar problemas
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problema.h"

/* Inicializa la lista dejandola vacia y en cero */
void inicializarLista(ListaProblemas *lista) {
    lista->cabeza = NULL;
    lista->cola = NULL;
    lista->total = 0;
}

/* Recorre la lista para encontrar un problema por su codigo */
Problema* buscarPorCodigo(ListaProblemas *lista, const char *codigo) {
    Problema *actual = lista->cabeza; /* empezamos desde el primer nodo */
    while (actual != NULL) {
        if (strcmp(actual->codigo, codigo) == 0) {
            return actual; /* encontrado: se retorna el nodo */
        }
        actual = actual->siguiente; /* avanzamos al siguiente nodo */
    }
    return NULL; /* no se encontro el codigo */
}
/* Registra un nuevo problema al final de la lista si el codigo no se repite */
int registrarProblema(ListaProblemas *lista, const char *codigo,
                       const char *descripcion, int incidentesAsociados,
                       const char *causaRaiz) {

    /* Evita registrar codigos duplicados */
    if (buscarPorCodigo(lista, codigo) != NULL) {
        return 0; 
    }

    /* Reserva memoria para el nuevo problema */
    Problema *nuevo = (Problema *) malloc(sizeof(Problema));
    if (nuevo == NULL) {
        printf("Error: no hay memoria disponible.\n");
        return 0;
    }

    /* Copia los datos basicos al nuevo nodo */
    strncpy(nuevo->codigo, codigo, TAM_CODIGO - 1);
    nuevo->codigo[TAM_CODIGO - 1] = '\0';

    strncpy(nuevo->descripcion, descripcion, TAM_TEXTO - 1);
    nuevo->descripcion[TAM_TEXTO - 1] = '\0';

    nuevo->incidentesAsociados = incidentesAsociados;

    strncpy(nuevo->causaRaiz, causaRaiz, TAM_TEXTO - 1);
    nuevo->causaRaiz[TAM_TEXTO - 1] = '\0';

    /* Valores iniciales por defecto del problema */
    strcpy(nuevo->solucionTemporal, "Sin definir");
    strcpy(nuevo->solucionDefinitiva, "Sin definir");
    strcpy(nuevo->estado, "Pendiente");

    /* Conecta el nuevo nodo al final de la lista */
    nuevo->siguiente = NULL;
    nuevo->anterior = lista->cola;

    if (lista->cabeza == NULL) {
        /* la lista estaba vacia: el nuevo nodo es cabeza y cola a la vez */
        lista->cabeza = nuevo;
        lista->cola = nuevo;
    } else {
        /* la lista ya tenia elementos: se conecta despues de la cola */
        lista->cola->siguiente = nuevo;
        lista->cola = nuevo;
    }

    /* Se actualiza el contador de elementos */
    lista->total++;

    return 1; 
}

/* Muestra en pantalla todos los datos de un problema */
void imprimirProblema(const Problema *p) {
    printf("----------------------------------------------\n");
    printf("Codigo : %s\n", p->codigo);
    printf("Descripcion : %s\n", p->descripcion);
    printf("Incidentes asociados : %d\n", p->incidentesAsociados);
    printf("Causa raiz : %s\n", p->causaRaiz);
    printf("Solucion temporal : %s\n", p->solucionTemporal);
    printf("Solucion definitiva : %s\n", p->solucionDefinitiva);
    printf("Estado : %s\n", p->estado);
    printf("----------------------------------------------\n");
}

/* Busca un problema y muestra su informacion */
void consultarProblema(ListaProblemas *lista, const char *codigo) {
    Problema *p = buscarPorCodigo(lista, codigo);
    if (p == NULL) {
        printf("No se encontro ningun problema con el codigo '%s'.\n", codigo);
        return;
    }
    imprimirProblema(p);
}

/* Actualiza el texto de la causa raiz de un problema */
int actualizarCausaRaiz(ListaProblemas *lista, const char *codigo,
                         const char *nuevaCausaRaiz) {
    Problema *p = buscarPorCodigo(lista, codigo);
    if (p == NULL) {
        return 0;
    }
    strncpy(p->causaRaiz, nuevaCausaRaiz, TAM_TEXTO - 1);
    p->causaRaiz[TAM_TEXTO - 1] = '\0';
    return 1;
}

/* Guarda la solucion temporal de un problema */
int registrarSolucionTemporal(ListaProblemas *lista, const char *codigo,
                               const char *solucionTemporal) {
    Problema *p = buscarPorCodigo(lista, codigo);
    if (p == NULL) {
        return 0;
    }
    strncpy(p->solucionTemporal, solucionTemporal, TAM_TEXTO - 1);
    p->solucionTemporal[TAM_TEXTO - 1] = '\0';
    return 1;
}

/* Guarda la solucion definitiva y cambia el estado a Resuelto */
int registrarSolucionDefinitiva(ListaProblemas *lista, const char *codigo,
                                 const char *solucionDefinitiva) {
    Problema *p = buscarPorCodigo(lista, codigo);
    if (p == NULL) {
        return 0;
    }
    strncpy(p->solucionDefinitiva, solucionDefinitiva, TAM_TEXTO - 1);
    p->solucionDefinitiva[TAM_TEXTO - 1] = '\0';
    strcpy(p->estado, "Resuelto");
    return 1;
}

/* Recorre la lista y muestra solo los problemas que siguen Pendientes */
void mostrarProblemasPendientes(ListaProblemas *lista) {
    Problema *actual = lista->cabeza;
    int encontrados = 0;

    printf("=== PROBLEMAS PENDIENTES ===\n");
    while (actual != NULL) {
        if (strcmp(actual->estado, "Pendiente") == 0) {
            imprimirProblema(actual);
            encontrados++;
        }
        actual = actual->siguiente;
    }

    if (encontrados == 0) {
        printf("No hay problemas pendientes registrados.\n");
    }
}

/* Libera la memoria dinamica de todos los elementos de la lista */
void liberarLista(ListaProblemas *lista) {
    Problema *actual = lista->cabeza;
    Problema *siguienteNodo;

    while (actual != NULL) {
        siguienteNodo = actual->siguiente; 
        free(actual);                      
        actual = siguienteNodo;            
    }

    lista->cabeza = NULL;
    lista->cola = NULL;
    lista->total = 0;
}