#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// ========== EJERCICIO 1: Cola implementada desde cero ==========
class Nodo {
public:
    int dato;
    Nodo* siguiente;
    
    Nodo(int valor) : dato(valor), siguiente(nullptr) {}
};

class ColaEnlazada {
private:
    Nodo* frente;
    Nodo* atras;
    int tamaño;

public:
    ColaEnlazada() : frente(nullptr), atras(nullptr), tamaño(0) {}
    
    ~ColaEnlazada() {
        while (!estaVacia()) {
            desencolar();
        }
    }
    
    void encolar(int valor) {
        Nodo* nuevo = new Nodo(valor);
        if (estaVacia()) {
            frente = atras = nuevo;
        } else {
            atras->siguiente = nuevo;
            atras = nuevo;
        }
        tamaño++;
        cout << "Encolado: " << valor << endl;
    }
    
    int desencolar() {
        if (estaVacia()) {
            cout << "Cola vacía, no se puede desencolar" << endl;
            return -1;
        }
        
        int valor = frente->dato;
        Nodo* temp = frente;
        frente = frente->siguiente;
        
        if (frente == nullptr) {
            atras = nullptr;
        }
        
        delete temp;
        tamaño--;
        cout << "Desencolado: " << valor << endl;
        return valor;
    }
    
    bool estaVacia() {
        return frente == nullptr;
    }
    
    void mostrar() {
        if (estaVacia()) {
            cout << "Cola vacía" << endl;
            return;
        }
        
        cout << "Cola: ";
        Nodo* actual = frente;
        while (actual != nullptr) {
            cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        cout << endl;
    }
    
    int obtenerTamaño() {
        return tamaño;
    }
};

void ejercicio1() {
    cout << "\n=== EJERCICIO 1: Cola implementada desde cero ===" << endl;
    
    ColaEnlazada cola;
    
    // Encolar algunos elementos
    cola.encolar(10);
    cola.encolar(20);
    cola.encolar(30);
    cola.encolar(40);
    
    cola.mostrar();
    
    // Desencolar algunos elementos
    cola.desencolar();
    cola.desencolar();
    
    cola.mostrar();
    
    // Encolar más elementos
    cola.encolar(50);
    cola.encolar(60);
    
    cola.mostrar();
}

// ========== EJERCICIO 2: Simulación de tienda con std::queue ==========
void ejercicio2() {
    cout << "\n=== EJERCICIO 2: Simulación de tienda con std::queue ===" << endl;
    
    queue<string> clientes;
    
    // Agregar clientes iniciales
    clientes.push("Juan");
    clientes.push("María");
    clientes.push("Pedro");
    clientes.push("Ana");
    clientes.push("Luis");
    
    cout << "Clientes en la cola inicial: " << clientes.size() << endl;
    
    char opcion;
    while (!clientes.empty()) {
        cout << "\nAtendiendo a: " << clientes.front() << endl;
        clientes.pop();
        
        if (!clientes.empty()) {
            cout << "Siguiente cliente: " << clientes.front() << endl;
            cout << "Clientes restantes: " << clientes.size() << endl;
        } else {
            cout << "No hay más clientes en la cola." << endl;
        }
        
        if (!clientes.empty()) {
            cout << "Presiona 'c' para continuar o 'q' para salir: ";
            cin >> opcion;
            if (opcion == 'q' || opcion == 'Q') break;
        }
    }
    
    if (clientes.empty()) {
        cout << "Todos los clientes han sido atendidos." << endl;
    }
}

// ========== EJERCICIO 3: Invertir orden usando cola ==========
void ejercicio3() {
    cout << "\n=== EJERCICIO 3: Invertir orden usando cola ===" << endl;
    
    vector<int> valores = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    queue<int> cola;
    
    cout << "Valores originales: ";
    for (int valor : valores) {
        cout << valor << " ";
    }
    cout << endl;
    
    // Encolar todos los valores
    for (int valor : valores) {
        cola.push(valor);
    }
    
    // Para invertir el orden, necesitamos una estructura auxiliar
    // Ya que la cola es FIFO, usaremos un vector temporal
    vector<int> temp;
    
    // Desencolamos todos los elementos al vector temporal
    while (!cola.empty()) {
        temp.push_back(cola.front());
        cola.pop();
    }
    
    // Ahora encolamos desde el final del vector temporal hacia atrás
    for (int i = temp.size() - 1; i >= 0; i--) {
        cola.push(temp[i]);
    }
    
    cout << "Valores después de invertir con cola: ";
    while (!cola.empty()) {
        cout << cola.front() << " ";
        cola.pop();
    }
    cout << endl;
}

// ========== EJERCICIO 4: Simulador de impresora ==========
struct TareaImpresion {
    string documento;
    int paginas;
    string usuario;
    
