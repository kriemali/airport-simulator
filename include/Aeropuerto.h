#ifndef AEROPUERTO_H
#define AEROPUERTO_H
#include <iostream>




using namespace std;


struct Bulto
{
    int ID_Bulto;
    string Tipo;
    float Peso;
};


class Nodo_Lista
{
private:
    Bulto valor;
    Nodo_Lista *siguiente;
    friend class Lista;
public:
    Nodo_Lista(Bulto v, Nodo_Lista *sig = NULL)
    {
        valor = v;
        siguiente = sig;
    }
};
typedef Nodo_Lista *pnodo;

class Lista
{
private:
    pnodo cabeza, actual, final;
public:
    Lista()
    {
        cabeza = actual = final = NULL;
    }
    ~Lista();
    int cantidad;
    void insertarNodo(Bulto v);
    void borrarNodo(Bulto v);
    bool listaVacia();
    void esCabeza();
    void esFinal();
    void esSiguiente();
    bool esActual();
    Bulto valorActual();
    void recorrerLista();
    bool buscarBulto(int);
    Bulto& apuntarBulto(int id);

};

struct TarjetaEmbarque
{
    string PNR;
    string Nombre;
    int DNI;
    string ID_VUELO;
    string Origen;
    string Destino;
    int H_salida;
    string F_Vuelo;
    string N_Asiento;
    Lista *l_equipaje;
};

class Nodo {
     public:
      // Constructor:
      Nodo(const TarjetaEmbarque dat, Nodo *izq=NULL, Nodo *der=NULL) :
        dato(dat), izquierdo(izq), derecho(der) {}
      TarjetaEmbarque dato;
      Nodo *izquierdo;
      Nodo *derecho;
};




class ArbolABB {
  private:
   //// Clase local de Lista para Nodo de ArbolBinario:
   class Nodo {
     public:
      // Constructor:
      Nodo(const TarjetaEmbarque dat, Nodo *izq=NULL, Nodo *der=NULL) :
        dato(dat), izquierdo(izq), derecho(der) {}
      // Miembros:
      TarjetaEmbarque dato;
      Nodo *izquierdo;
      Nodo *derecho;
   };

   // Punteros de la lista, para cabeza y nodo actual:
   Nodo *raiz;
   Nodo *actual;
   int contador;
   int altura;

  public:
   // Constructor y destructor básicos:
   ArbolABB() : raiz(NULL), actual(NULL) {}
   ~ArbolABB() { Podar(raiz); }
   // Insertar en árbol ordenado:
   void Insertar(const TarjetaEmbarque dat);
   // Borrar un elemento del árbol:
   void Borrar(const TarjetaEmbarque dat);
   // Función de búsqueda:
   bool Buscar(const string dat);
   // Funcion de busqueda comparando DNI:
   bool BuscarDNI(const int dat);
   bool BuscarAsiento(const string dat);
   TarjetaEmbarque& ApuntarTarjeta(string pnraux);
   TarjetaEmbarque& ImprimirTarjetaEspecifica(string pnraux);
   // Comprobar si el árbol está vacío:
   bool Vacio(Nodo *r) { return r==NULL; }
   // Comprobar si es un nodo hoja:
   bool EsHoja(Nodo *r) { return !r->derecho && !r->izquierdo; }
   // Contar número de nodos:
   const int NumeroNodos();
   const int AlturaArbol();
   // Calcular altura de un int:
   int Altura(const TarjetaEmbarque dat);
   // Devolver referencia al int del nodo actual:
   TarjetaEmbarque &ValorActual() { return actual->dato; }
   // Moverse al nodo raiz:
   void Raiz() { actual = raiz; }
   // Aplicar una función a cada elemento del árbol:
   void InOrden(void (*func)(TarjetaEmbarque&) , Nodo *nodo=NULL, bool r=true);
   void PreOrden(void (*func)(TarjetaEmbarque&) , Nodo *nodo=NULL, bool r=true);
   void PostOrden(void (*func)(TarjetaEmbarque&) , Nodo *nodo=NULL, bool r=true);
   //bool ExisteDNI(const int dat);
  private:
   // Funciones auxiliares
   void Podar(Nodo* &);
   void auxContador(Nodo*);
   void auxAltura(Nodo*, int);

};

void ImprimirTarjeta(TarjetaEmbarque Tarjeta);
void ImprimirBulto(Bulto bulto);
string generarPNR();
string generarNombre(void);
string generarNumAsiento(void);
void Mostrar(TarjetaEmbarque &d);
void sacarDatosModificables(TarjetaEmbarque &tar);


#endif // AEROPUERTO_H
