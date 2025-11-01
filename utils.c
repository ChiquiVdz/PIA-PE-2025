#include <stdio.h>
#include "utils.h"

int menu()
{
	int opcion;
	printf("=== SISTEMA DE GESTION DE RESTAURANTE ===\n");
	printf("1. Gestionar menu del restaurante\n");
	printf("2. Registrar nuevo pedido\n");
	printf("3. Consultar pedidos realizados\n");
	printf("4. Generar reporte de ventas\n");
	printf("5. Analisis avanzado\n");
	printf("6. Salir\n");
	printf("Seleccione una opcion:");
	scanf("%d", &opcion);
	while(getchar()!='\n');
	return opcion;
}