    TareaImpresion(string doc, int pag, string usr) 
        : documento(doc), paginas(pag), usuario(usr) {}
};

void mostrarCola(queue<TareaImpresion> cola) {
    if (cola.empty()) {
        cout << "No hay tareas en la cola de impresión." << endl;
        return;
    }
    
    cout << "Tareas en cola:" << endl;
    int posicion = 1;
    while (!cola.empty()) {
        TareaImpresion tarea = cola.front();
        cout << posicion << ". " << tarea.documento 
             << " (" << tarea.paginas << " págs) - Usuario: " 
             << tarea.usuario << endl;
        cola.pop();
        posicion++;
    }
}

void ejercicio4() {
    cout << "\n=== EJERCICIO 4: Simulador de impresora ===" << endl;
    
    queue<TareaImpresion> colaImpresion;
    char opcion;
    
    // Agregar algunas tareas iniciales
    colaImpresion.push(TareaImpresion("Reporte.pdf", 15, "Juan"));
    colaImpresion.push(TareaImpresion("Presentacion.ppt", 25, "María"));
    colaImpresion.push(TareaImpresion("Documento.docx", 8, "Pedro"));
    
    do {
        cout << "\n--- SISTEMA DE IMPRESIÓN ---" << endl;
        cout << "1. Agregar tarea de impresión" << endl;
        cout << "2. Procesar siguiente tarea" << endl;
        cout << "3. Mostrar cola de impresión" << endl;
        cout << "4. Salir" << endl;
        cout << "Selecciona una opción: ";
        cin >> opcion;
        
        switch (opcion) {
            case '1': {
                string documento, usuario;
                int paginas;
                
                cout << "Nombre del documento: ";
                cin.ignore();
                getline(cin, documento);
                
                cout << "Número de páginas: ";
                cin >> paginas;
                
                cout << "Usuario: ";
                cin.ignore();
                getline(cin, usuario);
                
                colaImpresion.push(TareaImpresion(documento, paginas, usuario));
                cout << "Tarea agregada a la cola." << endl;
                break;
            }
            
            case '2': {
                if (colaImpresion.empty()) {
                    cout << "No hay tareas para procesar." << endl;
                } else {
                    TareaImpresion tarea = colaImpresion.front();
                    colaImpresion.pop();
                    
                    cout << "Procesando tarea..." << endl;
                    cout << "Documento: " << tarea.documento << endl;
                    cout << "Páginas: " << tarea.paginas << endl;
                    cout << "Usuario: " << tarea.usuario << endl;
                    cout << "¡Tarea completada!" << endl;
                    
                    if (!colaImpresion.empty()) {
                        cout << "Siguiente tarea: " << colaImpresion.front().documento << endl;
                    }
                }
                break;
            }
            
            case '3': {
                queue<TareaImpresion> copiaCola = colaImpresion;
                mostrarCola(copiaCola);
                break;
            }
            
            case '4':
                cout << "Saliendo del sistema..." << endl;
                break;
                
            default:
                cout << "Opción no válida." << endl;
                break;
        }
        
    } while (opcion != '4');
}

// ========== FUNCIÓN PRINCIPAL ==========
int main() {
    int opcion;
    
    do {
        cout << "\n========== EJERCICIOS DE FIFO (COLAS) ==========" << endl;
        cout << "1. Cola implementada desde cero" << endl;
        cout << "2. Simulación de tienda con std::queue" << endl;
        cout << "3. Invertir orden usando cola" << endl;
        cout << "4. Simulador de impresora" << endl;
        cout << "5. Ejecutar todos los ejercicios" << endl;
        cout << "6. Salir" << endl;
        cout << "Selecciona una opción: ";
        cin >> opcion;
        
        switch (opcion) {
            case 1:
                ejercicio1();
                break;
            case 2:
                ejercicio2();
                break;
            case 3:
                ejercicio3();
                break;
            case 4:
                ejercicio4();
                break;
            case 5:
                ejercicio1();
                ejercicio2();
                ejercicio3();
                ejercicio4();
                break;
            case 6:
                cout << "¡Hasta luego!" << endl;
                break;
            default:
                cout << "Opción no válida." << endl;
                break;
        }
        
    } while (opcion != 6);
    
    return 0;
}
