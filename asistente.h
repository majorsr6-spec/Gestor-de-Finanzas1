#ifndef ASISTENTE_H
#define ASISTENTE_H

// Estructura que almacena la meta financiera del usuario
typedef struct
{
    char objetivo[50];
    float costo;
    float ahorro;
    int trabaja;
    float ingresoMensual;

} MetaFinanciera;

// Función para configurar la meta financiera
void configurarMeta();

// Función para mostrar el progreso de la meta
void mostrarProgreso();

// Función que analiza la situación financiera
void analizarFinanzas(float gasto);

// Permite acceder a la meta desde otros archivos
extern MetaFinanciera meta;

// Función que detecta patrones de gasto
void detectarPatrones();

// Función que muestra un consejo financiero
void consejoInteligente();

#endif