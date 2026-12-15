#incluide <stdio.h>
int main() {
  printf("Conversor de fija a postfija");
  return 0:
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
