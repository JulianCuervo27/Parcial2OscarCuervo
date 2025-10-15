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

// Buscar por ID
Producto* buscarProducto(int id) {
    Producto *temp = inicio;
    while (temp != NULL) {
        if (temp->id == id)
            return temp;
        temp = temp->siguiente;
    }
    return NULL;
}

// Actualizar stock
void actualizarStock(int id, int nuevoStock) {
    Producto *p = buscarProducto(id);
    if (p != NULL) {
        p->stock = nuevoStock;
        printf("\n✅ Stock actualizado correctamente.\n");
    } else {
        printf("\n❌ Producto no encontrado.\n");
    }
}

// Eliminar producto
void eliminarProducto(int id) {
    Producto *temp = inicio, *anterior = NULL;
    while (temp != NULL && temp->id != id) {
        anterior = temp;
        temp = temp->siguiente;
    }
    if (temp == NULL) {
        printf("\n❌ Producto no encontrado.\n");
        return;
    }
    if (anterior == NULL) { // era el primero
        inicio = temp->siguiente;
    } else {
        anterior->siguiente = temp->siguiente;
    }
    free(temp);
    printf("\n✅ Producto eliminado correctamente.\n");
}

// Listar inventario
void listarInventario() {
    if (inicio == NULL) {
        printf("\n📦 Inventario vacío.\n");
        return;
    }
    printf("\n📋 INVENTARIO:\n");
    Producto *temp = inicio;
    while (temp != NULL) {
        printf("ID: %d | Nombre: %s | Stock: %d | Precio: %.2f\n", temp->id, temp->nombre, temp->stock, temp->precio);
        temp = temp->siguiente;
    }
}

// Validar número entero
int leerEntero(const char *mensaje) {
    int valor;
    printf("%s", mensaje);
    while (scanf("%d", &valor) != 1) {
        while(getchar()!='\n'); // limpiar buffer
        printf("⚠️ Entrada inválida. Intenta de nuevo: ");
    }
    return valor;
}

// Validar número flotante
float leerFlotante(const char *mensaje) {
    float valor;
    printf("%s", mensaje);
    while (scanf("%f", &valor) != 1) {
        while(getchar()!='\n');
        printf("⚠️ Entrada inválida. Intenta de nuevo: ");
    }
    return valor;
}
// Menú
void menu() {
    int opcion;
    do {
        printf("\n========================\n");
        printf("   🏪 MENU INVENTARIO   \n");
        printf("========================\n");
        printf("1. Insertar producto al inicio\n");
        printf("2. Insertar producto al final\n");
        printf("3. Buscar producto por ID\n");
        printf("4. Actualizar stock por ID\n");
        printf("5. Eliminar producto por ID\n");
        printf("6. Listar inventario\n");
        printf("0. Salir\n");
        opcion = leerEntero("Selecciona una opción: ");

        int id, stock;
        float precio;
        char nombre[50];
        Producto *p;

        switch (opcion) {
            case 1:
                id = leerEntero("ID: ");
                printf("Nombre: ");
                scanf(" %[^\n]", nombre);
                stock = leerEntero("Stock: ");
                precio = leerFlotante("Precio: ");
                insertarInicio(id, nombre, stock, precio);
                break;

            case 2:
                id = leerEntero("ID: ");
                printf("Nombre: ");
                scanf(" %[^\n]", nombre);
                stock = leerEntero("Stock: ");
                precio = leerFlotante("Precio: ");
                insertarFinal(id, nombre, stock, precio);
                break;

            case 3:
                id = leerEntero("ID a buscar: ");
                p = buscarProducto(id);
                if (p != NULL) {
                    printf("\n✅ Producto encontrado:\n");
                    printf("ID: %d | Nombre: %s | Stock: %d | Precio: %.2f\n", p->id, p->nombre, p->stock, p->precio);
                } else {
                    printf("\n❌ No se encontró el producto.\n");
                }
                break;

            case 4:
                id = leerEntero("ID a actualizar: ");
                stock = leerEntero("Nuevo stock: ");
                actualizarStock(id, stock);
                break;

            case 5:
                id = leerEntero("ID a eliminar: ");
                eliminarProducto(id);
                break;

            case 6:
                listarInventario();
                break;

            case 0:
                printf("\n👋 Saliendo del programa...\n");
                break;

            default:
                printf("\n⚠️ Opción no válida.\n");
        }
    } while (opcion != 0);
}

int main() {
    menu();
    return 0;
}
