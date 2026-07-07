#ifndef ARCHIVO_H
#define ARCHIVO_H

#include "problema.h"

/* Nombre del archivo de almacenamiento */
#define NOMBRE_ARCHIVO "problemas.txt"

/* Guarda la lista actual en el archivo, sobrescribiendo el contenido anterior */
void guardarEnArchivo(ListaProblemas *lista);

/* Carga los datos del archivo a la memoria al iniciar el programa */
void cargarDesdeArchivo(ListaProblemas *lista);

#endif 