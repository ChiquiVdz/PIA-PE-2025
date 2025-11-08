#ifndef MODELS_H
#define MODELS_H

typedef struct 
{
	char username[32];
	char password[32];
} User;

typedef struct Platillo
{
    int id;
    char nombre[50];
    char categoria[50];
    float precio;
} Platillo;

typedef struct Pedido
{
    int id_pedido;
    char cliente[50];
    char fecha[11];
    char hora[6];
    struct Platillo *platillos;
    float total;
}Pedido;

#endif
