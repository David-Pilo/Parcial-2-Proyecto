//  PARCIAL 2 - PROYECTO

#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <iomanip>
#include <functional>
#include <algorithm>
#include <cmath>
#include <cctype>

struct Producto {
    int         id;                    
    std::string nombre;                
    double      precio;                
    std::string categoria;             
    int         stock;                 
    double      calificacionPromedio;
};

std::vector<Producto> generarProductos(int cantidad) {
    // Piezas para construir nombres variados y realistas.
    std::vector<std::string> sustantivos = {
        "Camisa", "Laptop", "Telefono", "Libro", "Lampara", "Zapatos",
        "Auriculares", "Mesa", "Silla", "Reloj", "Mochila", "Teclado",
        "Monitor", "Cafetera", "Sarten", "Cojin", "Cuaderno", "Camara"
    };
    std::vector<std::string> adjetivos = {
        "Basico", "Premium", "Clasico", "Moderno", "Deportivo",
        "Elegante", "Compacto", "Profesional", "Economico", "Resistente"
    };
    std::vector<std::string> categorias = { "Electronica", "Ropa", "Libros", "Hogar" };

    // Generador de numeros aleatorios (Mersenne Twister) con semilla fija.
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int>    distSust(0, (int)sustantivos.size() - 1);
    std::uniform_int_distribution<int>    distAdj(0, (int)adjetivos.size() - 1);
    std::uniform_int_distribution<int>    distCat(0, (int)categorias.size() - 1);
    std::uniform_real_distribution<double> distPrecio(5.0, 1500.0);
    std::uniform_int_distribution<int>    distStock(0, 200);
    std::uniform_real_distribution<double> distCalif(1.0, 5.0);

    std::vector<Producto> productos;
    productos.reserve(cantidad);

    for (int i = 0; i < cantidad; ++i) {
        Producto p;
        p.id        = i + 1;  // id secuencial y unico
        p.nombre    = sustantivos[distSust(rng)] + " " + adjetivos[distAdj(rng)];
        p.precio    = std::round(distPrecio(rng) * 100.0) / 100.0;  // 2 decimales
        p.categoria = categorias[distCat(rng)];
        p.stock     = distStock(rng);
        p.calificacionPromedio = std::round(distCalif(rng) * 10.0) / 10.0; // 1 decimal
        productos.push_back(p);
    }
    return productos;
}

template <typename Comparador>
void insertionSort(std::vector<Producto>& v, Comparador comp) {
    for (size_t i = 1; i < v.size(); ++i) {
        Producto clave = v[i];
        int j = (int)i - 1;
        // Mientras el elemento anterior deba ir DESPUES de la clave, se desplaza.
        while (j >= 0 && comp(clave, v[j])) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = clave;
    }
}
template <typename Comparador>
void merge(std::vector<Producto>& v, int izq, int med, int der, Comparador comp) {
    std::vector<Producto> temp;
    temp.reserve(der - izq + 1);
    int i = izq, j = med + 1;

    while (i <= med && j <= der) {
        // Si v[i] NO debe ir despues de v[j], se toma v[i] (mantiene estabilidad).
        if (!comp(v[j], v[i])) temp.push_back(v[i++]);
        else                   temp.push_back(v[j++]);
    }
    while (i <= med) temp.push_back(v[i++]);
    while (j <= der) temp.push_back(v[j++]);

    for (int k = 0; k < (int)temp.size(); ++k)
        v[izq + k] = temp[k];
}

template <typename Comparador>
void mergeSortRec(std::vector<Producto>& v, int izq, int der, Comparador comp) {
    if (izq >= der) return;
    int med = izq + (der - izq) / 2;
    mergeSortRec(v, izq, med, comp);
    mergeSortRec(v, med + 1, der, comp);
    merge(v, izq, med, der, comp);
}

template <typename Comparador>
void mergeSort(std::vector<Producto>& v, Comparador comp) {
    if (!v.empty())
        mergeSortRec(v, 0, (int)v.size() - 1, comp);
}

template <typename Comparador>
int particion(std::vector<Producto>& v, int izq, int der, Comparador comp) {
    Producto pivote = v[der];  // se toma el ultimo elemento como pivote
    int i = izq - 1;
    for (int j = izq; j < der; ++j) {
        if (comp(v[j], pivote)) {
            ++i;
            std::swap(v[i], v[j]);
        }
    }
    std::swap(v[i + 1], v[der]);
    return i + 1;
}

