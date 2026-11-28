#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define MAX_LIBROS 10

typedef struct {
    int id;
    char titulo[101];
    char autor[51];
    int anio;
    char estado[11];
} Libro;

/* Lee una linea completa, admite espacios y valida su longitud. */
void leerTexto(const char mensaje[], char texto[], int max) {
    char linea[1024];
    int c, i, inicio, fin;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            printf("\nFin de la entrada. Programa finalizado.\n");
            exit(0);
        }
        if (strchr(linea, '\n') == NULL && !feof(stdin)) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error: entrada demasiado larga.\n");
            continue;
        }
        linea[strcspn(linea, "\r\n")] = '\0';
        inicio = 0;
        fin = (int)strlen(linea);
        while (inicio < fin && isspace((unsigned char)linea[inicio]))
            inicio++;
        while (fin > inicio && isspace((unsigned char)linea[fin - 1]))
            fin--;
        if (fin - inicio == 0 || fin - inicio > max) {
            printf("Error: ingrese de 1 a %d caracteres.\n", max);
            continue;
        }
        for (i = inicio; i < fin; i++) {
            if (iscntrl((unsigned char)linea[i])) break;
        }
        if (i < fin) {
            printf("Error: no ingrese caracteres de control.\n");
            continue;
        }
        linea[fin] = '\0';
        strcpy(texto, linea + inicio);
        return;
    }
}

/* Rechaza letras, decimales, desbordamientos y valores fuera de rango. */
int leerEntero(const char mensaje[], int minimo, int maximo) {
    char texto[64], *fin;
    long numero;
    while (1) {
        leerTexto(mensaje, texto, 63);
        errno = 0;
        numero = strtol(texto, &fin, 10);
        if (errno == 0 && fin != texto && *fin == '\0' &&
            numero >= minimo && numero <= maximo)
            return (int)numero;
        printf("Error: ingrese un entero entre %d y %d.\n",
               minimo, maximo);
    }
}

/* Devuelve la posicion del ID o -1 si no existe. */
int buscarID(Libro libros[], int cantidad, int id) {
    int i;
    for (i = 0; i < cantidad; i++) {
        if (libros[i].id == id) return i;
    }
    return -1;
}

void mostrarLibro(Libro libro) {
    printf("ID: %d\nTitulo: %s\nAutor: %s\nAnio: %d\nEstado: %s\n",
           libro.id, libro.titulo, libro.autor, libro.anio, libro.estado);
}

int main(void) {
    Libro libros[MAX_LIBROS];
    int cantidad = 0, opc, i, id, pos, tipo, estado, encontrado;
    int anchoTitulo, anchoAutor;
    char titulo[101];

    do {
        printf("\n===== GESTION DE BIBLIOTECA =====\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        opc = leerEntero(">> ", 1, 6);

        if (opc >= 2 && opc <= 5 && cantidad == 0) {
            printf("No hay libros registrados.\n");
            continue;
        }

        switch (opc) {
        case 1:
            if (cantidad == MAX_LIBROS) {
                printf("Error: biblioteca llena (maximo 10 libros).\n");
                break;
            }
            id = leerEntero("ID: ", 1, INT_MAX);
            if (buscarID(libros, cantidad, id) != -1) {
                printf("Error: el ID ya existe.\n");
                break;
            }
            libros[cantidad].id = id;
            leerTexto("Titulo: ", libros[cantidad].titulo, 100);
            leerTexto("Autor: ", libros[cantidad].autor, 50);
            libros[cantidad].anio = leerEntero("Anio: ", 1, 9999);
            estado = leerEntero("Estado (1. Disponible / 2. Prestado): ", 1, 2);
            strcpy(libros[cantidad].estado,
                   estado == 1 ? "Disponible" : "Prestado");
            cantidad++;
            printf("Libro registrado correctamente. Total: %d/10\n", cantidad);
            break;

        case 2:
            /* Ajusta las columnas sin recortar titulos ni autores. */
            anchoTitulo = 6;
            anchoAutor = 5;
            for (i = 0; i < cantidad; i++) {
                if ((int)strlen(libros[i].titulo) > anchoTitulo)
                    anchoTitulo = (int)strlen(libros[i].titulo);
                if ((int)strlen(libros[i].autor) > anchoAutor)
                    anchoAutor = (int)strlen(libros[i].autor);
            }
            printf("\n%-10s | %-*s | %-*s | %-4s | %s\n",
                   "ID", anchoTitulo, "Titulo", anchoAutor, "Autor", "Anio", "Estado");
            for (i = 0; i < cantidad; i++) {
                printf("%-10d | %-*s | %-*s | %-4d | %s\n",
                       libros[i].id, anchoTitulo, libros[i].titulo,
                       anchoAutor, libros[i].autor, libros[i].anio, libros[i].estado);
            }
            printf("Total: %d/10\n", cantidad);
            break;

        case 3:
            tipo = leerEntero("Buscar por (1. ID / 2. Titulo): ", 1, 2);
            if (tipo == 1) {
                id = leerEntero("ID: ", 1, INT_MAX);
                pos = buscarID(libros, cantidad, id);
                if (pos == -1) printf("Libro no encontrado.\n");
                else mostrarLibro(libros[pos]);
            } else {
                leerTexto("Titulo exacto: ", titulo, 100);
                encontrado = 0;
                for (i = 0; i < cantidad; i++) {
                    if (strcmp(libros[i].titulo, titulo) == 0) {
                        mostrarLibro(libros[i]);
                        encontrado = 1;
                    }
                }
                if (!encontrado) printf("Libro no encontrado.\n");
            }
            break;

        case 4:
            id = leerEntero("ID del libro: ", 1, INT_MAX);
            pos = buscarID(libros, cantidad, id);
            if (pos == -1) printf("Libro no encontrado.\n");
            else {
                if (strcmp(libros[pos].estado, "Disponible") == 0)
                    strcpy(libros[pos].estado, "Prestado");
                else strcpy(libros[pos].estado, "Disponible");
                printf("Nuevo estado: %s\n", libros[pos].estado);
            }
            break;

        case 5:
            id = leerEntero("ID del libro: ", 1, INT_MAX);
            pos = buscarID(libros, cantidad, id);
            if (pos == -1) printf("Libro no encontrado.\n");
            else {
                /* Desplaza los registros para ocupar el espacio libre. */
                for (i = pos; i < cantidad - 1; i++)
                    libros[i] = libros[i + 1];
                cantidad--;
                printf("Libro eliminado correctamente. Total: %d/10\n", cantidad);
            }
            break;

        case 6:
            printf("Programa finalizado.\n");
            break;
        }
    } while (opc != 6);
    return 0;
}
