#include <stdio.h>              // Permite usar printf y scanf
#include "finanzas.h"           // Funciones del gestor de finanzas
#include "asistente.h"          // Funciones del asistente inteligente

// Función principal del programa
int main()
{
    // Variable que almacena la opción elegida por el usuario
    int opcion;

    // Carga las transacciones guardadas en el archivo
    cargarArchivo();

    // Configura la meta financiera del usuario
    configurarMeta();

    // Bucle principal del programa
    do
    {
        // Muestra el menú principal
        printf("\n---------------------------------\n");
        printf("     GESTOR DE FINANZAS PERSONALES\n");
        printf("-----------------------------------\n");
        printf("1. Registrar ingreso\n");
        printf("2. Registrar gasto\n");
        printf("3. Ver balance general\n");
        printf("4. Ver historial\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");

        // Lee la opción ingresada
        scanf("%d", &opcion);

        // Ejecuta la opción seleccionada
        switch(opcion)
        {
            case 1:
                // Registra un ingreso
                registrarIngreso();
                break;

            case 2:
                // Registra un gasto
                registrarGasto();
                break;

            case 3:
                // Muestra el balance general
                mostrarBalance();
                break;

            case 4:
                // Muestra el historial de movimientos
                mostrarHistorial();
                break;

            case 5:
                // Mensaje al salir
                printf("\nGracias por usar el Gestor de Finanzas Personales.\n");
                break;

            default:
                // Opción inválida
                printf("\nOpcion no valida. Intente nuevamente.\n");
        }

    } while(opcion != 5);

    // Finaliza correctamente el programa
    return 0;
}