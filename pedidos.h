#ifndef PEDIDOS_H
#define PEDIDOS_H

#include "models.h"

int generarIdPedido();
void registrarPedido();
struct Platillo* buscarPlatilloPorId(int id);
void guardarPedido(struct Pedido *pedido);

#endif
