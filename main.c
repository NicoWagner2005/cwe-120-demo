#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct AuthData {
    char buffer[8];
    int is_admin;
};

int main(int argc, char *argv[]) {
    struct AuthData auth_data;

    if (argc < 2) {
        printf("Uso: %s <password>\n", argv[0]);
        return 1;
    }

    auth_data.is_admin = 0;

    // Vulnerabilidad: strcpy no comprueba la longitud del input antes de copiarlo.
    // Esto permite sobreescribir la memoria adyacente (is_admin).
    strcpy(auth_data.buffer, argv[1]);

    printf("Contenido del buffer: %s\n", auth_data.buffer);
    printf("Valor de is_admin: %d\n", auth_data.is_admin);

    if (auth_data.is_admin != 0) {
        printf("¡Acceso concedido! Bienvenido administrador.\n");
        printf("Iniciando shell...\n");
        system("/bin/sh");
    } else {
        printf("Acceso denegado.\n");
    }

    return 0;
}
