#include <stdio.h>
#include "utils.c"
#include "utils.h"
#include "auth.c"
#include "auth.h"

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
					printf("opcion 1");
					break;
			}				
		}while(opcion != 6);
	}
}
