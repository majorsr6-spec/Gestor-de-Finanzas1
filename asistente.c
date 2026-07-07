#include <stdio.h>              // Permite usar printf y scanf
#include <string.h>             // Permite usar funciones para cadenas
#include "asistente.h"          // Incluye la estructura y los prototipos

// Variable global que almacena la información de la meta
MetaFinanciera meta;


// Función para configurar la meta financiera
void configurarMeta()
{
    // Variable para guardar la opción elegida
    int opcion;

    // Título del asistente
    printf("\n------------------------------------\n");
    printf("     ASISTENTE FINANCIERO IA\n");
    printf("\n------------------------------------\n");

    // Pregunta si desea registrar una meta
    printf("¿Deseas registrar una meta financiera?\n");
    printf("1. Si\n");
    printf("2. No\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opcion);

    // Si no desea registrar una meta
    if(opcion == 2)
    {
        strcpy(meta.objetivo, "Sin meta");
        meta.costo = 0;
        meta.ahorro = 0;
        meta.trabaja = 0;
        meta.ingresoMensual = 0;

        return;
    }

    // Pide el nombre del objetivo
    printf("\n¿Que deseas comprar?: ");
    getchar();
    fgets(meta.objetivo, sizeof(meta.objetivo), stdin);

    // Elimina el salto de línea
    meta.objetivo[strcspn(meta.objetivo, "\n")] = '\0';

    // Pide el costo del objetivo
    printf("¿Cuanto cuesta?: ");
    scanf("%f", &meta.costo);

    // Pide el ahorro actual
    printf("¿Cuanto dinero tienes ahorrado?: ");
    scanf("%f", &meta.ahorro);

    // Pregunta si trabaja
    printf("\n¿Trabajas?\n");
    printf("1. Si\n");
    printf("2. No\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opcion);

    // Guarda si trabaja
    if(opcion == 1)
    {
        meta.trabaja = 1;

        // Pide el ingreso mensual
        printf("¿Cual es tu ingreso mensual?: ");
        scanf("%f", &meta.ingresoMensual);
    }
    else
    {
        meta.trabaja = 0;
        meta.ingresoMensual = 0;
    }

    // Mensaje de confirmación
    printf("\nMeta registrada correctamente.\n");
}
// Función para mostrar el progreso de la meta financiera
void mostrarProgreso()
{
    // Variable para guardar el porcentaje de avance
    float porcentaje;

    // Verifica si existe una meta registrada
    if(meta.costo <= 0)
    {
        printf("\nNo existe una meta financiera registrada.\n");
        return;
    }

    // Calcula el porcentaje de progreso
    porcentaje = (meta.ahorro / meta.costo) * 100;

    // Evita que el porcentaje sea mayor a 100
    if(porcentaje > 100)
    {
        porcentaje = 100;
    }

    // Muestra la información de la meta
    printf("\n-------------------------------------\n");
    printf("           META FINANCIERA\n");
    printf("---------------------------------------\n");
    printf("Objetivo: %s\n", meta.objetivo);
    printf("Costo: $%.2f\n", meta.costo);
    printf("Ahorro actual: $%.2f\n", meta.ahorro);
    printf("Progreso: %.2f%%\n", porcentaje);

    // Calcula cuánto dinero falta
    printf("Faltan: $%.2f\n", meta.costo - meta.ahorro);
}
// Función que analiza la situación financiera del usuario
void analizarFinanzas(float movimiento)
{
    // Actualiza el ahorro según el movimiento realizado
    meta.ahorro += movimiento;

    // Evita que el ahorro sea negativo
    if(meta.ahorro < 0)
    {
        meta.ahorro = 0;
    }

    // Muestra el progreso de la meta
    mostrarProgreso();

    // Si no existe una meta registrada
    if(meta.costo <= 0)
    {
        return;
    }

    printf("\n-----------------------------------\n");
    printf("      ASISTENTE FINANCIERO IA\n");
    printf("-------------------------------------\n");

    // Calcula el porcentaje de ahorro alcanzado
    float porcentaje = (meta.ahorro / meta.costo) * 100;

    // Analiza el progreso del usuario
    if(porcentaje >= 100)
    {
        printf("🎉 ¡Felicidades!\n");
        printf("Ya puedes comprar %s.\n", meta.objetivo);
    }
    else if(porcentaje >= 70)
    {
        printf("Excelente progreso.\n");
        printf("Estas muy cerca de cumplir tu meta.\n");
    }
    else if(porcentaje >= 40)
    {
        printf("Buen progreso.\n");
        printf("Continua ahorrando de forma constante.\n");
    }
    else
    {
        printf("Estas iniciando tu plan de ahorro.\n");
        printf("Procura reducir gastos innecesarios.\n");
    }

    // Si trabaja, calcula una estimación
    if(meta.trabaja == 1 && meta.ingresoMensual > 0)
    {
        float ahorroMensual = meta.ingresoMensual * 0.20;

        if(ahorroMensual > 0)
        {
            float meses = (meta.costo - meta.ahorro) / ahorroMensual;

            if(meses < 1)
            {
                meses = 1;
            }

            printf("\nSi ahorras el 20%% de tu ingreso mensual,\n");
            printf("podrias alcanzar tu meta en %.0f meses.\n", meses);
        }
    }

    // Analiza patrones de ahorro
    detectarPatrones();

    // Muestra un consejo personalizado
    consejoInteligente();
}
// Función que detecta patrones de ahorro y gasto
void detectarPatrones()
{
    // Si no existe una meta, termina la función
    if(meta.costo <= 0)
    {
        return;
    }

    // Calcula el porcentaje de ahorro alcanzado
    float porcentaje = (meta.ahorro / meta.costo) * 100;

    printf("\n----- ANALISIS DE LA IA -----\n");

    // Analiza el estado financiero del usuario
    if(porcentaje < 20)
    {
        printf("La IA detecta que tu nivel de ahorro es muy bajo.\n");
        printf("Reduce gastos innecesarios y evita compras impulsivas.\n");
    }
    else if(porcentaje < 50)
    {
        printf("La IA detecta un progreso aceptable.\n");
        printf("Puedes mejorar reduciendo algunos gastos diarios.\n");
    }
    else if(porcentaje < 80)
    {
        printf("La IA detecta un buen comportamiento financiero.\n");
        printf("Continua con ese ritmo de ahorro.\n");
    }
    else
    {
        printf("La IA detecta un excelente manejo de tus finanzas.\n");
        printf("Estas muy cerca de alcanzar tu objetivo.\n");
    }
}


// Función que muestra un consejo personalizado
void consejoInteligente()
{
    printf("\n----- CONSEJO PERSONALIZADO ----\n");

    // Si el usuario no trabaja
    if(meta.trabaja == 0)
    {
        printf("• Evita realizar gastos innecesarios.\n");
        printf("• Intenta generar una fuente de ingresos.\n");
        printf("• Prioriza ahorrar para cumplir tu meta.\n");
        return;
    }

    // Calcula cuánto representa el ahorro respecto al ingreso
    float porcentajeIngreso = (meta.ahorro / meta.ingresoMensual) * 100;

    if(porcentajeIngreso < 20)
    {
        printf("• Procura ahorrar al menos el 20%% de tu sueldo.\n");
        printf("• Reduce gastos pequeños que se repiten.\n");
    }
    else if(porcentajeIngreso < 50)
    {
        printf("• Vas por buen camino.\n");
        printf("• Mantén un presupuesto mensual.\n");
    }
    else
    {
        printf("• Excelente disciplina financiera.\n");
        printf("• Puedes considerar invertir parte de tus ahorros.\n");
    }
}