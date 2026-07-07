/* 
Nombres: Suri Arias, Joel Cruz y Nicolas Menendez
Fecha:05/07/2026
Descripcion:
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivo.h"

void guardarEnArchivo(ListaProblemas *lista) {
    FILE *archivo = fopen(NOMBRE_ARCHIVO, "w");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir '%s' para guardar los datos.\n", NOMBRE_ARCHIVO);
        return;
    }

    Problema *actual = lista->cabeza;
    while (actual != NULL) {
        fprintf(archivo, "%s|%s|%d|%s|%s|%s|%s\n",
                actual->codigo,
                actual->descripcion,
                actual->incidentesAsociados,
                actual->causaRaiz,
                actual->solucionTemporal,
                actual->solucionDefinitiva,
                actual->estado);
        actual = actual->siguiente;
    }

    fclose(archivo); /* Cerrando el archivo despues de usarlo */
}

/* Abre el archivo en modo read , si el archivo no existe, se deuvelve null para que no muestre error */
void cargarDesdeArchivo(ListaProblemas *lista) {
    FILE *archivo = fopen(NOMBRE_ARCHIVO, "r");
    if (archivo == NULL) {
        return;
    }

    char linea[1024]; /* buffer temporal para leer cada linea del archivo */

    while (fgets(linea, sizeof(linea), archivo) != NULL) {

        /* Se quita el salto de linea final ('\n') que deja fgets */
        linea[strcspn(linea, "\n")] = '\0';

        /* Si la linea esta vacia (por ejemplo una linea en blanco al
         * final del archivo) se ignora y se continua con la siguiente. */
        if (strlen(linea) == 0) {
            continue;
        }

        /* strtok funciona como una tijera. Corta la linea cada vez que encuentra '|'.
         La primera vez recibe la linea, luego recibe NULL para seguir cortando
         */
        char *tokCodigo = strtok(linea, "|");
        char *tokDescripcion = strtok(NULL, "|");
        char *tokIncidentesAsociados = strtok(NULL, "|");
        char *tokCausaRaiz = strtok(NULL, "|");
        char *tokSolucionTemporal = strtok(NULL, "|");
        char *tokSolucionDefinitiva = strtok(NULL, "|");
        char *tokEstado = strtok(NULL, "|");


        /* Con el uso de malloc reservamos espacio en la memoria RAM, permitiendonos que la lista crezca
        indefinidamente */
        Problema *nuevo = (Problema *) malloc(sizeof(Problema));
        if (nuevo == NULL) {
            printf("Error: no hay memoria disponible al cargar el archivo.\n");
            fclose(archivo);
            return;
        }

        strncpy(nuevo->codigo, tokCodigo, TAM_CODIGO - 1);
        nuevo->codigo[TAM_CODIGO - 1] = '\0';

        strncpy(nuevo->descripcion, tokDescripcion, TAM_TEXTO - 1);
        nuevo->descripcion[TAM_TEXTO - 1] = '\0';

        nuevo->incidentesAsociados = atoi(tokIncidentesAsociados); /* texto -> entero */

        strncpy(nuevo->causaRaiz, tokCausaRaiz, TAM_TEXTO - 1);
        nuevo->causaRaiz[TAM_TEXTO - 1] = '\0';

        strncpy(nuevo->solucionTemporal, tokSolucionTemporal, TAM_TEXTO - 1);
        nuevo->solucionTemporal[TAM_TEXTO - 1] = '\0';

        strncpy(nuevo->solucionDefinitiva, tokSolucionDefinitiva, TAM_TEXTO - 1);
        nuevo->solucionDefinitiva[TAM_TEXTO - 1] = '\0';

        strncpy(nuevo->estado, tokEstado, TAM_ESTADO - 1);
        nuevo->estado[TAM_ESTADO - 1] = '\0';

        /* Insercion al final de la lista doblemente enlazada */
        nuevo->siguiente = NULL;
        nuevo->anterior = lista->cola;

        if (lista->cabeza == NULL) {
            lista->cabeza = nuevo;
            lista->cola = nuevo;
        } else {
            lista->cola->siguiente = nuevo;
            lista->cola = nuevo;
        }

        lista->total++;
    }

    fclose(archivo);
}
