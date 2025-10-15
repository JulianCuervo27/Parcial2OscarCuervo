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
// Crear nuevo producto
Producto* crearProducto(int id, const char nombre[], int stock, float precio) {
    Producto *nuevo = (Producto*)malloc(sizeof(Producto));
    nuevo->id = id;
    strcpy(nuevo->nombre, nombre);
    nuevo->stock = stock;
    nuevo->precio = precio;
    nuevo->siguiente = NULL;
    return nuevo;
}

// Insertar al inicio
void insertarInicio(int id, const char nombre[], int stock, float precio) {
    Producto *nuevo = crearProducto(id, nombre, stock, precio);
    nuevo->siguiente = inicio;
    inicio = nuevo;
    printf("\n✅ Producto insertado al inicio.\n");
}

// Insertar al final
void insertarFinal(int id, const char nombre[], int stock, float precio) {
    Producto *nuevo = crearProducto(id, nombre, stock, precio);
    if (inicio == NULL) {
        inicio = nuevo;
    } else {
        Producto *temp = inicio;
        while (temp->siguiente != NULL) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevo;
    }
    printf("\n✅ Producto insertado al final.\n");
}
