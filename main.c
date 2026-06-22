#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Nodo
{
    char frase[50];
    int hash;
    struct Nodo *siguiente;
} Nodo;

int valorDeCaracter(char c);
int calcularHash(char *frase);

int indiceTabla(int hash);
void inicializar();

void insertar(char *frase);
void buscar(char *frase);

void eliminar(char *frase);
void imprimirHash(char *frase);

void imprimirTabla();
void leerFrase(char *destino);

void liberar();
Nodo *tabla[100];

int main(){
    inicializar();
    int opcion;
    char frase[50];

    do
    {
        printf("Opciones :  \n");
        printf("1. Insertar frase\n");
        printf("2. Buscar frase\n");
        printf("3. Eliminar frase\n");
        printf("4. Mostrar toda la tabla\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            break;
        }
        getchar();

        switch (opcion)
        {
        case 1:
            printf("Frase a insertar: ");
            leerFrase(frase);
            insertar(frase);
            break;
        case 2:
            printf("Frase a buscar: ");
            leerFrase(frase);
            buscar(frase);
            break;
        case 3:
            printf("Frase a eliminar: ");
            leerFrase(frase);
            eliminar(frase);
            break;
        case 4:
            imprimirTabla();
            break;
        case 0:
          
            break;
        default:
            printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    liberar();
    return 0;
}

int valorDeCaracter(char c)
{
    char alfabeto[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.,;:!?-_()[]{}\"'@#$%&*+/=";
    int i;
    for (i = 0; alfabeto[i] != '\0'; i++)
    {
        if (alfabeto[i] == c)
            return i + 1;
    }
    return 0;
}

int calcularHash(char *frase)
{
    int hash = 1, primo = 7;
    int i;
    for (i = 0; frase[i] != '\0'; i++)
    {
        int valor = valorDeCaracter(frase[i]);
        hash = hash * primo + valor;
        hash = hash % 1000007;
    }
    return hash;
}

int indiceTabla(int hash)
{
    return hash % 100;
}

void inicializar()
{
    int i;
    for (i = 0; i < 100; i++)
        tabla[i] = NULL;
}

void insertar(char *frase)
{
    int hash = calcularHash(frase);
    int idx = indiceTabla(hash);

    Nodo *actual = tabla[idx];
    while (actual != NULL)
    {
        if (strcmp(actual->frase, frase) == 0)
        {
            printf("La frase \"%s\" ya existe en la tabla (hash %d).\n", frase, hash);
            return;
        }
        actual = actual->siguiente;
    }

    Nodo *nuevo = (Nodo *)malloc(sizeof(Nodo));
    strcpy(nuevo->frase, frase);
    nuevo->hash = hash;
    nuevo->siguiente = tabla[idx];
    tabla[idx] = nuevo;

    printf("Insertada: \"%s\" | hash=%d | casillero=%d\n", frase, hash, idx);
}

void buscar(char *frase)
{
    int hash = calcularHash(frase);
    int idx = indiceTabla(hash);

    Nodo *actual = tabla[idx];
    while (actual != NULL)
    {
        if (strcmp(actual->frase, frase) == 0)
        {
            printf("El Hash existe y esta en : \"%s\" | hash=%d | casillero=%d\n", frase, hash, idx);
            return;
        }
        actual = actual->siguiente;
    }
    printf("No existe en la tabla");
}

void eliminar(char *frase)
{
    int hash = calcularHash(frase);
    int idx = indiceTabla(hash);

    Nodo *actual = tabla[idx];
    Nodo *anterior = NULL;

    while (actual != NULL)
    {
        if (strcmp(actual->frase, frase) == 0)
        {
            if (anterior == NULL)
                tabla[idx] = actual->siguiente;
            else
                anterior->siguiente = actual->siguiente;

            free(actual);
            printf("Se elimino de la tabla \"%s\" del casillero %d\n", frase, idx);
            return;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    printf("No se pudo eliminar \n");
}

void imprimirHash(char *frase)
{
    int hash = calcularHash(frase);
    printf("Hash de  \"%s\" = %d esta en (casillero %d)\n", frase, hash, indiceTabla(hash));
}

void imprimirTabla()
{
    int i;
    printf("---------------------------- \n");
    for (i = 0; i < 100; i++)
    {
        if (tabla[i] != NULL)
        {
            printf("[%3d]", i);
            Nodo *actual = tabla[i];
            while (actual != NULL)
            {
                printf(" -> \"%s\"(h=%d)", actual->frase, actual->hash);
                actual = actual->siguiente;
            }
            printf("\n");
        }
    }

}

void liberar()
{
    int i;
    for (i = 0; i < 100; i++)
    {
        Nodo *actual = tabla[i];
        while (actual != NULL)
        {
            Nodo *temp = actual;
            actual = actual->siguiente;
            free(temp);
        }
        tabla[i] = NULL;
    }
}

void leerFrase(char *destino)
{
    fgets(destino, 50, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}
