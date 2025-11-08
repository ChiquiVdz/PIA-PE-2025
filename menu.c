#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "models.h"

void gestionarMenu()
{
    int opcion;
    
    do
	{
        printf("\n--- GESTION DE MENU ---\n");
        printf("1. Agregar platillo\n");
        printf("2. Mostrar menu\n");
        printf("0. Volver\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        while (getchar() != '\n');
        
        switch (opcion)
		{
            case 1:
                agregarPlatillo();
                break;
            case 2:
                mostrarMenu();
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("Opcion invalida. Intente de nuevo.\n");
        }
    } while (opcion != 0);
}

int generarId() 
{
    FILE *archivo = fopen("platillos.dat", "rb");
    if (!archivo)
        return 1;
    
    Platillo p;
    int max_id = 0;
    
    while (fread(&p, sizeof(Platillo), 1, archivo))
	{
        if (p.id > max_id)
            max_id = p.id;
    }
    
    fclose(archivo);
    return max_id + 1;
}

void agregarPlatillo()
{
    Platillo nuevo;
    FILE *archivo;
    
    nuevo.id = generarId();
    
    printf("\nIngrese nombre del platillo: ");
    fgets(nuevo.nombre, 50, stdin);
    nuevo.nombre[strcspn(nuevo.nombre, "\n")] = 0;
    
    printf("Categoria: ");
    fgets(nuevo.categoria, 50, stdin);
    nuevo.categoria[strcspn(nuevo.categoria, "\n")] = 0;
    
    printf("Precio: ");
    scanf("%f", &nuevo.precio);
    while (getchar() != '\n');
    
    archivo = fopen("platillos.dat", "ab");
    if (!archivo)
	{
        printf("Error: No se pudo abrir el archivo para guardar.\n");
        return;
    }
    
    if (fwrite(&nuevo, sizeof(Platillo), 1, archivo) == 1)
        printf("Platillo agregado correctamente.\n");
    else
        printf("Error: No se pudo guardar el platillo.\n");
    
    
    fclose(archivo);
}

void mostrarMenu()
{
    FILE *archivo = fopen("platillos.dat", "rb");
    if (!archivo)
	{
        printf("\nNo hay platillos en el menu.\n");
        return;
    }
    
    Platillo p;
    int hayPlatillos = 0;
    
    printf("\n=== MENU DEL RESTAURANTE ===\n");
    printf("ID  Nombre              Categoria       Precio\n");
    printf("--- -------------------- --------------- ----------\n");
    
    while (fread(&p, sizeof(Platillo), 1, archivo))
	{
        printf("%-3d %-20s %-15s $%-8.2f\n", p.id, p.nombre, p.categoria, p.precio);
        hayPlatillos = 1;
    }
    
    if (!hayPlatillos)
        printf("No hay platillos registrados.\n");
    
    fclose(archivo);
}
