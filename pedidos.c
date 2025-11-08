#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pedidos.h"
#include "models.h"

int generarIdPedido()
{
    FILE *archivo = fopen("pedidos.dat", "rb");
    if (!archivo)
        return 1;
    
    Pedido p;
    int max_id = 0;
    
    while (fread(&p, sizeof(struct Pedido), 1, archivo))
	{
        if (p.id_pedido > max_id)
            max_id = p.id_pedido;
    }
    
    fclose(archivo);
    return max_id + 1;
}

struct Platillo* buscarPlatilloPorId(int id) 
{
    FILE *archivo = fopen("platillos.dat", "rb");
    if (!archivo)
        return NULL;
    
    static struct Platillo platillo; 
    int encontrado = 0;
    
    while (fread(&platillo, sizeof(struct Platillo), 1, archivo))
	{
        if (platillo.id == id)
		{
            encontrado = 1;
            break;
        }
    }
    
    fclose(archivo);
        
    if (encontrado) 
    		return &platillo;
	else 
    	return NULL;
}

void guardarPedido(struct Pedido *pedido) 
{
    FILE *archivo = fopen("pedidos.dat", "ab");
    if (!archivo)
	{
        printf("Error: No se pudo abrir el archivo de pedidos.\n");
        return;
    }
    
    fwrite(pedido, sizeof(struct Pedido), 1, archivo);
    fclose(archivo);
}

void registrarPedido() 
{
    Pedido nuevoPedido;
    int i, id_platillo, num_platillos;
    
    nuevoPedido.id_pedido = generarIdPedido();
    
    printf("\nIngrese nombre del cliente: ");
    fgets(nuevoPedido.cliente, 50, stdin);
    nuevoPedido.cliente[strcspn(nuevoPedido.cliente, "\n")] = 0;
    
    obtenerFechaActual(nuevoPedido.fecha);
    obtenerHoraActual(nuevoPedido.hora);
    
    printf("Cuantos platillos desea agregar: ");
    scanf("%d", &num_platillos);
    while (getchar() != '\n');
    
    if (num_platillos <= 0)
	{
        printf("Error: Debe agregar al menos un platillo.\n");
        return;
    }
    
    nuevoPedido.platillos = (struct Platillo*)malloc(num_platillos * sizeof(struct Platillo));
    if (!nuevoPedido.platillos)
	{
        printf("Error: No se pudo asignar memoria para los platillos.\n");
        return;
    }
    
    nuevoPedido.total = 0;
    
    for (i = 0; i < num_platillos; i++) 
	{
        printf("Platillo %d -> ID: ", i + 1);
        scanf("%d", &id_platillo);
        while (getchar() != '\n');
        
        struct Platillo *platilloEncontrado = buscarPlatilloPorId(id_platillo);
        
        if (platilloEncontrado != NULL)
		{
            nuevoPedido.platillos[i] = *platilloEncontrado;
            nuevoPedido.total += platilloEncontrado->precio;
        } else 
		{
            printf("Error: El platillo con ID %d no existe.\n", id_platillo);
            i--;
        }
    }
    
    printf("Total del pedido: $%.2f\n", nuevoPedido.total);
    
    guardarPedido(&nuevoPedido);
    printf("Pedido guardado correctamente.\n");
    
    if (nuevoPedido.platillos != NULL)
	{
    	free(nuevoPedido.platillos);
    	nuevoPedido.platillos = NULL;
	}
}