template <typename Comparador>
void quickSortRec(std::vector<Producto>& v, int izq, int der, Comparador comp) {
    if (izq < der) {
        int p = particion(v, izq, der, comp);
        quickSortRec(v, izq, p - 1, comp);
        quickSortRec(v, p + 1, der, comp);
    }
}

template <typename Comparador>
void quickSort(std::vector<Producto>& v, Comparador comp) {
    if (!v.empty())
        quickSortRec(v, 0, (int)v.size() - 1, comp);
}
int busquedaBinariaPorId(const std::vector<Producto>& v, int idBuscado) {
    int izq = 0, der = (int)v.size() - 1;
    while (izq <= der) {
        int med = izq + (der - izq) / 2;
        if (v[med].id == idBuscado)      return med;
        else if (v[med].id < idBuscado)  izq = med + 1;
        else                             der = med - 1;
    }
    return -1;
}

std::vector<int> busquedaLinealPorNombre(const std::vector<Producto>& v,
                                         const std::string& subcadena) {
    // Convierte a minusculas para hacer la comparacion insensible a mayusculas.
    auto aMinuscula = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return s;
    };
    std::string objetivo = aMinuscula(subcadena);
    std::vector<int> resultados;
    for (int i = 0; i < (int)v.size(); ++i) {
        if (aMinuscula(v[i].nombre).find(objetivo) != std::string::npos)
            resultados.push_back(i);
    }
    return resultados;
}

using Reloj = std::chrono::high_resolution_clock;

// Mide, en microsegundos, cuanto tarda 'accion' en ejecutarse.
template <typename Funcion>
double medirMicrosegundos(Funcion accion) {
    auto inicio = Reloj::now();
    accion();
    auto fin = Reloj::now();
    return std::chrono::duration<double, std::micro>(fin - inicio).count();
}

void linea() {
    std::cout << "------------------------------------------------------------\n";
}


