#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nombre[50];
    int cantidad;
    float costo;
    float precio;
} Producto;

typedef struct {
    char nombre[50];
    int piezas;
    float total;
    float ganancia;
    char fecha[11];
} Venta;

Producto *cargarInventario(int *total, int *capacidad);
void guardarInventario(Producto *inventario, int total);
Producto *agregarProducto(Producto *inventario, int *total, int *capacidad);
void leerCompra(int *cantidad, float *costo);
void mostrarInventario(Producto *inventario, int total);
void buscarProducto(Producto *inventario, int total);
void vender(Producto *inventario, int total);
void obtenerFecha(char *fecha);
void verVentas(char *fecha);


int main() {
    Producto *inventario;
    int total, capacidad, opcion;
    char respuesta;
    char fecha[11];

    // Se carga el inventario guardado en memoria dinamica
    inventario = cargarInventario(&total, &capacidad);
    if (inventario == NULL) {
        printf("No hay memoria suficiente\n");
        return 1;
    }

    obtenerFecha(fecha);
    printf("===== INVENTARIO Y COBRO =====\n");
    printf("Fecha: %s\n", fecha);
    if (total > 0)
        printf("Se cargaron %d productos de inventario.bin\n", total);

    do {
        printf("\n---------- MENU ----------\n");
        printf("1. Agregar producto\n");
        printf("2. Vender\n");
        printf("3. Ver inventario\n");
        printf("4. Buscar producto\n");
        printf("5. Contabilidad de hoy\n");
        printf("6. Contabilidad por fecha\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n');
            opcion = -1;
        }

        switch (opcion) {
            case 1:
                do {
                    inventario = agregarProducto(inventario, &total, &capacidad);
                    printf("\nAgregar otro producto? (s/n): ");
                    scanf(" %c", &respuesta);
                } while (respuesta == 's' || respuesta == 'S');
                guardarInventario(inventario, total);
                break;
            case 2:
                vender(inventario, total);
                guardarInventario(inventario, total);
                break;
            case 3:
                mostrarInventario(inventario, total);
                break;
            case 4:
                buscarProducto(inventario, total);
                break;
            case 5:
                obtenerFecha(fecha);
                verVentas(fecha);
                break;
            case 6:
                printf("\nEscribe la fecha (DD/MM/AAAA): ");
                scanf(" %10s", fecha);
                verVentas(fecha);
                break;
            case 0:
                printf("Hasta luego!\n");
                break;
            default:
                printf("Opcion no valida\n");
        }
    } while (opcion != 0);

    // Se libera la memoria
    free(inventario);
    return 0;
}


// Lee inventario.bin y reserva con malloc la memoria para los productos
Producto *cargarInventario(int *total, int *capacidad) {
    Producto *inventario;
    FILE *archivo;

    *total = 0;
    *capacidad = 5;

    archivo = fopen("inventario.bin", "rb");
    if (archivo != NULL) {
        if (fread(total, sizeof(int), 1, archivo) != 1 || *total < 0)
            *total = 0;
        if (*total > *capacidad)
            *capacidad = *total;
    }

    inventario = (Producto *) malloc(*capacidad * sizeof(Producto));

    if (archivo != NULL) {
        if (inventario != NULL)
            *total = fread(inventario, sizeof(Producto), *total, archivo);
        fclose(archivo);
    }

    return inventario;
}


// Guarda todos los productos en inventario.bin
void guardarInventario(Producto *inventario, int total) {
    FILE *archivo = fopen("inventario.bin", "wb");

    if (archivo == NULL) {
        printf("No se pudo guardar el inventario\n");
        return;
    }

    fwrite(&total, sizeof(int), 1, archivo);
    fwrite(inventario, sizeof(Producto), total, archivo);
    fclose(archivo);
}


// Pide la compra (por caja o por pieza) y regresa las piezas y el costo por pieza
void leerCompra(int *cantidad, float *costo) {
    char respuesta;
    int cajas, piezasPorCaja;
    float precioCaja;

    printf("Lo compraste por caja? (s/n): ");
    scanf(" %c", &respuesta);

    if (respuesta == 's' || respuesta == 'S') {
        printf("Numero de cajas: ");
        scanf("%d", &cajas);
        printf("Piezas por caja: ");
        scanf("%d", &piezasPorCaja);
        printf("Precio de cada caja: $");
        scanf("%f", &precioCaja);

        *cantidad = cajas * piezasPorCaja;
        *costo = precioCaja / piezasPorCaja;
        printf("Total de piezas: %d | Costo por pieza: $%.2f\n", *cantidad, *costo);
    } else {
        printf("Cantidad de piezas: ");
        scanf("%d", cantidad);
        printf("Precio de compra por pieza: $");
        scanf("%f", costo);
    }
}


