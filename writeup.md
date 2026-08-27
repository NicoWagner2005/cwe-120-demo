# Demo de Vulnerabilidad: CWE-120 (Buffer Overflow)

Esta demo acompaña la presentación sobre Desarrollo Seguro de Software, ilustrando empíricamente cómo una mala gestión de la memoria puede conducir a una escalada de privilegios.

## Preparación

Simplemente compila el binario usando `make`. Esto compilará el código deshabilitando las protecciones modernas (`-fno-stack-protector`, `-O0`, etc.) para que podamos observar el comportamiento natural del desbordamiento en memoria.

```bash
make
```

## Ejecución (Vulnerable)

1. Ejecuta el programa con un password correcto o incorrecto pero corto:
   ```bash
   ./demo 12345
   ```
   Observa que el acceso es denegado.

2. Ejecuta el programa introduciendo una cadena más larga que exceda la capacidad del buffer de 8 bytes (por ejemplo, `12345PWND` que tiene 9 caracteres más el nulo).
   ```bash
   ./demo 12345PWND
   ```
   Observa que la letra 'D' (o el byte de término nulo) sobrescribe la variable adyacente `is_admin`, alterando su valor de `0` a uno distinto de cero, y en consecuencia saltándose la validación. ¡Acceso concedido!

## Mitigación (Rama `corregido`)

Para ver la versión corregida:

1. Cambia a la rama corregida:
   ```bash
   git checkout corregido
   ```
2. Compila el binario de nuevo (las protecciones son estándar ahora y la copia es segura):
   ```bash
   make clean
   make
   ```
3. Intenta el mismo ataque:
   ```bash
   ./demo 12345PWND
   ```
   Observarás que el buffer se trunca, el valor de `is_admin` se mantiene intacto y el acceso sigue denegado.
