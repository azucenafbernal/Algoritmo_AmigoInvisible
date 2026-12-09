#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PERSONAS 256
#define MAX_NOMBRE   128
#define MAX_LINEA    512

typedef struct {
    char nombre[MAX_NOMBRE];
    int  pareja;            /* indice de la pareja, o -1 si no tiene */
} Persona;

static Persona personas[MAX_PERSONAS];
static int     n = 0;
static int     receptor[MAX_PERSONAS];  /* receptor[i] = a quien regala i */
static int     usado[MAX_PERSONAS];     /* usado[j] = 1 si j ya recibe regalo */

/* Quita espacios, saltos de linea y \r al principio y al final */
static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *fin = s + strlen(s);
    while (fin > s && isspace((unsigned char)*(fin - 1))) fin--;
    *fin = '\0';
    return s;
}

static int anadir_persona(const char *nombre) {
    if (n >= MAX_PERSONAS) {
        fprintf(stderr, "Error: demasiadas personas (max %d).\n", MAX_PERSONAS);
        exit(1);
    }
    strncpy(personas[n].nombre, nombre, MAX_NOMBRE - 1);
    personas[n].nombre[MAX_NOMBRE - 1] = '\0';
    personas[n].pareja = -1;
    return n++;
}

static void leer_participantes(const char *ruta) {
    FILE *f = fopen(ruta, "r");
    if (!f) {
        perror("No se pudo abrir el archivo de participantes");
        exit(1);
    }

    char linea[MAX_LINEA];
    int primera = 1;
    while (fgets(linea, sizeof linea, f)) {
        char *p = linea;

        /* Saltar BOM UTF-8 si existe */
        if (primera && (unsigned char)p[0] == 0xEF &&
            (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF)
            p += 3;
        primera = 0;

        p = trim(p);
        if (*p == '\0') continue;

        char *sep = strstr(p, "&&");
        if (sep) {
            *sep = '\0';
            char *a = trim(p);
            char *b = trim(sep + 2);
            if (*a == '\0' || *b == '\0') {
                fprintf(stderr, "Linea de pareja mal formada, se ignora.\n");
                continue;
            }
            int ia = anadir_persona(a);
            int ib = anadir_persona(b);
            personas[ia].pareja = ib;
            personas[ib].pareja = ia;
        } else {
            anadir_persona(p);
        }
    }
    fclose(f);
}

static int permitido(int dador, int candidato) {
    if (dador == candidato)               return 0;  /* a si mismo */
    if (personas[dador].pareja == candidato) return 0;  /* a su pareja */
    if (usado[candidato])                 return 0;  /* ya tiene quien le regale */
    return 1;
}

/* Backtracking con candidatos en orden aleatorio.
   Garantiza encontrar solucion si existe alguna. */
static int asignar(int dador) {
    if (dador == n) return 1;

    int orden[MAX_PERSONAS];
    for (int i = 0; i < n; i++) orden[i] = i;
    for (int i = n - 1; i > 0; i--) {           /* Fisher-Yates */
        int j = rand() % (i + 1);
        int t = orden[i]; orden[i] = orden[j]; orden[j] = t;
    }

    for (int k = 0; k < n; k++) {
        int c = orden[k];
        if (!permitido(dador, c)) continue;
        receptor[dador] = c;
        usado[c] = 1;
        if (asignar(dador + 1)) return 1;
        usado[c] = 0;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    const char *entrada = (argc > 1) ? argv[1] : "participantes.txt";
    const char *salida  = "AmigoInvisible.txt";

    srand((unsigned)time(NULL));
    leer_participantes(entrada);

    if (n < 2) {
        fprintf(stderr, "Hacen falta al menos 2 personas.\n");
        return 1;
    }

    memset(usado, 0, sizeof usado);
    if (!asignar(0)) {
        fprintf(stderr, "No existe ninguna asignacion valida con estas restricciones.\n");
        return 1;
    }

    FILE *out = fopen(salida, "w");
    if (!out) {
        perror("No se pudo crear el archivo de salida");
        return 1;
    }
    for (int i = 0; i < n; i++)
        fprintf(out, "%s tiene que regalar a %s\n",
                personas[i].nombre, personas[receptor[i]].nombre);
    fclose(out);

    printf("Sorteo realizado con %d personas. Resultado en %s\n", n, salida);
    return 0;
}