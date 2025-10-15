#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Producto {
    int id;
    char nombre[50];
    int stock;
    float precio;
    struct Producto *siguiente;
} Producto;

Producto *inicio = NULL;