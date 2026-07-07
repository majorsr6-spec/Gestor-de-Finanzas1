#ifndef FINANZAS_H          // Evita que el archivo se incluya dos veces
#define FINANZAS_H

// Cantidad máxima de transacciones que puede almacenar el programa
#define MAX_TRANSACCIONES 20

// Estructura que representa una transacción
typedef struct
{
    char descripcion[50];   // Guarda la descripción del movimiento
    float monto;            // Guarda el valor de la transacción
    int tipo;               // 1 = Ingreso, 2 = Gasto

} Transaccion;


// Función para registrar un ingreso
void registrarIngreso();

// Función para registrar un gasto
void registrarGasto();

// Función para mostrar el balance general
void mostrarBalance();

// Función para mostrar el historial de movimientos
void mostrarHistorial();

// Función para cargar las transacciones desde el archivo
void cargarArchivo();

// Función para guardar una transacción en el archivo
void guardarTransaccion(Transaccion t);

#endif