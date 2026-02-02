// ProgramacionParalelaOMP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <omp.h>

#define N 2000
#define chunk 150
#define mostrar 20

void imprimeArreglo(float* d);
int main()
{
	std::cout << "Verificando la ejecución de las directivas OMP!\n";

	# ifdef _OPENMP
		std::cout << "OMP disponible y funcionando" << std::endl;
	# endif

	std::cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N];
    int i;

    // Ciclo (for) inicial para inicializar los datos , se corre normal de manera secuencial
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;          // Llena 'a' con múltiplos de 10
        b[i] = (i + 3) * 3.7;   // Llena 'b' con una operación matemática arbitraria
    }
    int pedazos = chunk;        // Variable para definir el tamaño de los bloques

    
    // --- INICIO DE LA SECCIÓN PARALELA ---
    // #pragma omp parallel for: Indica que el ciclo 'for' siguiente se ejecutará en paralelo usando varios hilos.
    // shared(a, b, c, pedazos): Los arreglos y la variable 'pedazos' son compartidos (todos los hilos ven la misma memoria).
    // private(i): La variable 'i' es privada para cada hilo (cada hilo tiene su propio contador para no interferir con los otros).
    // schedule(static, pedazos): Divide el trabajo en bloques estáticos de tamaño 'pedazos' (100 iteraciones por hilo).
    
    #pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++)
    {
        c[i] = a[i] + b[i];     // Cada hilo suma su porción del arreglo
    }

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);
}

// Función para imprimir
void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
