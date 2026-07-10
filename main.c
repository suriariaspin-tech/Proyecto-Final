/* Nombres: Suri Arias, Joel Cruz y Nicolas Menendez
Fecha: 05/07/2026
Descripcion: Archivo principal donde se ejecuta el menu y el programa
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problema.h"
#include "archivo.h"
/* Lee texto y quita el salto de linea */
void leerLinea(char *destino, int tamano) {
    if (fgets(destino, tamano, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0'; /* quita el '\n' final */
    } else {
        destino[0] = '\0';
    }
}

/* Valida que el usuario ingrese un numero entero correcto */
int leerEntero(const char *mensaje) {
    char buffer[64];
    int valor;
    int valido = 0;

    do {
        printf("%s", mensaje);
        leerLinea(buffer, sizeof(buffer));

        /* sscanf retorna cuantos valores logro convertir; si logro
         * convertir exactamente 1 entero, el dato es valido. */
        if (sscanf(buffer, "%d", &valor) == 1) {
            valido = 1;
        } else {
            printf("Dato invalido. Debe ingresar un numero entero.\n");
        }
    } while (!valido);

    return valor;
}

/* Mostrar Menu*/
void mostrarMenu(void) {
    printf("\n============================================\n");
    printf(" MODULO: GESTION DE PROBLEMAS (Grupo 2)\n");
    printf("============================================\n");
    printf("1. Registrar problema\n");
    printf("2. Consultar problema\n");
    printf("3. Actualizar causa raiz\n");
    printf("4. Registrar solucion temporal\n");
    printf("5. Registrar solucion definitiva\n");
    printf("6. Mostrar problemas pendientes\n");
    printf("7. Salir\n");
    printf("============================================\n");
}

int main(void) {
    ListaProblemas lista; /* la lista doblemente enlazada en memoria */
    int opcion;
    char codigo[TAM_CODIGO];
    char texto[TAM_TEXTO];


    inicializarLista(&lista);
    cargarDesdeArchivo(&lista);

    printf("Se cargaron %d problema(s) desde '%s'.\n", lista.total, NOMBRE_ARCHIVO);

    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {

            case 1: { /* Registrar problema */
                char descripcion[TAM_TEXTO];
                char causaRaiz[TAM_TEXTO];
                int incidentes;

                printf("\n--- Registrar nuevo problema ---\n");

                /* Pedir codigo hasta que sea unico en la lista */
                while (1) {
                    printf("Codigo: ");
                    leerLinea(codigo, sizeof(codigo));
                    if (buscarPorCodigo(&lista, codigo) != NULL) {
                        printf("Ya existe un problema con el codigo '%s'. Ingrese otro.\n", codigo);
                    } else {
                        break; /* codigo unico */
                    }
                }

                printf("Descripcion: ");
                leerLinea(descripcion, sizeof(descripcion));

                incidentes = leerEntero("Cantidad de incidentes asociados: ");

                printf("Causa raiz (si aun no se conoce, escriba 'Desconocida'): ");
                leerLinea(causaRaiz, sizeof(causaRaiz));

                if (registrarProblema(&lista, codigo, descripcion, incidentes, causaRaiz)) {
                    guardarEnArchivo(&lista); /* se persiste de inmediato */
                    printf("Problema registrado correctamente.\n");
                } else {
                    /* Esto no deberia ocurrir porque validamos antes, pero lo manejamos */
                    printf("Error: no se pudo registrar el problema con el codigo '%s'.\n", codigo);
                }
                break;
            }

            case 2: { /* Consultar problema */
                printf("\n--- Consultar problema ---\n");
                printf("Codigo a consultar: ");
                leerLinea(codigo, sizeof(codigo));
                consultarProblema(&lista, codigo);
                break;
            }

            case 3: { /* Actualizar causa raiz */
                printf("\n--- Actualizar causa raiz ---\n");
                printf("Codigo del problema: ");
                leerLinea(codigo, sizeof(codigo));
                printf("Nueva causa raiz: ");
                leerLinea(texto, sizeof(texto));

                if (actualizarCausaRaiz(&lista, codigo, texto)) {
                    guardarEnArchivo(&lista);
                    printf("Causa raiz actualizada correctamente.\n");
                } else {
                    printf("No se encontro ningun problema con el codigo '%s'.\n", codigo);
                }
                break;
            }

            case 4: { /* Registrar solucion temporal */
                printf("\n--- Registrar solucion temporal ---\n");
                printf("Codigo del problema: ");
                leerLinea(codigo, sizeof(codigo));
                printf("Solucion temporal: ");
                leerLinea(texto, sizeof(texto));

                if (registrarSolucionTemporal(&lista, codigo, texto)) {
                    guardarEnArchivo(&lista);
                    printf("Solucion temporal registrada correctamente.\n");
                } else {
                    printf("No se encontro ningun problema con el codigo '%s'.\n", codigo);
                }
                break;
            }

            case 5: { /* Registrar solucion definitiva */
                printf("\n--- Registrar solucion definitiva ---\n");
                printf("Codigo del problema: ");
                leerLinea(codigo, sizeof(codigo));
                printf("Solucion definitiva: ");
                leerLinea(texto, sizeof(texto));

                if (registrarSolucionDefinitiva(&lista, codigo, texto)) {
                    guardarEnArchivo(&lista);
                    printf("Solucion definitiva registrada. El problema paso a estado 'Resuelto'.\n");
                } else {
                    printf("No se encontro ningun problema con el codigo '%s'.\n", codigo);
                }
                break;
            }

            case 6: { /* Mostrar problemas pendientes */
                printf("\n");
                mostrarProblemasPendientes(&lista);
                break;
            }

            case 7: { /* Salir */
                printf("\nGuardando datos antes de salir...\n");
                guardarEnArchivo(&lista); 
                printf("Hasta pronto.\n");
                break;
            }

            default: {
                printf("Opcion invalida. Intente nuevamente.\n");
                break;
            }
        }

    } while (opcion != 7);

   /* Vaciamos la memoria RAM antes de cerrar el programa */
    liberarLista(&lista);

    return 0;
}