// Agrega un producto nuevo, o reabastece uno que ya existe
Producto *agregarProducto(Producto *inventario, int *total, int *capacidad) {
    Producto *nuevo;
    Producto *p;
    char nombre[50];
    char respuesta;
    int i, cantidad;
    float costo;

    printf("\nNombre del producto: ");
    scanf(" %49[^\n]", nombre);

    for (i = 0; i < *total; i++) {
        if (strcmp(inventario[i].nombre, nombre) == 0) {
            p = &inventario[i];
            printf("El producto ya existe, se reabastece.\n");

            leerCompra(&cantidad, &costo);
            p->cantidad = p->cantidad + cantidad;
            p->costo = costo;

            printf("Modifica el precio de venta? (s/n): ");
            scanf(" %c", &respuesta);
            if (respuesta == 's' || respuesta == 'S') {
                printf("Nuevo precio de venta por pieza: $");
                scanf("%f", &p->precio);
            }

            printf("Producto reabastecido | Piezas: %d | Venta: $%.2f\n", p->cantidad, p->precio);
            return inventario;
        }
    }

    if (*total == *capacidad) {
        nuevo = (Producto *) realloc(inventario, *capacidad * 2 * sizeof(Producto));
        if (nuevo == NULL) {
            printf("No hay memoria para mas productos\n");
            return inventario;
        }
        inventario = nuevo;
        *capacidad = *capacidad * 2;
    }

    p = &inventario[*total];
    strcpy(p->nombre, nombre);

    leerCompra(&p->cantidad, &p->costo);

    printf("Precio de venta por pieza: $");
    scanf("%f", &p->precio);

    (*total)++;
    printf("Producto agregado\n");
    return inventario;
}


// Muestra todos los productos
void mostrarInventario(Producto *inventario, int total) {
    int i;
    Producto *p;

    if (total == 0) {
        printf("\nNo hay productos registrados\n");
        return;
    }

    printf("\n");
    for (i = 0; i < total; i++) {
        p = inventario + i;
        printf("%d. %s | Piezas: %d | Compra: $%.2f | Venta: $%.2f\n",
               i + 1, p->nombre, p->cantidad, p->costo, p->precio);
    }
}


// Busca productos que tengan el texto escrito en su nombre
void buscarProducto(Producto *inventario, int total) {
    char texto[50];
    int i, encontrados = 0;
    Producto *p;

    printf("\nQue producto buscas?: ");
    scanf(" %49[^\n]", texto);

    for (i = 0; i < total; i++) {
        p = inventario + i;
        if (strstr(p->nombre, texto) != NULL) {
            printf("%d. %s | Piezas: %d | Venta: $%.2f\n",
                   i + 1, p->nombre, p->cantidad, p->precio);
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("No se encontro \"%s\"\n", texto);
}


// Cobra una venta, da el cambio, descuenta las piezas y guarda la venta con su fecha en ventas.bin
void vender(Producto *inventario, int total) {
    int numero, piezas;
    float pago;
    Producto *p;
    Venta venta;
    FILE *archivo;

    mostrarInventario(inventario, total);
    if (total == 0)
        return;

    printf("\nNumero del producto: ");
    scanf("%d", &numero);
    if (numero < 1 || numero > total) {
        printf("Producto no valido\n");
        return;
    }

    p = &inventario[numero - 1];

    printf("Cuantas piezas?: ");
    scanf("%d", &piezas);
    if (piezas < 1 || piezas > p->cantidad) {
        printf("Cantidad no valida, hay %d piezas\n", p->cantidad);
        return;
    }

    venta.piezas = piezas;
    venta.total = piezas * p->precio;
    venta.ganancia = piezas * (p->precio - p->costo);
    strcpy(venta.nombre, p->nombre);
    obtenerFecha(venta.fecha);

    printf("Total a pagar: $%.2f\n", venta.total);
    printf("Con cuanto paga?: $");
    scanf("%f", &pago);
    if (pago < venta.total) {
        printf("No alcanza, venta cancelada\n");
        return;
    }

    printf("Cambio: $%.2f\n", pago - venta.total);
    printf("Ganancia de esta venta: $%.2f\n", venta.ganancia);
    printf("Fecha: %s\n", venta.fecha);

    p->cantidad = p->cantidad - piezas;

    archivo = fopen("ventas.bin", "ab");
    if (archivo != NULL) {
        fwrite(&venta, sizeof(Venta), 1, archivo);
        fclose(archivo);
    }
}


// Escribe la fecha de hoy en el texto con formato DD/MM/AAAA
void obtenerFecha(char *fecha) {
    time_t ahora = time(NULL);
    struct tm *hoy = localtime(&ahora);
    int dia, mes, anio;

    dia = hoy->tm_mday;
    mes = hoy->tm_mon + 1;
    anio = hoy->tm_year + 1900;

    sprintf(fecha, "%02d/%02d/%04d", dia, mes, anio);
}


// Lee ventas.bin y muestra solo las ventas de la fecha pedida con sus totales
void verVentas(char *fecha) {
    Venta venta;
    FILE *archivo;
    int numero = 0, piezas = 0;
    float totalVendido = 0, totalGanancia = 0;

    printf("\n===== Contabilidad del %s =====\n", fecha);

    archivo = fopen("ventas.bin", "rb");
    if (archivo != NULL) {
        while (fread(&venta, sizeof(Venta), 1, archivo) == 1) {
            // strncmp compara los 10 caracteres de la fecha DD/MM/AAAA
            if (strncmp(venta.fecha, fecha, 10) == 0) {
                numero++;
                printf("%d. %s | Piezas: %d | Cobrado: $%.2f | Ganancia: $%.2f\n",
                       numero, venta.nombre, venta.piezas, venta.total, venta.ganancia);
                piezas = piezas + venta.piezas;
                totalVendido = totalVendido + venta.total;
                totalGanancia = totalGanancia + venta.ganancia;
            }
        }
        fclose(archivo);
    }

    if (numero == 0) {
        printf("No hay ventas registradas en esa fecha\n");
        return;
    }

    printf("\nVentas realizadas: %d\n", numero);
    printf("Piezas vendidas: %d\n", piezas);
    printf("Total vendido: $%.2f\n", totalVendido);
    printf("Ganancia total: $%.2f\n", totalGanancia);
}
