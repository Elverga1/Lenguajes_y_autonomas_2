#incluide <stdio.h>
#include <ctype.h>

int main() {
    char infija[MAX];
    char postfija[MAX];
    printf("Ingresa una expresion infija: ");
    // Verificamos que el usuario ingrese una expresion
    if (scanf("%99s", infija) != 1) {
        printf("No se ingreso ninguna expresion.\n");
        return 1;
    }
    
    // Antes de realizar la conversion verificamos la expresion
    if (!validar(infija)) {
        printf("La expresion ingresada no es valida.\n");
        return 1;
    }

    convertir(infija, postfija);
    printf("Expresion infija: %s\n", infija);
    printf("Expresion postfija: %s\n", postfija);

    return 0;
}
//Inicio - pila
#define MAX 100
char pila[MAX];
//La pila inicia vacia
int cima = -1;

//Funcion
void apilar(char dato) {
  if (cima < MAX -1) {
    pila[++cima] = dato;
  }
}
char despilar() {
  if (cima == -1) {
    return "\0";
  }
  return pila[cima--];
}
//Se consulta el ultimo elemento sin elimianrlo
char consultar() {
    if (cima == -1) {
        return '\0';
    }

    return pila[cima];
}

// Aqui se define el mas alto de prioridad
int prioridad(char operador) {

    // Primero tenemos las potencias
    if (operador == '^') {
        return 3;
    }

    // Despues las multiplicaciones y divisiones
    if (operador == '*' || operador == '/') {
        return 2;
    }

    // Por ultimo las sumas y restas
    if (operador == '+' || operador == '-') {
        return 1;
    }

    return 0;
}

// Funcion para verificar que la expresion sea correcta
int validar(char expresion[]) {
    int parentesis = 0;
    int operando = 1;
    char c;
    for (int i = 0; expresion[i] != '\0'; i++) {
        c = expresion[i];

        if (isalnum((unsigned char)c)) {
            if (!operando) {
                return 0;
            }

            operando = 0;
        }
        else if (c == '(') {
            if (!operando) {
                return 0;
            }

            parentesis++;
        }
        else if (c == ')') {
            if (parentesis == 0 || operando) {
                return 0;
            }

            parentesis--;
        }
        else if (prioridad(c) > 0) {
            if (operando) {
                return 0;
            }

            operando = 1;
        }
        else {
            return 0;
        }
    }
    return parentesis == 0 && operando == 0;
}

// Funcion que se va a ocupar para realizar la conversion
void convertir(char infija[], char postfija[]) {
    int i, j = 0;
    char c;

    // Inicializamos la pila vacia
    cima = -1;

    // Recorremos toda la expresion ingresada
    for (i = 0; infija[i] != '\0'; i++) {
        c = infija[i];
        if (isalnum((unsigned char)c)) {
            postfija[j++] = c;
        }
        // Si tenemos un parentesis de apertura lo guardamos
        else if (c == '(') {
            apilar(c);
        }
        // Si tenemos un parentesis de cierre
        else if (c == ')') {

            // Sacamos los operadores hasta encontrar la apertura
            while (cima != -1 && consultar() != '(') {
                postfija[j++] = desapilar();
            }

            // Eliminamos el parentesis que ya no ocupamos
            if (cima != -1) {
                desapilar();
            }
        }
        // Verificamos que sea un operador valido
        else if (c == '+' || c == '-' || c == '*' ||
                 c == '/' || c == '^') {

            // Comparamos la prioridad de los operadores
            while (cima != -1 && consultar() != '(' &&
                  (prioridad(consultar()) > prioridad(c) ||
                  (prioridad(consultar()) == prioridad(c)
                   && c != '^'))) {

                // Agregamos el operador a la expresion postfija
                postfija[j++] = desapilar();
            }

            // Guardamos el operador actual en la pila
            apilar(c);
        }
    }
    // Salen los operadores que quedaron en la pila
    while (cima != -1) {
        postfija[j++] = desapilar();
    }
    postfija[j] = '\0';
}

