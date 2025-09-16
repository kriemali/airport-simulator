#include "Aeropuerto.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#include <random>
#include <array>
#include <vector>



using namespace std;

void ImprimirTarjeta(TarjetaEmbarque Tarjeta)
{
    // ASIGNAR LA ANCHURA MAXIMA DE CADA COLUMNA
    int col1_anchura = 6;
    int col2_anchura = 30;
    int col3_anchura = 8;
    int col4_anchura = 10;
    int col5_anchura = 11;
    int col6_anchura = 7;
    int col7_anchura = 8;
    int col8_anchura = 10;
    int col9_anchura = 10;

    // LINEA PARA IMPRIMIR LAS CABECERAS DE CADA COLUMNA
    cout << left << setw(col1_anchura) << "PNR"
         << "|" << setw(col2_anchura) << "NOMBRE"
         << "|" << setw(col3_anchura) << "DNI"
         << "|" << setw(col4_anchura) << "ID VUELO"
         << "|" << setw(col5_anchura) << "N.ASIENTO"
         << "|" << setw(col6_anchura) << "ORIGEN"
         << "|" << setw(col7_anchura) << "DESTINO"
         << "|" << setw(col8_anchura) << "H.SALIDA"
         << "|" << setw(col9_anchura) << "F.VUELO"<< endl;

    // LINEA DE "-" PARA SEPARAR BIEN LOS DATOS
    cout << setfill('-') << setw(col1_anchura) << "-"
         << "|" << setw(col2_anchura) << "-"
         << "|" << setw(col3_anchura) << "-"
         << "|" << setw(col4_anchura) << "-"
         << "|" << setw(col5_anchura) << "-"
         << "|" << setw(col6_anchura) << "-"
         << "|" << setw(col7_anchura) << "-"
         << "|" << setw(col8_anchura) << "-"
         << "|" << setw(col9_anchura) << "-"<< endl;
    cout << setfill(' ');

    // LINEA PARA IMPRIMIR LOS DATOS REQUERIDOS
    cout << left << setw(col1_anchura) << Tarjeta.PNR
         << "|" << setw(col2_anchura) << Tarjeta.Nombre
         << "|" << setw(col3_anchura) << Tarjeta.DNI
         << "|" << setw(col4_anchura) << Tarjeta.ID_VUELO
         << "|" << setw(col5_anchura) << Tarjeta.N_Asiento
         << "|" << setw(col6_anchura) << Tarjeta.Origen
         << "|" << setw(col7_anchura) << Tarjeta.Destino
         << "|" << setw(col8_anchura) << Tarjeta.H_salida
         << "|" << setw(col9_anchura) << Tarjeta.F_Vuelo << endl;

    // LINEA DE "-" para separar bien los datos
    cout << setfill('-') << setw(col1_anchura) << "-"
         << "|" << setw(col2_anchura) << "-"
         << "|" << setw(col3_anchura) << "-"
         << "|" << setw(col4_anchura) << "-"
         << "|" << setw(col5_anchura) << "-"
         << "|" << setw(col6_anchura) << "-"
         << "|" << setw(col7_anchura) << "-"
         << "|" << setw(col8_anchura) << "-"
         << "|" << setw(col9_anchura) << "-"<< endl;

    cout << setfill(' ');
}

void ImprimirBulto(Bulto bulto)
{

    int col1_anchura = 6;
    int col2_anchura = 20;
    int col3_anchura = 8;


    // LINEA PARA IMPRIMIR LAS CABECERAS DE CADA COLUMNA
    cout << left << setw(col1_anchura) << "ID"
         << "|" << setw(col2_anchura) << "TIPO"
         << "|" << setw(col3_anchura) << "PESO"<<endl;
    // LINEA DE "-" PARA SEPARAR BIEN LOS DATOS
    cout << setfill('-') << setw(col1_anchura) << "-"
         << "|" << setw(col2_anchura) << "-"
         << "|" << setw(col3_anchura) << "-"<< endl;
    cout << setfill(' ');

    // LINEA PARA IMPRIMIR LOS DATOS REQUERIDOS
    cout << left << setw(col1_anchura) << bulto.ID_Bulto
         << "|" << setw(col2_anchura) << bulto.Tipo
         << "|" << setw(col3_anchura) << bulto.Peso<< endl;
    // LINEA DE "-" para separar bien los datos
    cout << setfill('-') << setw(col1_anchura) << "-"
         << "|" << setw(col2_anchura) << "-"
         << "|" << setw(col3_anchura) << "-"<< endl;
    cout << setfill(' ');
}

