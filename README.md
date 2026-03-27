# Lab 007 ConditionVariables

Simulación de sincronización de hilos usando **mutex** y **condition variables** en C. Estudiantes (threads) cruzan un puente unidireccional con capacidad máxima de 4 personas.

## Reglas del puente
- Máximo **4 estudiantes** al mismo tiempo
- Solo **una dirección** a la vez (Right o Left)
- Cada estudiante tarda entre **1 y 3 segundos** en cruzar
- Cada estudiante llega en un momento aleatorio (**0 a 5 segundos**)

## Archivos

| Archivo | Descripción |
|---|---|
| `main.c` | Crea los 10 threads y llama las estadísticas al final |
| `condition.h` | Definiciones, structs y prototipos |
| `condition.c` | Lógica del puente: `initBridge`, `accessBridge`, `exitBridge`, `printStats` |
| `Makefile` | Compilación |

## Compilar y correr

```bash
make
./a
```

## Ejemplo de ejecución

```
Inge 01 arrives wanting to go Right
Inge 01 crosses to the Right (on bridge: 1)
Inge 05 arrives wanting to go Left
Inge 05 must WAIT (bridge dir: Right, on bridge: 1)
Inge 03 arrives wanting to go Right
Inge 03 crosses to the Right (on bridge: 2)
Inge 01 exits bridge (on bridge: 1)
Inge 04 arrives wanting to go Right
Inge 04 crosses to the Right (on bridge: 2)
Inge 03 exits bridge (on bridge: 1)
Inge 07 arrives wanting to go Left
Inge 07 must WAIT (bridge dir: Right, on bridge: 1)
Inge 02 arrives wanting to go Right
Inge 02 crosses to the Right (on bridge: 2)
Inge 08 arrives wanting to go Left
Inge 08 must WAIT (bridge dir: Right, on bridge: 2)
Inge 10 arrives wanting to go Left
Inge 10 must WAIT (bridge dir: Right, on bridge: 2)
Inge 04 exits bridge (on bridge: 1)
Inge 06 arrives wanting to go Left
Inge 06 must WAIT (bridge dir: Right, on bridge: 1)
Inge 09 arrives wanting to go Left
Inge 09 must WAIT (bridge dir: Right, on bridge: 1)
Inge 02 exits bridge (on bridge: 0)
Inge 09 crosses to the Left (on bridge: 1)
Inge 08 crosses to the Left (on bridge: 2)
Inge 05 crosses to the Left (on bridge: 3)
Inge 10 crosses to the Left (on bridge: 4)
Inge 06 must WAIT (bridge dir: Left, on bridge: 4)
Inge 07 must WAIT (bridge dir: Left, on bridge: 4)
Inge 08 exits bridge (on bridge: 3)
Inge 06 crosses to the Left (on bridge: 4)
Inge 09 exits bridge (on bridge: 3)
Inge 07 crosses to the Left (on bridge: 4)
Inge 06 exits bridge (on bridge: 3)
Inge 10 exits bridge (on bridge: 2)
Inge 05 exits bridge (on bridge: 1)
Inge 07 exits bridge (on bridge: 0)

Estudiantes que esperaron: 10
Tiempo promedio de espera: 1.9 segundos
```

## Sincronización

- **`pthread_mutex_t lock`** — protege el acceso a la estructura del puente
- **`pthread_cond_t canCross[2]`** — Espera por dirección (`[0]`=Right, `[1]`=Left)
- Un estudiante espera si el puente va en dirección contraria **o** está lleno
- Al salir el último estudiante se hace `broadcast` para despertar a ambas direcciones