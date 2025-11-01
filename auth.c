#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "models.h"

void usuarioDefault()
{
    FILE *f = fopen("usuarios.dat", "rb");
    if (f == NULL)
    {
        f = fopen("usuarios.dat", "wb");
        User admin = {1, "admin", "1234"};
        fwrite(&admin, sizeof(User), 1, f);
        fclose(f);
        printf("Usuario por defecto creado: admin / 1234\n\n");
    }
    else
        fclose(f);
}

int verificarUsuario(const char *username, const char *password)
{
	FILE *f = fopen("usuarios.dat", "rb");
	
    if (f == NULL)
    {
        printf("Error: no se puede abrir el archivo de usuarios.\n");
        return 0;
    }
    
    User user;
    while (fread(&user, sizeof(User), 1, f) == 1)
    {
        if (strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0)
        {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int inicioSesion()
{
    usuarioDefault();

    char username[32];
    char password[32];
    int intentos = 3;

    while (intentos > 0)
    {
        printf("=== INICIO DE SESION ===\n");
        
        printf("Usuario: ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = 0;

        printf("Contraseña: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = 0;

        if (verificarUsuario(username, password))
        {
            printf("\nAcceso concedido. ¡Bienvenido, %s!\n\n", username);
            return 1;
        }
        else
        {
            intentos--;
            printf("\nError: usuario o contraseña incorrectos.\n");
            if (intentos > 0)
                printf("Intentos restantes: %d\n\n", intentos);
        }
    }

    printf("\nDemasiados intentos fallidos. Saliendo del sistema...\n");
    return 0;
}