void ArbolABB::Podar(Nodo* &nodo)
{
    if(nodo)
    {
        Podar(nodo->izquierdo);
        Podar(nodo->derecho);
        delete nodo;
        nodo = NULL;
    }
}
void ArbolABB::Insertar(const TarjetaEmbarque dat)
{
    Nodo *padre = NULL;

    actual = raiz;
    while(!Vacio(actual) && dat.PNR != actual->dato.PNR)
    {
        padre = actual;
        if(dat.PNR > actual->dato.PNR) actual = actual->derecho;
        else if(dat.PNR < actual->dato.PNR) actual = actual->izquierdo;
    }

    if(!Vacio(actual)) return;
    if(Vacio(padre)) raiz = new Nodo(dat);
    else if(dat.PNR < padre->dato.PNR) padre->izquierdo = new Nodo(dat);
    else if(dat.PNR > padre->dato.PNR) padre->derecho = new Nodo(dat);
}

void ArbolABB::Borrar(const TarjetaEmbarque dat)
{
    Nodo *padre = NULL;
    Nodo *nodo;
    TarjetaEmbarque aux;

    actual = raiz;
    while(!Vacio(actual))
    {
        if(dat.PNR == actual->dato.PNR)   // Si el valor está en el nodo actual
        {
            if(EsHoja(actual))   // Y si además es un nodo hoja: lo borramos
            {
                if(padre) // Si tiene padre (no es el nodo raiz)
                    // Anulamos el puntero que le hace referencia
                    if(padre->derecho == actual) padre->derecho = NULL;
                    else if(padre->izquierdo == actual) padre->izquierdo = NULL;
                delete actual; // Borrar el nodo
                actual = NULL;
                return;
            }
            else   // Si el valor está en el nodo actual, pero no es hoja
            {
                // Buscar nodo
                padre = actual;
                // Buscar nodo más izquierdo de rama derecha
                if(actual->derecho)
                {
                    nodo = actual->derecho;
                    while(nodo->izquierdo)
                    {
                        padre = nodo;
                        nodo = nodo->izquierdo;
                    }
                }
                // O buscar nodo más derecho de rama izquierda
                else
                {
                    nodo = actual->izquierdo;
                    while(nodo->derecho)
                    {
                        padre = nodo;
                        nodo = nodo->derecho;
                    }
                }
                // Intercambiar valores de no a borrar u nodo encontrado
                // y continuar, cerrando el bucle. El nodo encontrado no tiene
                // por qué ser un nodo hoja, cerrando el bucle nos aseguramos
                // de que sólo se eliminan nodos hoja.
                aux = actual->dato;
                actual->dato = nodo->dato;
                nodo->dato = aux;
                actual = nodo;
            }
        }
        else   // Todavía no hemos encontrado el valor, seguir buscándolo
        {
            padre = actual;
            if(dat.PNR > actual->dato.PNR) actual = actual->derecho;
            else if(dat.PNR < actual->dato.PNR) actual = actual->izquierdo;
        }
    }
}
void ArbolABB::InOrden(void (*func)(TarjetaEmbarque&), Nodo *nodo, bool r)
{
    if(r) nodo = raiz;
    if(nodo->izquierdo) InOrden(func, nodo->izquierdo, false);
    func(nodo->dato);
    if(nodo->derecho) InOrden(func, nodo->derecho, false);
}

// Recorrido de árbol en preorden, aplicamos la función func, que tiene
// el prototipo:
// void func(int&);
void ArbolABB::PreOrden(void (*func)(TarjetaEmbarque&), Nodo *nodo, bool r)
{
    if(r) nodo = raiz;
    func(nodo->dato);
    if(nodo->izquierdo) PreOrden(func, nodo->izquierdo, false);
    if(nodo->derecho) PreOrden(func, nodo->derecho, false);
}

