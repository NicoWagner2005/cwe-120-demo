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

    // Mitigación: Se copia el contenido respetando el límite del buffer
    snprintf(auth_data.buffer, sizeof(auth_data.buffer), "%s", argv[1]);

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
