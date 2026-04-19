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
 ** @file alumno.c
 ** @brief Implementación de las funciones del módulo Alumno.
 * Contiene la definición de la estructura privada y la implementación de las
 * funciones de creación y serialización.
 */

/* === Headers files inclusions ================================================================ */

#include "alumno.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

/* === Private data type declarations ========================================================== */
/** * @brief Estructura interna que modela los datos de un alumno.
 */
struct alumno_s {
    char nombre[30];   /**< Nombre del alumno en formato de cadena C. */
    char apellido[30]; /**< Apellido del alumno en formato de cadena C. */
    int documento;     /**< Documento del alumno en entero sin signo. */
};

/* === Private function declarations =========================================================== */

/**
 * @brief Serializa un campo de texto generando el fragmento "clave": "valor".
 *
 * @param clave Etiqueta del campo en el JSON.
 * @param valor Contenido de texto a serializar.
 * @param cadena Buffer destino donde se escribe el resultado.
 * @param largo_disp Espacio máximo disponible en el buffer.
 * @return int Cantidad de caracteres escritos, o -1 si hubo error de espacio.
 */
static int SerializarTxt(const char * clave, const char * valor, char * cadena, size_t largo_disp);

/**
 * @brief Serializa un campo numérico generando el fragmento "clave": valor.
 *
 * @param clave Etiqueta del campo en el JSON.
 * @param valor Número entero a serializar.
 * @param cadena Buffer destino donde se escribe el resultado.
 * @param largo_disp Espacio máximo disponible en el buffer.
 * @return int Cantidad de caracteres escritos, o -1 si hubo error de espacio.
 */
static int SerializarNum(const char * clave, int valor, char * cadena, size_t largo_disp);

/* === Private function definitions ============================================================ */
static int SerializarTxt(const char * clave, const char * valor, char * cadena, size_t largo_disp) {
    int intentos = snprintf(cadena, largo_disp, "\"%s\": \"%s\"", clave, valor);

    if (intentos >= 0 && (size_t)intentos < largo_disp) {
        return intentos;
    }
    return -1;
}

static int SerializarNum(const char * clave, int valor, char * cadena, size_t largo_disp) {
    int intentos = snprintf(cadena, largo_disp, "\"%s\": %d", clave, valor);

    if (intentos >= 0 && (size_t)intentos < largo_disp) {
        return intentos;
    }
    return -1;
}

/* === Public function implementation ========================================================== */
alumno_t AlumnoCrear(const char * nombre, const char * apellido, int documento) {

    alumno_t alumno = malloc(sizeof(struct alumno_s));
    if (alumno == NULL) {
        return NULL;
    }

    strncpy(alumno->nombre, nombre, sizeof(alumno->nombre) - 1);
    alumno->nombre[sizeof(alumno->nombre) - 1] = '\0';

    strncpy(alumno->apellido, apellido, sizeof(alumno->apellido) - 1);
    alumno->apellido[sizeof(alumno->apellido) - 1] = '\0';

    alumno->documento = documento;

    return alumno;
}

int AlumnoSerializar(alumno_t alumno, char * cadena, size_t largo_disp) {
    int escritos;
    size_t total_escritos = 0;

    escritos = snprintf(cadena, largo_disp, "{\n");
    if (escritos < 0 || (size_t)escritos >= largo_disp)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = SerializarTxt("nombre", alumno->nombre, cadena, largo_disp);
    if (escritos == -1)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = snprintf(cadena, largo_disp, ",\n");
    if (escritos < 0 || (size_t)escritos >= largo_disp)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = SerializarTxt("apellido", alumno->apellido, cadena, largo_disp);
    if (escritos == -1)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = snprintf(cadena, largo_disp, ",\n");
    if (escritos < 0 || (size_t)escritos >= largo_disp)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = SerializarNum("documento", alumno->documento, cadena, largo_disp);
    if (escritos == -1)
        return -1;
    largo_disp = largo_disp - (size_t)escritos;
    cadena = cadena + escritos;
    total_escritos = total_escritos + (size_t)escritos;

    escritos = snprintf(cadena, largo_disp, "\n}");
    if (escritos < 0 || (size_t)escritos >= largo_disp)
        return -1;
    total_escritos = total_escritos + (size_t)escritos;

    return (int)total_escritos;
}

/* === End of documentation ==================================================================== */