// Recorrido de árbol en postorden, aplicamos la función func, que tiene
// el prototipo:
// void func(int&);
void ArbolABB::PostOrden(void (*func)(TarjetaEmbarque&), Nodo *nodo, bool r)
{
    if(r) nodo = raiz;
    if(nodo->izquierdo) PostOrden(func, nodo->izquierdo, false);
    if(nodo->derecho) PostOrden(func, nodo->derecho, false);
    func(nodo->dato);
}

// SABER SI EL PNR YA EXISTE EN EL ARBOL
bool ArbolABB::Buscar(const string dat)
{
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!Vacio(actual))
    {
        if(dat == actual->dato.PNR) return true; // int encontrado
        else if(dat > actual->dato.PNR) actual = actual->derecho; // Seguir
        else if(dat < actual->dato.PNR) actual = actual->izquierdo;
    }
    return false; // No está en árbol
}

// SABER SI EL DNI YA EXISTE EN EL ARBOL
bool ArbolABB::BuscarDNI(const int dat)
{
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!Vacio(actual))
    {
        if(dat == actual->dato.DNI) return true; // int encontrado
        else if(dat > actual->dato.DNI) actual = actual->derecho; // Seguir
        else if(dat < actual->dato.DNI) actual = actual->izquierdo;
    }
    return false; // No está en árbol
}
// Calcular la altura del nodo que contiene el int dat
int ArbolABB::Altura(const TarjetaEmbarque dat)
{
    int altura = 0;
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!Vacio(actual))
    {
        if(dat.PNR == actual->dato.PNR) return altura; // int encontrado
        else
        {
            altura++; // Incrementamos la altura, seguimos buscando
            if(dat.PNR > actual->dato.PNR) actual = actual->derecho;
            else if(dat.PNR < actual->dato.PNR) actual = actual->izquierdo;
        }
    }
    return -1; // No está en árbol
}

// Contar el número de nodos
const int ArbolABB::NumeroNodos()
{
    contador = 0;

    auxContador(raiz); // FUnción auxiliar
    return contador;
}

// Función auxiliar para contar nodos. Función recursiva de recorrido en
//   preorden, el proceso es aumentar el contador
void ArbolABB::auxContador(Nodo *nodo)
{
    contador++;  // Otro nodo
    // Continuar recorrido
    if(nodo->izquierdo) auxContador(nodo->izquierdo);
    if(nodo->derecho)   auxContador(nodo->derecho);
}

// Calcular la altura del árbol, que es la altura del nodo de mayor altura.
const int ArbolABB::AlturaArbol()
{
    altura = 0;

    auxAltura(raiz, 0); // Función auxiliar
    return altura;
}

// Función auxiliar para calcular altura. Función recursiva de recorrido en
// postorden, el proceso es actualizar la altura sólo en nodos hojas de mayor
// altura de la máxima actual
void ArbolABB::auxAltura(Nodo *nodo, int a)
{
    // Recorrido postorden
    if(nodo->izquierdo) auxAltura(nodo->izquierdo, a+1);
    if(nodo->derecho)   auxAltura(nodo->derecho, a+1);
    // Proceso, si es un nodo hoja, y su altura es mayor que la actual del
    // árbol, actualizamos la altura actual del árbol
    if(EsHoja(nodo) && a > altura) altura = a;
}



Lista::~Lista()
{
    pnodo aux;
    while(cabeza)
    {
        aux = cabeza;
        cabeza = cabeza->siguiente;
        delete aux;
    }
    actual = NULL;
}

void Lista::insertarNodo(Bulto v)
{
    pnodo aux;
    if (listaVacia())
    {
        cabeza = new Nodo_Lista(v, NULL);
        final=cabeza;
    }
    else
    {
        aux= new Nodo_Lista(v,NULL);
        final->siguiente=aux;
        final=aux;
    }

    cantidad++;
}
Bulto Lista::valorActual()
{
    return actual->valor;
}
//SABER SI EXISTE ALGUN BULTO CON EL IDENTIFICADOR QUE SE PIDA
bool Lista::buscarBulto(int id)
{

    Bulto bulto_aux;
    TarjetaEmbarque tarjeta_aux;
    bulto_aux.ID_Bulto = id;
    pnodo aux;
    bool variable;
    aux = cabeza;

    if(id != aux->valor.ID_Bulto)
    {
        aux = aux->siguiente;
        variable = false;
    }

    if(id == aux->valor.ID_Bulto)
    {
        aux = actual;
        variable = true;

    }
    return variable;
}
//FORMA PARECIDA AL BUSCARBULTO, ESTE DEVUELVE AUX->VALOR QUE HACE QUE APUNTEMOS AL BULTO DESEADO
Bulto& Lista::apuntarBulto(int id)
{
    pnodo aux;
    aux = cabeza;
    while (aux != NULL)
    {
        if (aux->valor.ID_Bulto == id)
        {
            return aux->valor;
        }
        aux = aux->siguiente;
    }
    static Bulto vacio;
    return vacio;
}


