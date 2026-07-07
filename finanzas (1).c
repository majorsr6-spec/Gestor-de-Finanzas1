#include <stdio.h>          // Permite usar printf, scanf y archivos
#include <string.h>         // Permite usar funciones para cadenas
#include "finanzas.h"       // Incluye las funciones del gestor
#include "asistente.h"      // Incluye el asistente financiero

// Arreglo donde se almacenan las transacciones
Transaccion transacciones[MAX_TRANSACCIONES];

// Variable que lleva el número de transacciones registradas
int cantidad = 0;


// Función para cargar las transacciones desde el archivo
void cargarArchivo()
{
    // Puntero para manejar el archivo
    FILE *archivo;

    // Abre el archivo en modo lectura binaria
    archivo = fopen("transacciones.dat", "rb");

    // Si el archivo no existe, termina la función
    if(archivo == NULL)
    {
        return;
    }

    // Lee todas las transacciones guardadas
    while(fread(&transacciones[cantidad], sizeof(Transaccion), 1, archivo) == 1)
    {
        // Aumenta el contador
        cantidad++;

        // Evita sobrepasar el tamaño del arreglo
        if(cantidad >= MAX_TRANSACCIONES)
        {
            break;
        }
    }

    // Cierra el archivo
    fclose(archivo);
}


// Función para guardar una transacción en el archivo
void guardarTransaccion(Transaccion t)
{
    // Puntero para manejar el archivo
    FILE *archivo;

    // Abre el archivo en modo agregar binario
    archivo = fopen("transacciones.dat", "ab");

    // Verifica que el archivo se abrió correctamente
    if(archivo == NULL)
    {
        printf("Error al abrir el archivo.\n");
        return;
    }

    // Guarda la transacción
    fwrite(&t, sizeof(Transaccion), 1, archivo);

    // Cierra el archivo
    fclose(archivo);
}
// Función para registrar un ingreso
void registrarIngreso()
{
    // Variable donde se almacenará el nuevo ingreso
    Transaccion nueva;

    // Verifica si el arreglo está lleno
    if(cantidad >= MAX_TRANSACCIONES)
    {
        printf("\nNo hay espacio para registrar mas transacciones.\n");
        return;
    }

    // Limpia el buffer del teclado
    while(getchar() != '\n');

    // Pide la descripción del ingreso
    printf("\nIngrese la descripcion del ingreso: ");
    fgets(nueva.descripcion, sizeof(nueva.descripcion), stdin);

    // Elimina el salto de línea
    nueva.descripcion[strcspn(nueva.descripcion, "\n")] = '\0';

    // Pide el monto
    printf("Ingrese el monto: $");
    scanf("%f", &nueva.monto);

    // Indica que es un ingreso
    nueva.tipo = 1;

    // Guarda la transacción en el arreglo
    transacciones[cantidad] = nueva;

    // Aumenta el contador
    cantidad++;

    // Guarda la transacción en el archivo
    guardarTransaccion(nueva);

    // Actualiza el asistente inteligente
    analizarFinanzas(nueva.monto);

    // Mensaje de confirmación
    printf("\nIngreso registrado correctamente.\n");
}



// Función para registrar un gasto
void registrarGasto()
{
    // Variable donde se almacenará el nuevo gasto
    Transaccion nueva;

    // Verifica si el arreglo está lleno
    if(cantidad >= MAX_TRANSACCIONES)
    {
        printf("\nNo hay espacio para registrar mas transacciones.\n");
        return;
    }

    // Limpia el buffer del teclado
    while(getchar() != '\n');

    // Pide la descripción del gasto
    printf("\nIngrese la descripcion del gasto: ");
    fgets(nueva.descripcion, sizeof(nueva.descripcion), stdin);

    // Elimina el salto de línea
    nueva.descripcion[strcspn(nueva.descripcion, "\n")] = '\0';

    // Pide el monto
    printf("Ingrese el monto: $");
    scanf("%f", &nueva.monto);

    // Indica que es un gasto
    nueva.tipo = 2;

    // Guarda la transacción en el arreglo
    transacciones[cantidad] = nueva;

    // Aumenta el contador
    cantidad++;

    // Guarda la transacción en el archivo
    guardarTransaccion(nueva);

    // Actualiza el asistente inteligente
    analizarFinanzas(-nueva.monto);

    // Mensaje de confirmación
    printf("\nGasto registrado correctamente.\n");
}
// Función para mostrar el historial de movimientos
void mostrarHistorial()
{
    // Verifica si existen transacciones
    if(cantidad == 0)
    {
        printf("\nNo existen movimientos registrados.\n");
        return;
    }

    // Título del historial
    printf("\n-----------------------------------\n");
    printf("        HISTORIAL DE MOVIMIENTOS\n");
    printf("-------------------------------------\n");

    // Recorre todas las transacciones
    for(int i = 0; i < cantidad; i++)
    {
        // Si es un ingreso
        if(transacciones[i].tipo == 1)
        {
            printf("%d. Ingreso | %s | $%.2f\n",
                   i + 1,
                   transacciones[i].descripcion,
                   transacciones[i].monto);
        }
        else
        {
            printf("%d. Gasto   | %s | $%.2f\n",
                   i + 1,
                   transacciones[i].descripcion,
                   transacciones[i].monto);
        }
    }
}


// Función para mostrar el balance general
void mostrarBalance()
{
    // Variables para acumular ingresos y gastos
    float ingresos = 0;
    float gastos = 0;
    float balance = 0;

    // Verifica si existen transacciones
    if(cantidad == 0)
    {
        printf("\nNo existen transacciones registradas.\n");
        return;
    }

    // Recorre todas las transacciones
    for(int i = 0; i < cantidad; i++)
    {
        // Si es un ingreso
        if(transacciones[i].tipo == 1)
        {
            ingresos += transacciones[i].monto;
        }
        else
        {
            gastos += transacciones[i].monto;
        }
    }

    // Calcula el balance
    balance = ingresos - gastos;

    // Muestra el resumen financiero
    printf("\n-----------------------------------\n");
    printf("         BALANCE GENERAL\n");
    printf("--------------------------------------\n");
    printf("Total de ingresos : $%.2f\n", ingresos);
    printf("Total de gastos   : $%.2f\n", gastos);
    printf("Balance final     : $%.2f\n", balance);

    // Si existe una meta financiera, muestra el progreso
    if(meta.costo > 0)
    {
        printf("\n========== META FINANCIERA ==========\n");
        printf("Objetivo        : %s\n", meta.objetivo);
        printf("Costo           : $%.2f\n", meta.costo);
        printf("Ahorro actual   : $%.2f\n", meta.ahorro);
        printf("Falta ahorrar   : $%.2f\n", meta.costo - meta.ahorro);
    }
}