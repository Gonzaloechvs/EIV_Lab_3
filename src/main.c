/*********************************************************************************************************************
Copyright 2016-2025, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnologia
Universidad Nacional de Tucuman
http://www.microprocesadores.unt.edu.ar/

Copyright 2026-2035, Gonzalo Chaves <gonzaloechvs@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/

/**
 ** @file main.c
 ** @brief Punto de entrada de la aplicación.
 *
 * Este programa instancia un alumno utilizando el patrón ADT, solicita
 * su serialización a formato JSON y muestra el resultado por la salida estándar.
 */

/* === Headers files inclusions ================================================================ */

#include "alumno.h"
#include <stdio.h>

/* === Macros definitions ====================================================================== */

/** @brief Tamaño máximo en bytes asignado para el buffer de la cadena JSON. */
#define CADENA_SIZE 100

/* === Private variable definitions ============================================================ */

/** @brief Prefijo de texto utilizado al imprimir una salida JSON exitosa. */
static const char * const JSON_PREFIX = "JSON:\n";

/** @brief Mensaje de error a mostrar si el buffer de serialización queda chico. */
static const char * const ERROR_TXT = "Error: No hay espacio suficiente para generar la cadena JSON.";

/* === Public function implementation ========================================================== */

/**
 * @brief Punto de entrada principal de la aplicación.
 *
 * Este programa crea un alumno con datos de ejemplo, intenta serializarlo a JSON y muestra el resultado.
 * Si la serialización es exitosa, se imprime el JSON resultante; de lo contrario, se muestra un mensaje de error.
 *
 * * @return int Retorna 0 al finalizar la ejecución correctamente, o -1 en caso de error.
 */
int main(void) {
    alumno_t alumno = AlumnoCrear("Gonzalo", "Chaves", 12345678);

    if (alumno == NULL) {
        printf("Error: No se pudo asignar memoria para el alumno.\n");
        return -1;
    }

    char cadena[CADENA_SIZE];
    int result = AlumnoSerializar(alumno, cadena, CADENA_SIZE);

    if (result != -1) {
        printf("%s%s\n", JSON_PREFIX, cadena);
    } else {
        printf("%s\n", ERROR_TXT);
    }

    return 0;
}

/* === End of documentation ==================================================================== */
