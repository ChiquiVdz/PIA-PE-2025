#include <stdio.h>
#include "models.h"
#include "utils.c"
#include "utils.h"
#include "auth.c"
#include "auth.h"
#include "menu.c"
#include "menu.h"
#include "pedidos.h"
#include "pedidos.c"

main()
{
	int opcion = 0;
	
	if (inicioSesion())
	{
		do
		{
			opcion = menu();
			switch(opcion)
			{
				case 1:
					gestionarMenu();
					break;
				case 2:
					registrarPedido();
					break;
			}				
		}while(opcion != 6);
	}
}