//HE MODIFICADO EL METODO BORRAR NODO PARA QUE UNA VEZ BORRE EL NODO REFERENCIADO, VUELVA A ESCRIBIR LOS ID DE LOS BULTOS QUE SE LE QUEDARON PARA ORDENARLOS BIEN
void Lista::borrarNodo(Bulto v)
{
    pnodo anterior, aux;
    aux = cabeza;
    anterior = NULL;
    while ((aux != NULL) && (aux->valor.ID_Bulto != v.ID_Bulto))
    {
        anterior = aux;
        aux = aux->siguiente;
    }
    if (aux == NULL)
        cout << "No existe el bulto" << endl;
    else
    {
        if (anterior == NULL)
            cabeza = aux->siguiente;
        else
            anterior->siguiente = aux->siguiente;
        delete aux;
        aux = cabeza;
        int id_actual = 1;
        while (aux != NULL)
        {
            aux->valor.ID_Bulto = id_actual;
            aux = aux->siguiente;
            id_actual++;
        }
    }
}



bool Lista::listaVacia()
{
    if (cabeza == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void Lista::esCabeza()
{
    actual = cabeza;
}
void Lista::esFinal()
{
    esCabeza();
    if(!listaVacia()) // Más sencillo
        while(actual->siguiente) // actual = final;
            esSiguiente();
}
void Lista::esSiguiente()
{
    if(actual) actual = actual->siguiente;
}
bool Lista::esActual()
{
    return actual != NULL;
}
//RECORRE LA LISTA Y IMPRIME LA INFORMACIÓN DE TODOS LOS BULTOS QUE SE ENCUENTRAN DENTRO DE LA LISTA
void Lista::recorrerLista()
{
    pnodo aux;
    aux = cabeza;
    while(aux)
    {
        ImprimirBulto(aux->valor);
        aux = aux->siguiente;
    }
    cout << endl;
}

//PARA CREAR NUMEROS RANDOMS MAS IMPROBABLES, ME HE BASADO EN UN EJEMPLO EN INTERNET
random_device rd;
mt19937 gen(rd());

string generarPNR()
{
    string caracteres_posibles = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string resultado;

    bool tiene_letra = false;
    bool tiene_numero = false;
    while (!(tiene_letra && tiene_numero))
    {
        resultado.clear();
        tiene_letra = false;
        tiene_numero = false;
        for (int i = 0; i < 6; i++)
        {
            gen.discard(100);
            int index = uniform_int_distribution<int>(0, caracteres_posibles.length() - 1)(gen);
            resultado += caracteres_posibles[index];
            if (isdigit(resultado[i]))
            {
                tiene_numero = true;
            }
            else
            {
                tiene_letra = true;
            }
        }
    }
    return resultado;
}



string generarNombre(void)
{
    //Creamos dos arrays con x nombres y x apellidos1 y x apellidos 2, generamos un numero aleatorio para que cada vez nos toquen nombres y apellidos distintos.
    int n_aleatorio = rand()%10;
    int ap1_aleatorio = rand()%10;
    int ap2_aleatorio = rand()%10;
    string nombretemporal = "";
    string arrayNombres[] = {"Hugo","Lucas","Martin","Daniel","Alejandro","Lucia","Martina","Julia","Valeria","Daniela"};
    string apellido1temporal= "";
    string arrayApellidos1[] = {" Alvarez"," Moreno", " Contreras", " Tudela", " Berrocal", " Millan", " Duennas"," Seco"," Barea"," Garcia"};
    string apellido2temporal = "";
    string arrayApellidos2[] = {" Manzanares"," Torralba", " Rubio", " Penna", " Valero", " Tejero", " Clemente"," Cordero"," Oliver", " Alonso"};
    string NombreFinal;
    nombretemporal = arrayNombres[n_aleatorio];
    apellido1temporal = arrayApellidos1[ap1_aleatorio];
    apellido2temporal = arrayApellidos2[ap2_aleatorio];
    NombreFinal = nombretemporal + apellido1temporal + apellido2temporal;
    return NombreFinal;
}
//GENERA UN NUMERO DE ASIENTO ALEATORIO CON EL FORMATO CORRECTO
string generarNumAsiento(void)
{
    int letra_aleatoria;
    string AsientoActual;
    string l_temporal = "";
    string arrayLetras[] = {"A", "B", "C", "D", "E","F"};
    letra_aleatoria = rand()%6;
    l_temporal = arrayLetras[letra_aleatoria];
    int numero_aleatorio;
    string n_temporal = "";
    string arrayNumeros [] = {"1","2","3","4","5","6","7","8","9","10","11","12","13","14","15","16","17","18","19","20","21","22","23","24","25"};
    numero_aleatorio = rand()%25;
    n_temporal = arrayNumeros[numero_aleatorio];
    AsientoActual = n_temporal + l_temporal;
    return AsientoActual;
}
//METODO QUE IBA A USAR HASTA QUE ME ENCONTRE CON EL PROBLEMA QUE NO CONSIGO RESOLVER
bool ArbolABB::BuscarAsiento(const string dat)
{
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!Vacio(actual))
    {
        if(dat == actual->dato.N_Asiento) return true; // int encontrado
        else if(dat > actual->dato.N_Asiento) actual = actual->derecho; // Seguir
        else if(dat < actual->dato.N_Asiento) actual = actual->izquierdo;
    }
    return false; // No está en árbol
}
//PNR,DNI Y NOMBRE SON LOS UNICOS DATOS QUE DEJO MODIFICAR, TODOS LOS DEMAS EXISTEN PERO SON CONSTANTES.
void sacarDatosModificables(TarjetaEmbarque &tar)
{
    int col1_anchura = 6;
    int col2_anchura = 30;
    int col3_anchura = 8;
    cout << left << setw(col1_anchura) << "PNR"
         << "|" << setw(col2_anchura) << "NOMBRE"
         << "|" << setw(col3_anchura) << "DNI"<<endl;

    cout << setfill('-')
         << setw(col1_anchura) << "-"<< "|"
         << setw(col2_anchura) << "-"<< "|"
         << setw(col3_anchura) << "-"<<endl;

    cout << left << setfill('-')
         << setw(col1_anchura) << tar.PNR << "|"
         << setw(col2_anchura) << tar.Nombre<< "|"
         << setw(col3_anchura) << tar.DNI<<endl;

    cout << setfill('-')
         << setw(col1_anchura) << "-" << "|"
         << setw(col2_anchura) << "-"<< "|"
         << setw(col3_anchura) << "-"<<endl;

    cout << setfill(' ');
}
//PARA EL PREORDEN,POSTORDEN
void Mostrar(TarjetaEmbarque &d)
{
    sacarDatosModificables(d);
}
//DEFINIR UNA VARIABLE PUNTERO JUNTO A ESTE METODO HACE QUE SE PUEDA TRABAJAR CON ESE PUNTERO PARA MODIFICAR LA TARJETA DE EMBARQUE DESEADA.
TarjetaEmbarque& ArbolABB::ApuntarTarjeta(string pnraux)
{
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!Vacio(actual))
    {
        if(pnraux == actual->dato.PNR) return actual->dato;
        else if(pnraux > actual->dato.PNR) actual = actual->derecho; // Seguir
        else if(pnraux < actual->dato.PNR) actual = actual->izquierdo;
    }
}
//PERMITE IMPRIMIR UNA TARJETA CON FORMATO DE PUNTERO, MUY UTIL EN LOS ULTIMOS CASOS.
TarjetaEmbarque& ArbolABB::ImprimirTarjetaEspecifica(string pnraux)
{
    TarjetaEmbarque& t = ApuntarTarjeta(pnraux);
    ImprimirTarjeta(t);
}


