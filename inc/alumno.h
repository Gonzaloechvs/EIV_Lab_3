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
 * @file alumno.h
 * @brief Declaraciones públicas del tipo de dato abstracto Alumno.
 *
 * Este archivo contiene la interfaz pública para el manejo de alumnos,
 * permitiendo su creación y su posterior serialización a formato JSON.
 */
#ifndef ALUMNO_H_
#define ALUMNO_H_

/* === Headers files inclusions ================================================================ */
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* === Public data type declarations =========================================================== */
/**
 * @brief Puntero a una estructura que modela los datos de un alumno.
 *
 * Se utiliza un puntero a una estructura sin miembros definidos en este archivo
 * para ocultar la implementación interna del tipo de dato Alumno.
 *
 */
typedef struct alumno_s * alumno_t;

/* === Public function declarations ============================================================ */

/**
 * @brief Crea una nueva instancia de un alumno.
 *
 * Esta función asigna memoria para un nuevo alumno y copia los datos proporcionados
 * en los campos correspondientes.
 *
 * @param nombre Cadena de caracteres constante con el nombre del alumno.
 * @param apellido Cadena de caracteres constante con el apellido del alumno.
 * @param documento Número entero con el documento de identidad.
 * @return alumno_t Puntero a la instancia creada. Retorna NULL si falló la asignación de memoria.
 */
alumno_t AlumnoCrear(const char * nombre, const char * apellido, int documento);

/**
 * @brief Serializa la información de un alumno a formato JSON.
 *
 * Esta función convierte los datos del alumno en una representación JSON y la almacena
 * en el buffer proporcionado. Se asegura de no exceder el tamaño disponible en el buffer.
 *
 * @param alumno Puntero a la instancia del alumno a serializar.
 * @param cadena Buffer de caracteres donde se almacenará el JSON resultante.
 * @param largo_disp Tamaño máximo en bytes disponible en el buffer de salida.
 * @return int Retorna la cantidad total de caracteres escritos en el buffer.
 * Retorna -1 si el espacio disponible no fue suficiente.
 */
int AlumnoSerializar(alumno_t alumno, char * cadena, size_t largo_disp);

#ifdef __cplusplus
}
#endif

#endif /* ALUMNO_H_ */