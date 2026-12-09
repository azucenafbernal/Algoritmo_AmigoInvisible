# Amigo Invisible

Programa en C que realiza un sorteo de amigo invisible a partir de un listado de personas, respetando una restricción: **las parejas no pueden regalarse entre sí**.

## Características

- Lee los participantes desde un archivo de texto.
- Permite indicar parejas con el separador `&&`.
- Nadie se regala a sí mismo ni a su pareja.
- Cada persona regala a exactamente una persona y recibe de exactamente una.
- El resultado cambia en cada ejecución (orden aleatorio).
- Si existe alguna asignación válida, el programa la encuentra siempre.
- Genera un archivo `AmigoInvisible.txt` con el resultado.

## Estructura del repositorio

```
.
├── amigo_invisible.c      # Código fuente
├── participantes.txt      # Listado de participantes (entrada)
├── AmigoInvisible.txt     # Resultado del sorteo (se genera al ejecutar)
├── .gitignore
├── LICENSE
└── README.md
```

## Formato del archivo de entrada

Una línea por persona o por pareja. Dos nombres separados por `&&` indican que son pareja:

```
Nombre1 && Nombre2
Nombre3
Nombre4 && Nombre5
```

Reglas de lectura:

- Las líneas vacías se ignoran.
- Los espacios sobrantes al principio y al final de cada nombre se eliminan.
- Se admiten saltos de línea de Windows (`\r\n`) y archivos con BOM UTF-8.
- Una línea con `&&` pero con algún nombre vacío se descarta con un aviso.

## Formato del archivo de salida

`AmigoInvisible.txt` contiene una línea por participante:

```
Nombre1 tiene que regalar a Nombre3
Nombre2 tiene que regalar a Nombre5
Nombre3 tiene que regalar a Nombre4
...
```

## Compilación y uso

Requiere un compilador de C (por ejemplo, GCC).

```
gcc -o amigo_invisible amigo_invisible.c
./amigo_invisible                    # usa participantes.txt
./amigo_invisible otro_listado.txt   # usa otro archivo de entrada
```

Al terminar, el programa muestra por pantalla cuántas personas han participado y dónde está el resultado.

## Descripción del algoritmo

### 1. Lectura y modelado

Cada persona se guarda en una estructura con su nombre y el índice de su pareja (o `-1` si no tiene). Cuando una línea contiene `&&`, se crean las dos personas y se enlazan mutuamente como pareja.

### 2. Condiciones de asignación

Para que `dador` pueda regalar a `candidato` deben cumplirse tres condiciones:

1. `candidato` no es el propio `dador`.
2. `candidato` no es la pareja de `dador`.
3. `candidato` no tiene ya a alguien que le regale (cada persona recibe un único regalo).

### 3. Búsqueda con backtracking

Se recorren los dadores en orden (de 0 a n-1). Para cada uno:

1. Se genera una lista de candidatos en **orden aleatorio** (mezcla de Fisher-Yates).
2. Se prueba el primer candidato que cumpla las condiciones y se avanza al siguiente dador.
3. Si más adelante un dador se queda sin candidatos válidos, se **retrocede**: se deshace la última asignación y se prueba con otro candidato.

Esto garantiza que, si existe al menos una solución, el algoritmo la encuentra. Si se agotan todas las posibilidades sin éxito, se informa de que no hay asignación válida.

### 4. Aleatoriedad

El generador de números aleatorios se inicializa con la hora actual (`srand(time(NULL))`), por lo que cada ejecución produce un sorteo distinto.

## Casos en los que no hay solución

El programa termina con un mensaje de error cuando no es posible sortear. Por ejemplo:

- Hay menos de 2 participantes.
- Los únicos participantes son una pareja (2 personas que no pueden regalarse entre sí).

## Límites

| Constante      | Valor | Significado                          |
|----------------|-------|--------------------------------------|
| `MAX_PERSONAS` | 256   | Máximo de participantes              |
| `MAX_NOMBRE`   | 128   | Longitud máxima de un nombre         |
| `MAX_LINEA`    | 512   | Longitud máxima de una línea leída   |

Se pueden modificar al principio de `amigo_invisible.c`.

## Complejidad

En el peor caso el backtracking es exponencial, pero con restricciones tan suaves (solo se excluye a uno mismo y a la pareja) casi nunca necesita retroceder, así que en la práctica el sorteo es instantáneo incluso con cientos de personas.

## Privacidad

El archivo de salida muestra todas las asignaciones, por lo que quien lo abra conoce el sorteo completo. Si se quiere mantener el secreto, conviene que solo lo abra quien organiza el sorteo y comunicar a cada participante únicamente su asignación.