int main() {
    std::cout << std::fixed << std::setprecision(2);

    //datos
    const int N = 50;
    std::vector<Producto> catalogo = generarProductos(N);

    std::cout << "Se generaron " << catalogo.size() << " productos.\n";
    std::cout << "Ejemplo de los primeros 5 productos:\n";
    linea();
    std::cout << std::left
              << std::setw(4)  << "ID"
              << std::setw(24) << "Nombre"
              << std::setw(12) << "Precio"
              << std::setw(14) << "Categoria"
              << std::setw(7)  << "Stock"
              << "Calif\n";
    linea();
    for (int i = 0; i < 5; ++i) {
        const Producto& p = catalogo[i];
        std::cout << std::left
                  << std::setw(4)  << p.id
                  << std::setw(24) << p.nombre
                  << std::setw(12) << p.precio
                  << std::setw(14) << p.categoria
                  << std::setw(7)  << p.stock
                  << p.calificacionPromedio << "\n";
    }
    linea();
    auto porPrecioAsc = [](const Producto& a, const Producto& b) {
        return a.precio < b.precio;                 // mas barato primero
    };
    auto porCalifDesc = [](const Producto& a, const Producto& b) {
        return a.calificacionPromedio > b.calificacionPromedio; // mejor calificado primero
    };
    auto porIdAsc = [](const Producto& a, const Producto& b) {
        return a.id < b.id;                          // id ascendente
    };

    std::cout << "\n=== PARTE 2: ORDENAMIENTO (tiempos en microsegundos) ===\n";

    std::cout << "\n[Ordenar por PRECIO ascendente]\n";
    {
        std::vector<Producto> a = catalogo, b = catalogo, c = catalogo;
        double tIns = medirMicrosegundos([&]{ insertionSort(a, porPrecioAsc); });
        double tMer = medirMicrosegundos([&]{ mergeSort(b, porPrecioAsc); });
        double tQui = medirMicrosegundos([&]{ quickSort(c, porPrecioAsc); });

        std::cout << std::left << std::setw(20) << "Algoritmo" << "Tiempo (us)\n";
        std::cout << std::left << std::setw(20) << "Insertion Sort" << tIns << "\n";
        std::cout << std::left << std::setw(20) << "Merge Sort"     << tMer << "\n";
        std::cout << std::left << std::setw(20) << "Quick Sort"     << tQui << "\n";
    }
    std::cout << "\n[Ordenar por CALIFICACION descendente]\n";
    {
        std::vector<Producto> a = catalogo, b = catalogo, c = catalogo;
        double tIns = medirMicrosegundos([&]{ insertionSort(a, porCalifDesc); });
        double tMer = medirMicrosegundos([&]{ mergeSort(b, porCalifDesc); });
        double tQui = medirMicrosegundos([&]{ quickSort(c, porCalifDesc); });

        std::cout << std::left << std::setw(20) << "Algoritmo" << "Tiempo (us)\n";
        std::cout << std::left << std::setw(20) << "Insertion Sort" << tIns << "\n";
        std::cout << std::left << std::setw(20) << "Merge Sort"     << tMer << "\n";
        std::cout << std::left << std::setw(20) << "Quick Sort"     << tQui << "\n";
    }

    std::cout << "\n=== PARTE 3: BUSQUEDA (tiempos en microsegundos) ===\n";

    // Se ordena por id
    std::vector<Producto> porId = catalogo;
    quickSort(porId, porIdAsc);

   
    std::cout << "\n[Busqueda BINARIA por id]\n";
    {
        std::mt19937 rng(999);
        std::uniform_int_distribution<int> distExiste(1, N);        // ids validos: 1..N
        std::uniform_int_distribution<int> distNoExiste(N + 1, N + 500); // ids fuera de rango

        // 10 ids que existen
        std::vector<int> idsExisten, idsNoExisten;
        for (int i = 0; i < 10; ++i) idsExisten.push_back(distExiste(rng));
        for (int i = 0; i < 10; ++i) idsNoExisten.push_back(distNoExiste(rng));

        int encontrados = 0, noEncontrados = 0;
        double tExisten = medirMicrosegundos([&]{
            for (int id : idsExisten)
                if (busquedaBinariaPorId(porId, id) != -1) ++encontrados;
        });
        double tNoExisten = medirMicrosegundos([&]{
            for (int id : idsNoExisten)
                if (busquedaBinariaPorId(porId, id) == -1) ++noEncontrados;
        });

        std::cout << std::left << std::setw(22) << "Tipo"
                  << std::setw(12) << "Cantidad" << "Tiempo total (us)\n";
        std::cout << std::left << std::setw(22) << "IDs existentes"
                  << std::setw(12) << encontrados << tExisten << "\n";
        std::cout << std::left << std::setw(22) << "IDs inexistentes"
                  << std::setw(12) << noEncontrados << tNoExisten << "\n";
    }
    std::cout << "\n[Busqueda LINEAL por nombre (subcadena)]\n";
    {
        // subcadenas que SI resultados
        std::vector<std::string> conResultados = {
            "camisa", "laptop", "libro", "reloj", "mesa",
            "premium", "clasico", "moderno", "basico", "auricular"
        };
        // 10 subcadenas que NO resultados.
        std::vector<std::string> sinResultados = {
            "zzz", "qwerty", "xylo", "1234", "avion",
            "planeta", "guitarra", "raqueta", "brujula", "kayak"
        };

        int totalHits = 0, totalMiss = 0;
        double tCon = medirMicrosegundos([&]{
            for (const auto& s : conResultados)
                totalHits += (int)busquedaLinealPorNombre(catalogo, s).size();
        });
        double tSin = medirMicrosegundos([&]{
            for (const auto& s : sinResultados)
                totalMiss += (int)busquedaLinealPorNombre(catalogo, s).size();
        });

        std::cout << std::left << std::setw(22) << "Tipo"
                  << std::setw(12) << "Busquedas" << "Tiempo total (us)\n";
        std::cout << std::left << std::setw(22) << "Con resultados"
                  << std::setw(12) << conResultados.size() << tCon << "\n";
        std::cout << std::left << std::setw(22) << "Sin resultados"
                  << std::setw(12) << sinResultados.size() << tSin << "\n";
        std::cout << "(Coincidencias encontradas en 'con resultados': " << totalHits << ")\n";
    }

    std::cout << "\nEjecucion finalizada.\n";
    return 0;
}