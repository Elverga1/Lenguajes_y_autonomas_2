
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 256

// Variables que vamos a ocupar para llevar el control
int total_tokens = 0;
int total_errores = 0;

// Aqui verificamos si tenemos una palabra reservada
int es_palabra_reservada(char *token) {

    char *reservadas[] = {
        "if", "else", "for", "while",
        "do", "switch", "case", "break",
        "continue", "return", "default",
        "goto", "sizeof", "struct",
        "union", "enum", "typedef",
        "const", "static", "extern",
        "auto", "register", "volatile",
        "signed", "unsigned", "inline",
        "restrict", "_Alignas", "_Alignof",
        "_Atomic", "_Generic", "_Noreturn",
        "_Static_assert", "_Thread_local",
        "_Complex", "_Imaginary"
    };

    int cantidad = sizeof(reservadas) /
                   sizeof(reservadas[0]);

    for (int i = 0; i < cantidad; i++) {
        if (strcmp(token, reservadas[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Verificamos los tipos de datos que vamos a ocupar
int es_tipo(char *token) {

    char *tipos[] = {
        "int", "float", "char", "double",
        "void", "long", "short", "_Bool"
    };

    int cantidad = sizeof(tipos) /
                   sizeof(tipos[0]);

    for (int i = 0; i < cantidad; i++) {
        if (strcmp(token, tipos[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Aqui verificamos si el caracter es un digito
int es_digito(char c) {

    int estado = 0;

    if (c >= '0' && c <= '9') {
        estado = 1;
    }

    return estado;
}

// Verificamos si tenemos un operador aritmetico
int es_operador(char c) {

    return c == '+' || c == '-' ||
           c == '*' || c == '/' ||
           c == '%';
}

// Verificamos si tenemos un parentesis
int es_parentesis(char c) {

    return c == '(' || c == ')';
}

// Aqui verificamos si tenemos una asignacion
int es_asignacion(char c) {

    return c == '=';
}

// Verificamos si termina una instruccion
int es_fin_de_instruccion(char c) {

    return c == ';';
}

// En este caso verificamos los delimitadores
int es_delimitador(char c) {

    return c == '{' || c == '}' ||
           c == '[' || c == ']' ||
           c == ',' || c == ':' ||
           c == '.' || c == '?';
}

// Funcion para identificar una variable
int es_variable(char *token) {

    // Una variable no puede comenzar con un numero
    if (!isalpha((unsigned char)token[0]) &&
        token[0] != '_') {
        return 0;
    }

    // Recorremos los caracteres restantes
    for (int i = 1; token[i] != '\0'; i++) {

        if (!isalnum((unsigned char)token[i]) &&
            token[i] != '_') {
            return 0;
        }
    }

    return 1;
}

// Verificamos si todo el token es un numero entero
int token_es_numero(char *token) {

    if (token[0] == '\0') {
        return 0;
    }

    for (int i = 0; token[i] != '\0'; i++) {

        if (!es_digito(token[i])) {
            return 0;
        }
    }

    return 1;
}

// Aqui verificamos si tenemos un numero decimal
int es_decimal(char *token) {

    int puntos = 0;
    int digitos = 0;

    for (int i = 0; token[i] != '\0'; i++) {

        if (token[i] == '.') {
            puntos++;
        }

        else if (es_digito(token[i])) {
            digitos++;
        }

        else {
            return 0;
        }
    }

    return puntos == 1 && digitos > 0;
}

// Verificamos los operadores relacionales
int es_relacional(char *token) {

    return strcmp(token, ">") == 0 ||
           strcmp(token, "<") == 0 ||
           strcmp(token, ">=") == 0 ||
           strcmp(token, "<=") == 0 ||
           strcmp(token, "==") == 0 ||
           strcmp(token, "!=") == 0;
}

// Verificamos los operadores logicos
int es_logico(char *token) {

    return strcmp(token, "&&") == 0 ||
           strcmp(token, "||") == 0 ||
           strcmp(token, "!") == 0;
}

// Verificamos los operadores de asignacion
int es_asignacion_compuesta(char *token) {

    return strcmp(token, "+=") == 0 ||
           strcmp(token, "-=") == 0 ||
           strcmp(token, "*=") == 0 ||
           strcmp(token, "/=") == 0 ||
           strcmp(token, "%=") == 0 ||
           strcmp(token, "&=") == 0 ||
           strcmp(token, "|=") == 0 ||
           strcmp(token, "^=") == 0 ||
           strcmp(token, "<<=") == 0 ||
           strcmp(token, ">>=") == 0;
}

// Aqui verificamos los incrementos y decrementos
int es_incremento(char *token) {

    return strcmp(token, "++") == 0 ||
           strcmp(token, "--") == 0;
}

// Verificamos los operadores a nivel de bits
int es_operador_bits(char *token) {

    return strcmp(token, "&") == 0 ||
           strcmp(token, "|") == 0 ||
           strcmp(token, "^") == 0 ||
           strcmp(token, "~") == 0 ||
           strcmp(token, "<<") == 0 ||
           strcmp(token, ">>") == 0;
}

// Funcion que vamos a ocupar para mostrar los tokens
void print_token(char *token, char *tipo, int linea) {

    printf("%-8d %-25s %s\n", linea, token, tipo);

    total_tokens++;

    // Si tenemos un error aumentamos el contador
    if (strcmp(tipo, "ERROR LEXICO") == 0) {
        total_errores++;
    }
}

// Aqui realizamos la clasificacion de cada token
void clasificar_token(char *token, int linea) {

    int longitud = strlen(token);

    if (es_palabra_reservada(token)) {
        print_token(token, "PALABRA RESERVADA", linea);
    }

    else if (es_tipo(token)) {
        print_token(token, "PALABRA RESERVADA: TIPO", linea);
    }

    else if (token_es_numero(token)) {
        print_token(token, "NUMERO ENTERO", linea);
    }

    else if (es_decimal(token)) {
        print_token(token, "NUMERO DECIMAL", linea);
    }

    else if (es_variable(token)) {
        print_token(token, "IDENTIFICADOR", linea);
    }

    else if (es_relacional(token)) {
        print_token(token, "OPERADOR RELACIONAL", linea);
    }

    else if (es_logico(token)) {
        print_token(token, "OPERADOR LOGICO", linea);
    }

    else if (es_asignacion_compuesta(token)) {
        print_token(token, "ASIGNACION COMPUESTA", linea);
    }

    else if (es_incremento(token)) {
        print_token(token, "INCREMENTO O DECREMENTO", linea);
    }

    else if (es_operador_bits(token)) {
        print_token(token, "OPERADOR DE BITS", linea);
    }

    else if (strcmp(token, "->") == 0) {
        print_token(token, "ACCESO A MIEMBRO", linea);
    }

    else if (longitud == 1 && es_operador(token[0])) {
        print_token(token, "OPERADOR ARITMETICO", linea);
    }

    else if (longitud == 1 && es_asignacion(token[0])) {
        print_token(token, "ASIGNACION", linea);
    }

    else if (longitud == 1 && es_parentesis(token[0])) {
        print_token(token, "PARENTESIS", linea);
    }

    else if (longitud == 1 &&
             es_fin_de_instruccion(token[0])) {
        print_token(token, "FIN DE INSTRUCCION", linea);
    }

    else if (longitud == 1 && es_delimitador(token[0])) {
        print_token(token, "DELIMITADOR", linea);
    }

    else {
        print_token(token, "ERROR LEXICO", linea);
    }
}

// Funcion para regresar un caracter al archivo
void regresar_caracter(int c, FILE *archivo) {

    if (c != EOF) {
        ungetc(c, archivo);
    }
}

// Guardamos el caracter sin exceder el tamaño del token
void guardar_caracter(char *token, int *i,
                      int c, int *excedido) {

    if (*i < MAX - 1) {
        token[(*i)++] = (char)c;
    }

    else {
        *excedido = 1;
    }
}

// Funcion principal para realizar el analisis lexico
void analizar_archivo(FILE *archivo) {

    int c;
    int siguiente;
    int linea = 1;
    int linea_token;
    int i;
    int excedido;

    char token[MAX];

    // Recorremos todo el archivo caracter por caracter
    while ((c = fgetc(archivo)) != EOF) {

        // Si tenemos un salto de linea aumentamos el contador
        if (c == '\n') {
            linea++;
            continue;
        }

        // Los espacios no los vamos a ocupar
        if (isspace(c)) {
            continue;
        }

        linea_token = linea;
        i = 0;
        excedido = 0;

        // Si tenemos una letra o guion bajo
        if (isalpha(c) || c == '_') {

            guardar_caracter(token, &i, c, &excedido);

            // Guardamos los caracteres de la palabra
            while ((c = fgetc(archivo)) != EOF) {

                if (isalnum(c) || c == '_') {
                    guardar_caracter(token, &i, c, &excedido);
                }

                else {
                    regresar_caracter(c, archivo);
                    break;
                }
            }

            token[i] = '\0';

            if (excedido) {
                print_token(token, "ERROR LEXICO", linea_token);
            }

            else {
                clasificar_token(token, linea_token);
            }
        }

        // Si tenemos un numero entero o decimal
        else if (es_digito(c) || c == '.') {

            // Verificamos si el punto pertenece a un numero
            if (c == '.') {

                siguiente = fgetc(archivo);
                regresar_caracter(siguiente, archivo);

                if (siguiente == EOF ||
                    !es_digito(siguiente)) {

                    token[0] = '.';
                    token[1] = '\0';

                    clasificar_token(token, linea_token);
                    continue;
                }
            }

            guardar_caracter(token, &i, c, &excedido);

            while ((c = fgetc(archivo)) != EOF) {

                if (isalnum(c) || c == '.' || c == '_') {
                    guardar_caracter(token, &i, c, &excedido);
                }

                else {
                    regresar_caracter(c, archivo);
                    break;
                }
            }

            token[i] = '\0';

            if (excedido) {
                print_token(token, "ERROR LEXICO", linea_token);
            }

            else {
                clasificar_token(token, linea_token);
            }
        }

        // Aqui verificamos las cadenas y caracteres
        else if (c == '"' || c == '\'') {

            int comilla = c;
            int cerrado = 0;
            int escape = 0;

            guardar_caracter(token, &i, c, &excedido);

            while ((c = fgetc(archivo)) != EOF) {

                if (c == '\n') {
                    linea++;
                    break;
                }

                guardar_caracter(token, &i, c, &excedido);

                // Verificamos los caracteres de escape
                if (escape) {
                    escape = 0;
                }

                else if (c == '\\') {
                    escape = 1;
                }

                else if (c == comilla) {
                    cerrado = 1;
                    break;
                }
            }

            token[i] = '\0';

            if (!cerrado || excedido) {
                print_token(token, "ERROR LEXICO", linea_token);
            }

            else if (comilla == '"') {
                print_token(token, "CADENA DE TEXTO", linea_token);
            }

            else if (i == 2) {
                print_token(token, "ERROR LEXICO", linea_token);
            }

            else {
                print_token(token, "CONSTANTE DE CARACTER", linea_token);
            }
        }

        // Verificamos si tenemos comentarios o una division
        else if (c == '/') {

            siguiente = fgetc(archivo);

            // En este caso tenemos un comentario de una linea
            if (siguiente == '/') {

                while ((c = fgetc(archivo)) != EOF &&
                       c != '\n') {
                }

                print_token("// ...", "COMENTARIO", linea_token);

                if (c == '\n') {
                    linea++;
                }
            }

            // En este caso tenemos un comentario de varias lineas
            else if (siguiente == '*') {

                int anterior = 0;
                int cerrado = 0;

                while ((c = fgetc(archivo)) != EOF) {

                    if (c == '\n') {
                        linea++;
                    }

                    if (anterior == '*' && c == '/') {
                        cerrado = 1;
                        break;
                    }

                    anterior = c;
                }

                if (cerrado) {
                    print_token("/* ... */",
                                "COMENTARIO", linea_token);
                }

                else {
                    print_token("/*",
                                "ERROR LEXICO", linea_token);
                }
            }

            // Verificamos si tenemos una asignacion
            else if (siguiente == '=') {

                clasificar_token("/=", linea_token);
            }

            // Si no es un comentario tenemos una division
            else {

                regresar_caracter(siguiente, archivo);
                clasificar_token("/", linea_token);
            }
        }

        // Aqui verificamos las directivas del preprocesador
        else if (c == '#') {

            guardar_caracter(token, &i, c, &excedido);

            while ((c = fgetc(archivo)) != EOF &&
                   c != '\n') {

                guardar_caracter(token, &i, c, &excedido);
            }

            token[i] = '\0';

            if (excedido) {
                print_token(token, "ERROR LEXICO", linea_token);
            }

            else {
                print_token(token, "DIRECTIVA", linea_token);
            }

            if (c == '\n') {
                linea++;
            }
        }

        // Verificamos los operadores de uno o mas caracteres
        else if (strchr("+-*%=!<>&|^~", c) != NULL &&
                 c != '\0') {

            token[i++] = (char)c;

            siguiente = fgetc(archivo);

            if (siguiente != EOF &&
                (
                    (siguiente == '=' && c != '~') ||
                    (c == '+' && siguiente == '+') ||
                    (c == '-' && siguiente == '-') ||
                    (c == '-' && siguiente == '>') ||
                    (c == '&' && siguiente == '&') ||
                    (c == '|' && siguiente == '|') ||
                    (c == '<' && siguiente == '<') ||
                    (c == '>' && siguiente == '>')
                )) {

                token[i++] = (char)siguiente;

                // Verificamos las asignaciones de desplazamiento
                if ((c == '<' && siguiente == '<') ||
                    (c == '>' && siguiente == '>')) {

                    siguiente = fgetc(archivo);

                    if (siguiente == '=') {
                        token[i++] = '=';
                    }

                    else {
                        regresar_caracter(siguiente, archivo);
                    }
                }
            }

            else {
                regresar_caracter(siguiente, archivo);
            }

            token[i] = '\0';

            clasificar_token(token, linea_token);
        }

        // Verificamos los caracteres restantes
        else {

            if (c == '\0') {
                print_token("\\0", "ERROR LEXICO", linea_token);
                continue;
            }

            token[0] = (char)c;
            token[1] = '\0';

            clasificar_token(token, linea_token);
        }
    }
}

// Funcion principal del programa
int main(int argc, char *argv[]) {

    FILE *archivo;
    char nombre[MAX];

    printf("============================================\n");
    printf("             ANALIZADOR LEXICO\n");
    printf("============================================\n\n");

    // Podemos ingresar el archivo desde la terminal
    if (argc == 2) {

        if (strlen(argv[1]) >= sizeof(nombre)) {
            printf("El nombre del archivo es demasiado largo.\n");
            return 1;
        }

        strcpy(nombre, argv[1]);
    }

    // Si no tenemos el nombre se lo solicitamos al usuario
    else if (argc == 1) {

        printf("Ingresa el nombre del archivo: ");

        if (fgets(nombre, sizeof(nombre), stdin) == NULL) {
            printf("No se ingreso ningun archivo.\n");
            return 1;
        }

        // Quitamos el salto de linea que no ocupamos
        nombre[strcspn(nombre, "\r\n")] = '\0';
    }

    else {
        printf("Uso: %s archivo.txt\n", argv[0]);
        return 1;
    }

    // Abrimos el archivo que vamos a analizar
    archivo = fopen(nombre, "r");

    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }

    printf("\nArchivo: %s\n\n", nombre);

    // Mostramos los encabezados de nuestra tabla
    printf("%-8s %-25s %s\n",
           "LINEA", "TOKEN", "CLASIFICACION");

    printf("------------------------------------------------------------\n");

    // Realizamos todo el analisis del archivo
    analizar_archivo(archivo);

    int error_lectura = ferror(archivo);

    // Cerramos el archivo porque ya no lo ocupamos
    fclose(archivo);

    // Mostramos los resultados que obtuvimos
    printf("------------------------------------------------------------\n");

    printf("\nRESULTADOS DEL ANALISIS\n");
    printf("Total de tokens: %d\n", total_tokens);
    printf("Errores lexicos: %d\n", total_errores);

    if (error_lectura) {
        printf("Ocurrio un error al leer el archivo.\n");
        return 1;
    }

    if (total_errores == 0) {
        printf("Analisis lexico realizado sin errores detectados.\n");
    }

    else {
        printf("Se encontraron errores en el archivo.\n");
    }

    return total_errores > 0 ? 1 : 0;
}
