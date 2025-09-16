#include <iostream>
#include "Aeropuerto.h"
#include <ctime>
#include <string>
#include <cctype>
#include <vector>
#define NUM 30

using namespace std;

int main()
{
    //MENSAJE DE ENTRADA
    srand(time(0));
    cout<<"Bienvenido al aeropuerto ALIKRIEMFLIGHTS de madrid"<<endl;
    system("Pause");
    //GENERAMOS LAS ESTRUCTURAS QUE VAMOS A NECESITAR.
    ArbolABB ArbolPrincipal;
    TarjetaEmbarque tarjetanueva;
    Bulto BultoNuevo;
//    vector<string> Asientos; //DEBUG
    for (int i=1; i<= NUM; i++)
    {
        TarjetaEmbarque tarjetanueva;

        //GENERAMOS TODOS LOS DATOS DE LA TARJETA DE EMBARQUE.
        tarjetanueva.PNR = generarPNR();
        tarjetanueva.DNI = 10000000 + rand() % 99999999;
        tarjetanueva.ID_VUELO = "AFL2500";
        tarjetanueva.Nombre = generarNombre();
        tarjetanueva.Destino = "Qatar";
        tarjetanueva.Origen = "MAD";
        tarjetanueva.F_Vuelo = "20/12/2022";
        tarjetanueva.N_Asiento = generarNumAsiento();
        tarjetanueva.H_salida = 1800;

        //AHORA GENERAMOS LOS BULTOS Y LOS METEMOS EN LA TARJETA DE EMBARQUE DE TODOS LOS P
        Bulto BultoNuevo;
        Lista *Equipaje= new Lista;
        int num;
        float peso;
        num = 1+rand()%(5-1);
        if (Equipaje->cantidad > 0) //ME ESTABA DANDO UN ERROR EN EL QUE LA GENERACION DE PNR NUEVO ESTABA AFECTANDO A LA CREACION DE BULTOS Y ME CREABA BULTOS INFINITOS.
        {
            num = 0;
        }
        for(int j = 1; j <= num; j++)
        {
            //ASIGNACION DEL NUMERO DE BULTO
            BultoNuevo.ID_Bulto = j;
            //ASIGNACION DEL TIPO DE BULTO, HAY 3 POSIBLES
            string tipo;
            int numaleatorio;
            string tipos[] = {"MOCHILA", "MALETA","ACCESORIO PERSONAL"};
            numaleatorio = rand()%3;
            tipo = tipos[numaleatorio];
            BultoNuevo.Tipo = tipo;
            //ASIGNACION DEL PESO "REALISTA" DE CADA TIPO DE BULTO.
            if (tipo == "MOCHILA")
            {
                peso = rand()%4+1;
            }
            if (tipo == "MALETA")
            {
                peso = rand()%15+9;
            }
            if (tipo == "ACCESORIO PERSONAL")
            {
                peso = rand()%6+1;
            }
            BultoNuevo.Peso = peso;
            //INSERTAR EL BULTO CREADO EN LA LISTA DE BULTOS QUE ES EL EQUIPAJE
            Equipaje->insertarNodo(BultoNuevo);
            tarjetanueva.l_equipaje = Equipaje;
        }
        //METEMOS LA LISTA DE BULTOS DENTRO DE LA TARJETA DE EMBARQUE


        //INSERTAMOS LA TARJETA EN EL ARBOL.
        ArbolPrincipal.Insertar(tarjetanueva);

        //IMPRIMIMOS TODOS LOS DATOS PEDIDOS EN PANTALLA
        ImprimirTarjeta(tarjetanueva);
        tarjetanueva.l_equipaje->recorrerLista();
    }
    system("Pause");

    int eleccion;
    do
    {
        cout <<"INTRODUCE EL NUMERO DE LA CONSULTA QUE DESEES HACER"<<endl;
        cout << "1.INSERTAR UN NUEVO REGISTRO DE FORMA MANUAL CON UN SOLO BULTO EN SU EQUIPAJE" << endl;
        cout << "2.MODIFICAR LOS DATOS DE UN REGISTRO DADO DE ALGUN PASAJERO" << endl;
        cout << "3.BORRAR LA TARJETA DE EMBARQUE DE ALGUN PASAJERO ESPECIFICO."<<endl;
        cout<< "4. MOSTRAR LOS DATOS DE UN PASAJERO CONCRETO BUSCANDO POR SU PNR."<<endl;
        cout<< "5. MOSTRAR LOS DATOS DEL EQUIPAJE DE UN PASAJERO DADO, QUE SE IDENTIFICA POR SU PNR"<<endl;
        cout<< "6. AÑADIR UN NUEVO BULTO AL EQUIPAJE DE UN PASAJERO DADO."<<endl;
        cout<< "7. BORRAR ALGUN BULTO DEL EQUIPAJE DE UN PASAJERO DADO."<<endl;
        cout<< "8. MODIFICAR LOS DATOS DEL EQUIPAJE DE UN PASAJERO DADO"<<endl;
        cout<< "9. CAMBIAR UN BULTO CONCRETO DEL EQUIPAJE DE UN PASAJERO A OTRO PASAJERO DIFERENTE"<<endl;
        cout<<"0.CERRAR EL PROGRAMA"<<endl;
        cin>>eleccion;
        switch (eleccion)
        {
        case 0:
        {
            cout<<"Estamos muy agradecidos de atenderte, hasta luego."<<endl;
            system("Pause");
            break;
        }
        case 1:
        {
            //CREACION DE LA NUEVA TARJETA DE EMBARQUE
            TarjetaEmbarque tarjetaintroducida;


            //INTRODUCCION DEL PNR
            cout << "INTRODUZCA PNR" << std::endl;
            string pnr_nuevo;
            cin >> pnr_nuevo;
            //
            bool tiene_letra = false;
            bool tiene_numero = false;

            for (char c : pnr_nuevo)
            {
                if (isalpha(c))
                {
                    tiene_letra = true;
                }
                else if (isdigit(c))
                {
                    tiene_numero = true;
                }
            }

            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero)
            {
                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
                cin >> pnr_nuevo;

                tiene_letra = false;
                tiene_numero = false;

                for (char c : pnr_nuevo)
                {
                    if (isalpha(c))
                    {
                        tiene_letra = true;
                    }
                    else if (isdigit(c))
                    {
                        tiene_numero = true;
                    }
                }
            }
            while (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                cout << "PNR YA EXISTE, CREA UNO NUEVO" << endl;
                cin >> pnr_nuevo;
            }
            tarjetaintroducida.PNR = pnr_nuevo;


            //INTRODUCCION DEL DNI
            cout << "INTRODUZCA DNI" << endl;
            int dni_nuevo;
            cin >> dni_nuevo;
            while (dni_nuevo < 10000000 || dni_nuevo > 99999999)
            {
                cout << "DNI introducido incorrectamente, tiene que ser un numero de 8 digitos exactamente, vuelve a intentarlo" << endl;
                cin >> dni_nuevo;
            }
            tarjetaintroducida.DNI = dni_nuevo;


            //INTRODUCCION DEL NOMBRE
            cout << "AHORA INTRODUCIREMOS LOS DATOS DEL NOMBRE COMPLETO POR SEPARADO"<<endl;
            system("Pause");

            cout << "INTRODUZCA NOMBRE" << endl;
            string nombre_nuevo;
            cin>>nombre_nuevo;


            cout << "INTRODUZCA PRIMER APELLIDO" << endl;
            string ap1_nuevo;
            cin>>ap1_nuevo;


            cout << "INTRODUZCA SEGUNDO APELLIDO" << endl;
            string ap2_nuevo;
            cin>>ap2_nuevo;


            string nombre_completo = nombre_nuevo + " " + ap1_nuevo + " " + ap2_nuevo;
            tarjetaintroducida.Nombre = nombre_completo;

            //ASIGNAR VUELO
            cout << "VUELO ASIGNADO: AFL2500" << endl;
            tarjetaintroducida.ID_VUELO = "AFL2500";
            system("Pause");


            //ASIGNAR ORIGEN
            cout << "ORIGEN ASIGNADO: MAD" << endl;
            tarjetaintroducida.Origen = "MAD";
            system("Pause");


            //ASIGNAR DESTINO
            cout << "DESTINO ASIGNADO: Qatar" << endl;
            tarjetaintroducida.Origen = "Qatar";
            system("Pause");


            //ASIGNAR HORA DE SALIDA
            cout << "HORA DE SALIDA ASIGNADA : 18:00"<<endl;
            tarjetaintroducida.H_salida = 1800;
            system("Pause");


            //ASIGNAR FECHA DE VUELO
            cout << "FECHA DE VUELO ASIGNADA : 20/12/2022"<<endl;
            tarjetaintroducida.F_Vuelo= "20/12/2022";


            //CREAR Y ASIGNAR BULTO AL PASAJERO, CON CONDICIONALES PARA DATOS COHERENTES
            cout<<"ASIGNADO IDENTIFICADOR DE BULTO: 1"<<endl;
            BultoNuevo.ID_Bulto = 1;

            int tipo_bulto;
            cout<<"Introduce el numero del tipo de bulto entre estos 3 posibles: [1.MOCHILA,2.MALETA,3.ACCESORIO PERSONAL]"<<endl;
            cin >> tipo_bulto;
            while(tipo_bulto != 1 && tipo_bulto != 2 && tipo_bulto != 3)
            {
                cout<<"Introduccion incorrecta, introduce un numero entre el 1 y el 3 para elegir el tipo que quieras"<<endl;
                cin >> tipo_bulto;
            }
            if (tipo_bulto == 1)
            {
                BultoNuevo.Tipo = "MOCHILA";
                float peso_bulto;
                cout<<"Introduce el peso de tu mochila, no puede pasar de 5 kilos"<<endl;
                cin >> peso_bulto;
                while (peso_bulto <0 || peso_bulto >5)
                {
                    cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                    cin >> peso_bulto;
                }
                BultoNuevo.Peso = peso_bulto;
            }
            if (tipo_bulto == 2)
            {
                BultoNuevo.Tipo = "MALETA";
                float peso_bulto;
                cout<<"Introduce el peso de tu maleta, no puede pasar de 15 kilos"<<endl;
                cin >> peso_bulto;
                while (peso_bulto <0 || peso_bulto >15)
                {
                    cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                    cin >> peso_bulto;
                }
                BultoNuevo.Peso = peso_bulto;
            }
            if (tipo_bulto == 3)
            {
                BultoNuevo.Tipo = "ACCESORIO PERSONAL";
                float peso_bulto;
                cout<<"Introduce el peso total de tus accesorios personales, no pueden pasar de 5 kilos"<<endl;
                cin >> peso_bulto;
                while (peso_bulto <0 || peso_bulto >6)
                {
                    cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                    cin >> peso_bulto;
                }
                BultoNuevo.Peso = peso_bulto;
            }
            //ASIGNAR ASIENTO VACIO

            tarjetaintroducida.l_equipaje->insertarNodo(BultoNuevo);

            //TERMINAR LA CREACION DEL PASAJERO, DEMOSTRAR EN PANTALLA LOS DATOS Y INTRODUCIRLO EN EL ARBOL
            ImprimirTarjeta(tarjetaintroducida);
            ImprimirBulto(BultoNuevo);
            ArbolPrincipal.Insertar(tarjetaintroducida);
            cout<<"Felicidades, el pasajero con PNR: "<<tarjetaintroducida.PNR<<" ha sido creado correctamente, ahora tenemos un total de "<<ArbolPrincipal.NumeroNodos()<<" pasajeros"<<endl;
            system("Pause");
            break;
        }//FINAL CASO 1
        case 2:
        {
            //IMPRIMIR EN PANTALLA TODOS LOS DATOS QUE CONSIDERO "MODIFICABLES", LOS DEMAS SON TODOS CONSTANTES Y ASIENTOS TIENE UNA OPCION ESPECIFICA PARA MODIFICARLO
            ArbolPrincipal.PreOrden(sacarDatosModificables);

            //PIDO AL USUARIO EL PNR PARA ENCONTRAR EL PASAJERO DEL QUE QUIERE MODIFICAR LA INFORMACION
            cout<<"Escribe el PNR de la persona a la que le desees modificar los datos"<<endl;
            string pnr_nuevo;
            cin>>pnr_nuevo;
            while (ArbolPrincipal.Buscar(pnr_nuevo) == false)
            {
                cout << "PNR NO ENCONTRADO, PRUEBA A ESCRIBIRLO CORRECTAMENTE" << endl;
                cin >> pnr_nuevo;
            }

            //SI EL PNR EXISTE EN EL ARBOL
            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {

                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                //EL USUARIO ELIGE CUAL DE LOS 3 DATOS MODIFICABLES QUIERE MODIFICAR
                cout<<"ELIGE DATO A CAMBIAR[1.PNR,2.Nombre,3.DNI]"<<endl;
                int numero;
                cin>>numero;
                while (numero < 1 || numero > 3)
                {
                    cout<<"Introduce un numero dentro de los 3 posibles."<<endl;
                    cin>>numero;
                }
                if (numero == 1)
                {
                    cout<<"INTRODUCE EL NUEVO PNR, RECUERDA QUE TIENE QUE SER UNICO"<<endl;
                    string pnr_nuevo;
                    cin >> pnr_nuevo;
                    //CONDICIONES PARA QUE PNR SEA UNA SECUENCIA ALFANUMERICA DE 6 CARACTERES Y QUE NO ESTE YA EN EL ARBOL
                    bool tiene_letra = false;
                    bool tiene_numero = false;

                    for (char c : pnr_nuevo)
                    {
                        if (isalpha(c))
                        {
                            tiene_letra = true;
                        }
                        else if (isdigit(c))
                        {
                            tiene_numero = true;
                        }
                    }

                    while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero || ArbolPrincipal.Buscar(pnr_nuevo) == true)
                    {
                        cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero, ademas de ser unico. Prueba de nuevo" <<endl;
                        cin >> pnr_nuevo;

                        tiene_letra = false;
                        tiene_numero = false;

                        for (char c : pnr_nuevo)
                        {
                            if (isalpha(c))
                            {
                                tiene_letra = true;
                            }
                            else if (isdigit(c))
                            {
                                tiene_numero = true;
                            }
                        }
                    }
                    t.PNR = pnr_nuevo;
                    cout<<"PNR cambiado correctamente a "<< pnr_nuevo << "; Dale a cualquier tecla para verificarlo!"<<endl;
                }
                if (numero == 2)
                {
                    //EL USUARIO INTRODUCE NOMBRE + APELLIDO1 + APELLIDO2
                    cout << "AHORA INTRODUCIREMOS LOS DATOS DEL NOMBRE COMPLETO POR SEPARADO"<<endl;
                    system("Pause");

                    cout << "INTRODUZCA NOMBRE" << endl;
                    string nombre_nuevo;
                    cin>>nombre_nuevo;


                    cout << "INTRODUZCA PRIMER APELLIDO" << endl;
                    string ap1_nuevo;
                    cin>>ap1_nuevo;


                    cout << "INTRODUZCA SEGUNDO APELLIDO" << endl;
                    string ap2_nuevo;
                    cin>>ap2_nuevo;

                    string nombre_completo = nombre_nuevo + " " + ap1_nuevo + " " + ap2_nuevo;
                    t.Nombre = nombre_completo;
                    cout<<"Nombre cambiado correctamente a "<< nombre_completo << "; Dale a cualquier tecla para verificarlo!"<<endl;
                }
                if (numero == 3)
                {
                    cout<<"INTRODUCE EL NUEVO DNI"<<endl;
                    int dni_nuevo;
                    cin >> dni_nuevo;
                    while (dni_nuevo < 10000000 || dni_nuevo > 99999999)
                    {
                        cout << "DNI introducido incorrectamente, tiene que ser un numero de 8 digitos exactamente, vuelve a intentarlo" << endl;
                        cin >> dni_nuevo;
                    }
                    t.DNI = dni_nuevo;
                    cout<<"DNI cambiado correctamente a "<< dni_nuevo << "; Dale a cualquier tecla para verificarlo!"<<endl;

                }
                system("Pause");
                ArbolPrincipal.PreOrden(sacarDatosModificables);
                system("Pause");
                break;
            }

        }//FINAL CASO 2
        case 3:
        {
            ArbolPrincipal.PreOrden(sacarDatosModificables);
            cout<<"La cantidad actual de registros disponibles son: "<<ArbolPrincipal.NumeroNodos()<<endl;
            cout<<"Introduce el PNR del registro que quieras borrar"<<endl;
            string pnr_nuevo;
            cin>>pnr_nuevo;
            while (ArbolPrincipal.Buscar(pnr_nuevo) == false)
            {
                cout << "PNR NO ENCONTRADO, PRUEBA A ESCRIBIRLO CORRECTAMENTE" << endl;
                cin >> pnr_nuevo;
            }

            //SI EL PNR EXISTE EN EL ARBOL
            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                ImprimirTarjeta(t);
                cout<<"Escribe 'si' para confirmar que quieres borrar el pasajero con PNR: "<<t.PNR<<endl;
                string decision;
                cin>>decision;
                if (decision == "si")
                {
                    ArbolPrincipal.Borrar(t);
                    ArbolPrincipal.PreOrden(sacarDatosModificables);
                    cout<<"Eliminacion realizada correctamente, ahora tenemos un total de "<<ArbolPrincipal.NumeroNodos()<<" pasajeros almacenados."<<endl;
                }
                if (decision != "si")
                {
                    cout<<"No hemos recibido la confirmacion, prueba a volver a escribir 'si' para el borrado o escribe 'no' para cancelarlo."<<endl;
                    string decisionfinal;
                    cin>>decisionfinal;
                    while (decisionfinal != "si" && decisionfinal != "no")
                    {
                        cout<<"No tenemos la respuesta clara... Vuelve a intentarlo"<<endl;
                        cin>>decisionfinal;
                    }
                    if (decisionfinal == "si")
                    {
                        ArbolPrincipal.Borrar(t);
                        ArbolPrincipal.PreOrden(sacarDatosModificables);
                        cout<<"Eliminacion realizada correctamente, ahora tenemos un total de "<<ArbolPrincipal.NumeroNodos()<<" pasajeros almacenados."<<endl;
                    }
                    if (decisionfinal == "no")
                    {
                        cout<<"Se cancela el borrado, dale a cualquier tecla para volver a la pantalla inicial"<<endl;
                    }
                }
            }
            system("Pause");
            break;
        }//FINAL CASO 3
        case 4:
        {
            //INTRODUCCION DEL PNR
            cout << "INTRODUZCA PNR" << std::endl;
            string pnr_nuevo;
            cin >> pnr_nuevo;
            //
            bool tiene_letra = false;
            bool tiene_numero = false;

            for (char c : pnr_nuevo)
            {
                if (isalpha(c))
                {
                    tiene_letra = true;
                }
                else if (isdigit(c))
                {
                    tiene_numero = true;
                }
            }

            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero || ArbolPrincipal.Buscar(pnr_nuevo) == false)
            {
                if (pnr_nuevo.length() != 6)
                {
                    cout << "PNR debe tener exactamente 6 caracteres." << endl;
                }
                else if (!tiene_letra || !tiene_numero)
                {
                    cout << "PNR debe contener al menos una letra y un numero." << endl;
                }
                else if (ArbolPrincipal.Buscar(pnr_nuevo) == false)
                {
                    cout << "PNR no encontrado en el sistema." << endl;
                }

                cout << "Intentelo de nuevo." << endl;
                cin >> pnr_nuevo;

                tiene_letra = false;
                tiene_numero = false;

                for (char c : pnr_nuevo)
                {
                    if (isalpha(c))
                    {
                        tiene_letra = true;
                    }
                    else if (isdigit(c))
                    {
                        tiene_numero = true;
                    }
                }
            }


            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                ImprimirTarjeta(t);
                system("Pause");
                break;
            }

        }//FINAL CASO 4
        case 5:
        {

            //INTRODUCCION DEL PNR
            cout << "INTRODUZCA PNR" << std::endl;
            string pnr_nuevo;
            cin >> pnr_nuevo;
            //
            bool tiene_letra = false;
            bool tiene_numero = false;

            for (char c : pnr_nuevo)
            {
                if (isalpha(c))
                {
                    tiene_letra = true;
                }
                else if (isdigit(c))
                {
                    tiene_numero = true;
                }
            }

            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero )
            {
                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
                cin >> pnr_nuevo;

                tiene_letra = false;
                tiene_numero = false;

                for (char c : pnr_nuevo)
                {
                    if (isalpha(c))
                    {
                        tiene_letra = true;
                    }
                    else if (isdigit(c))
                    {
                        tiene_numero = true;
                    }
                }
            }
            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                t.l_equipaje->recorrerLista();
                system("Pause");
                break;
            }
        }
        case 6:
        {
            //INTRODUCCION DEL PNR
            cout << "INTRODUZCA PNR" << std::endl;
            string pnr_nuevo;
            cin >> pnr_nuevo;
            //
            bool tiene_letra = false;
            bool tiene_numero = false;

            for (char c : pnr_nuevo)
            {
                if (isalpha(c))
                {
                    tiene_letra = true;
                }
                else if (isdigit(c))
                {
                    tiene_numero = true;
                }
            }

            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero )
            {
                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
                cin >> pnr_nuevo;

                tiene_letra = false;
                tiene_numero = false;

                for (char c : pnr_nuevo)
                {
                    if (isalpha(c))
                    {
                        tiene_letra = true;
                    }
                    else if (isdigit(c))
                    {
                        tiene_numero = true;
                    }
                }
            }
            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                Bulto bultoaintroducir;
                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                t.l_equipaje->recorrerLista();
                if (t.l_equipaje->cantidad >=5)
                {
                    cout<<"El pasajero con PNR "<< pnr_nuevo <<" ya tiene el maximo de "<< t.l_equipaje->cantidad <<" bultos, lo sentimos pero no podemos crearle uno nuevo"<<endl;
                    system("Pause");
                    break;
                }
                cout<<"El pasajero con PNR "<< pnr_nuevo <<" tiene ahora mismo "<< t.l_equipaje->cantidad <<" bultos"<<endl;

                bultoaintroducir.ID_Bulto = (t.l_equipaje->cantidad) + 1;
                cout<<"ASIGNADO IDENTIFICADOR DE BULTO: "<<bultoaintroducir.ID_Bulto<<endl;


                int tipo_bulto;
                cout<<"Introduce el numero del tipo de bulto entre estos 3 posibles: [1.MOCHILA,2.MALETA,3.ACCESORIO PERSONAL]"<<endl;
                cin >> tipo_bulto;
                while(tipo_bulto != 1 && tipo_bulto != 2 && tipo_bulto != 3)
                {
                    cout<<"Introduccion incorrecta, introduce un numero entre el 1 y el 3 para elegir el tipo que quieras"<<endl;
                    cin >> tipo_bulto;
                }
                if (tipo_bulto == 1)
                {
                    bultoaintroducir.Tipo = "MOCHILA";
                    float peso_bulto;
                    cout<<"Introduce el peso de tu mochila, no puede pasar de 5 kilos"<<endl;
                    cin >> peso_bulto;
                    while (peso_bulto <0 || peso_bulto >5)
                    {
                        cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                        cin >> peso_bulto;
                    }
                    bultoaintroducir.Peso = peso_bulto;
                    t.l_equipaje->insertarNodo(bultoaintroducir);
                }
                if (tipo_bulto == 2)
                {
                    bultoaintroducir.Tipo = "MALETA";
                    float peso_bulto;
                    cout<<"Introduce el peso de tu maleta, no puede pasar de 15 kilos"<<endl;
                    cin >> peso_bulto;
                    while (peso_bulto <0 || peso_bulto >15)
                    {
                        cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                        cin >> peso_bulto;
                    }
                    bultoaintroducir.Peso = peso_bulto;
                    t.l_equipaje->insertarNodo(bultoaintroducir);
                }
                if (tipo_bulto == 3)
                {
                    bultoaintroducir.Tipo = "ACCESORIO PERSONAL";
                    float peso_bulto;
                    cout<<"Introduce el peso total de tus accesorios personales, no pueden pasar de 5 kilos"<<endl;
                    cin >> peso_bulto;
                    while (peso_bulto <0 || peso_bulto >6)
                    {
                        cout<<"Peso no permitido, vuelve a introducir el peso"<<endl;
                        cin >> peso_bulto;
                    }
                    bultoaintroducir.Peso = peso_bulto;
                    t.l_equipaje->insertarNodo(bultoaintroducir);
                }
                t.l_equipaje->recorrerLista();
                cout<<"Bulto numero "<<bultoaintroducir.ID_Bulto<<" correctamente insertado."<<endl;
                system("Pause");
                break;
            }
        }//FINAL CASO 6
        case 7:
        {
            //INTRODUCCION DEL PNR
            cout << "INTRODUZCA PNR" << std::endl;
            string pnr_nuevo;
            cin >> pnr_nuevo;
            //
            bool tiene_letra = false;
            bool tiene_numero = false;

            for (char c : pnr_nuevo)
            {
                if (isalpha(c))
                {
                    tiene_letra = true;
                }
                else if (isdigit(c))
                {
                    tiene_numero = true;
                }
            }

            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero)
            {
                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
                cin >> pnr_nuevo;

                tiene_letra = false;
                tiene_numero = false;

                for (char c : pnr_nuevo)
                {
                    if (isalpha(c))
                    {
                        tiene_letra = true;
                    }
                    else if (isdigit(c))
                    {
                        tiene_numero = true;
                    }
                }
            }
            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
            {
                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
                t.l_equipaje->recorrerLista();
                cout<<"Introduce el ID del bulto que desees borrar."<<endl;
                int id_borrar;
                cin>>id_borrar;
                while (t.l_equipaje->buscarBulto(id_borrar) == false)
                {
                    cout<<"No existe el bulto, vuelve a probar"<<endl;
                    cin>>id_borrar;
                }
                if (t.l_equipaje->buscarBulto(id_borrar) == true)
                {
                    Bulto& BultoBuscado = t.l_equipaje->apuntarBulto(id_borrar);
                    cout<<"Escribe 'si' si quieres confirmar el borrado del bulto "<< BultoBuscado.ID_Bulto<<endl;
                    string decision;
                    cin>>decision;
                    if (decision == "si")
                    {
                        t.l_equipaje->borrarNodo(BultoBuscado);
                        t.l_equipaje->recorrerLista();
                    }
                }
            }
            system("Pause");
            break;
        }//FINAL CASO 7
        case 8://DEBUG
        {
//            //INTRODUCCION DEL PNR
//            cout << "INTRODUZCA PNR" << std::endl;
//            string pnr_nuevo;
//            cin >> pnr_nuevo;
//            bool tiene_letra = false;
//            bool tiene_numero = false;
//
//            for (char c : pnr_nuevo)
//            {
//                if (isalpha(c))
//                {
//                    tiene_letra = true;
//                }
//                else if (isdigit(c))
//                {
//                    tiene_numero = true;
//                }
//            }
//
//            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero)
//            {
//                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
//                cin >> pnr_nuevo;
//
//                tiene_letra = false;
//                tiene_numero = false;
//
//                for (char c : pnr_nuevo)
//                {
//                    if (isalpha(c))
//                    {
//                        tiene_letra = true;
//                    }
//                    else if (isdigit(c))
//                    {
//                        tiene_numero = true;
//                    }
//                }
//            }
//            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
//            {
//                TarjetaEmbarque& t = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
//                t.l_equipaje->recorrerLista();
//                cout<<"Introduce el ID del bulto que desees modificar."<<endl;
//                int id_modificar;
//                cin>>id_modificar;
//                while (t.l_equipaje->buscarBulto(id_modificar) == false)
//                {
//                    cout<<"No existe el bulto, vuelve a probar"<<endl;
//                    cin>>id_modificar;
//                }
//                if (t.l_equipaje->buscarBulto(id_modificar) == true)
//                {
//                    Bulto& BultoBuscado = t.l_equipaje->apuntarBulto(id_modificar);
//                    cout<<"Escribe dependiendo del dato que quieras cambiar: [1.ID del Bulto ; 2.TIPO DEL BULTO ; 3.PESO DEL BULTO] "<< BultoBuscado.ID_Bulto<<endl;
//                    int decision;
//                    cin>>decision;
//                    if (decision == 1)
//                    {
//                        cout<<"Introduce el nuevo identificador del bulto "<< BultoBuscado.ID_Bulto<<endl;
//                        float nuevo_ID;
//                        cin>>nuevo_ID;
//                        while (nuevo_ID<0 || nuevo_ID > 5 || !isalnum(nuevo_ID))
//                        {
//                            cout<<"Dato no coherente, recuerda que tiene que ser un numero del 1 al 5"<<endl;
//                            cin>>nuevo_ID;
//                        }
//                        BultoBuscado.ID_Bulto = nuevo_ID;
//                        ImprimirBulto(BultoBuscado);
//                        cout<<"Cambio realizado, se puede comprobar arriba el nuevo identificador de bulto"<<endl;
//                    }
//                    if (decision == 2)
//                    {
//                        cout<<"Introduce el nuevo tipo del bulto "<< BultoBuscado.ID_Bulto<<" [1.MOCHILA, 2.MALETA, 3.ACCESORIO PERSONAL]"<<endl;
//                        int nuevo_tipo;
//                        cin>>nuevo_tipo;
//                        while (nuevo_tipo <0 || nuevo_tipo >3)
//                        {
//                            cout<<"No hemos pillado bien la solicitud, vuelve a intentarlo: [1.MOCHILA, 2.MALETA, 3.ACCESORIO PERSONAL]"<<endl;
//                            cin>>nuevo_tipo;
//                        }
//                        if (nuevo_tipo == 1)
//                        {
//                            BultoBuscado.Tipo = "MOCHILA";
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo tipo de bulto"<<endl;
//                        }
//                        if (nuevo_tipo == 2)
//                        {
//                            BultoBuscado.Tipo = "MALETA";
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo tipo de bulto"<<endl;
//                        }
//                        if (nuevo_tipo == 3)
//                        {
//                            BultoBuscado.Tipo = "ACCESORIO PERSONAL";
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo tipo de bulto"<<endl;
//                        }
//                    }
//                    if (decision == 3)
//                    {
//                        if (BultoBuscado.Tipo == "MOCHILA")
//                        {
//                            cout<<"COMO ES UNA MOCHILA, EL NUEVO PESO TIENE QUE ESTAR ENTRE 1 Y 5 KILOS"<<endl;
//                            float peso_nuevo;
//                            cin>> peso_nuevo;
//                            while (peso_nuevo < 1 || peso_nuevo > 5)
//                            {
//                                cout<<"DATO NO CUMPLE LOS CRITERIOS PEDIDOS, VUELVE A INTENTARLO"<<endl;
//                                cin>> peso_nuevo;
//                            }
//                            BultoBuscado.Peso = peso_nuevo;
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo peso"<<endl;
//                        }
//                        if (BultoBuscado.Tipo == "MALETA")
//                        {
//                            cout<<"COMO ES UNA MALETA, EL NUEVO PESO TIENE QUE ESTAR ENTRE 9 Y 21 KILOS"<<endl;
//                            float peso_nuevo;
//                            cin>> peso_nuevo;
//                            while (peso_nuevo < 9 || peso_nuevo > 21)
//                            {
//                                cout<<"DATO NO CUMPLE LOS CRITERIOS PEDIDOS, VUELVE A INTENTARLO"<<endl;
//                                cin>> peso_nuevo;
//                            }
//                            BultoBuscado.Peso = peso_nuevo;
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo peso"<<endl;
//                        }
//                        if (BultoBuscado.Tipo == "ACCESORIO PERSONAL")
//                        {
//                            cout<<"COMO SON ACCESORIOS PERSONALES, EL NUEVO PESO TIENE QUE ESTAR ENTRE 1 Y 7 KILOS"<<endl;
//                            float peso_nuevo;
//                            cin>> peso_nuevo;
//                            while (peso_nuevo < 1 || peso_nuevo > 7)
//                            {
//                                cout<<"DATO NO CUMPLE LOS CRITERIOS PEDIDOS, VUELVE A INTENTARLO"<<endl;
//                                cin>> peso_nuevo;
//                            }
//                            BultoBuscado.Peso = peso_nuevo;
//                            ImprimirBulto(BultoBuscado);
//                            cout<<"Cambio realizado, se puede comprobar arriba el nuevo peso"<<endl;
//                        }
//
//
//                    }
//
//                }
//            }
//            system("Pause");
//            break;
        }//FINAL CASO 8
        case 9://DEBUG
        {
//            //INTRODUCCION DEL PNR
//            cout << "INTRODUZCA PNR DEL PASAJERO AL QUE QUIERES QUITARLE EL BULTO" << std::endl;
//            string pnr_nuevo;
//            cin >> pnr_nuevo;
//            //
//            bool tiene_letra = false;
//            bool tiene_numero = false;
//
//            for (char c : pnr_nuevo)
//            {
//                if (isalpha(c))
//                {
//                    tiene_letra = true;
//                }
//                else if (isdigit(c))
//                {
//                    tiene_numero = true;
//                }
//            }
//
//            while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero)
//            {
//                cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
//                cin >> pnr_nuevo;
//
//                tiene_letra = false;
//                tiene_numero = false;
//
//                for (char c : pnr_nuevo)
//                {
//                    if (isalpha(c))
//                    {
//                        tiene_letra = true;
//                    }
//                    else if (isdigit(c))
//                    {
//                        tiene_numero = true;
//                    }
//                }
//            }
//            if (ArbolPrincipal.Buscar(pnr_nuevo) == true)
//            {
//                TarjetaEmbarque& t_envia = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
//                Bulto BultoAux;
//                t_envia.l_equipaje->recorrerLista();
//                cout<<"Introduce el ID del bulto que quieres transferir"<<endl;
//                int id_modificar;
//                cin>>id_modificar;
//                while (t_envia.l_equipaje->buscarBulto(id_modificar) == false)
//                {
//                    cout<<"No existe el bulto, vuelve a probar"<<endl;
//                    cin>>id_modificar;
//                }
//                if (t_envia.l_equipaje->buscarBulto(id_modificar) == true)
//                {
//                    Bulto& BultoBuscado = t_envia.l_equipaje->apuntarBulto(id_modificar);
//                    BultoAux.ID_Bulto = BultoBuscado.ID_Bulto;
//                    BultoAux.Tipo = BultoBuscado.Tipo;
//                    BultoAux.Peso = BultoBuscado.Peso;
//                    //INTRODUCCION DEL PNR DEL SEGUNDO PASAJERO QUE VA A RECIBIR EL BULTO
//                    cout << "INTRODUZCA PNR" << std::endl;
//                    string pnr_nuevo;
//                    cin >> pnr_nuevo;
//                    bool tiene_letra = false;
//                    bool tiene_numero = false;
//
//                    for (char c : pnr_nuevo)
//                    {
//                        if (isalpha(c))
//                        {
//                            tiene_letra = true;
//                        }
//                        else if (isdigit(c))
//                        {
//                            tiene_numero = true;
//                        }
//                    }
//
//                    while (pnr_nuevo.length() != 6 || !tiene_letra || !tiene_numero)
//                    {
//                        cout << "PNR debe tener exactamente 6 caracteres y contener al menos una letra y un numero. Intentelo de nuevo." <<endl;
//                        cin >> pnr_nuevo;
//
//                        tiene_letra = false;
//                        tiene_numero = false;
//
//                        for (char c : pnr_nuevo)
//                        {
//                            if (isalpha(c))
//                            {
//                                tiene_letra = true;
//                            }
//                            else if (isdigit(c))
//                            {
//                                tiene_numero = true;
//                            }
//                        }
//                    }
//                    if (ArbolPrincipal.Buscar(pnr_nuevo) == true){
//                        TarjetaEmbarque& t_recibe = ArbolPrincipal.ApuntarTarjeta(pnr_nuevo);
//                        ImprimirTarjeta(t_recibe);
//                        t_recibe.l_equipaje->recorrerLista();
//                        if (t_recibe.l_equipaje ->cantidad >= 5){
//                            cout<<"Este pasajero ya tiene el maximo de 5 bultos por lo que no se le puede asignar otro"<<endl;
//                            system("Pause");
//                            break;
//                        }
//                        else {
//                            cout<<"Escribe 'si' para confirmar que quieres realizar el cambio del bulto desde el usuario con PNR:"<<t_envia.PNR<<" al usuario con PNR: "<<t_recibe.PNR<<endl;
//                            string decision;
//                            cin>>decision;
//                            while (decision != "si"){
//                                cout<<"No hemos recibido correctamente tu respuesta. Vuelve a intentarlo. Recuerda que el formato es 'si'"<<endl;
//                                cin>>decision;
//                            }
//                            t_recibe.l_equipaje->insertarNodo(BultoAux);
//                            ImprimirTarjeta(t_recibe);
//                            t_recibe.l_equipaje->recorrerLista();
//                            cout<<"El nuevo bulto ha sido transferido correctamente"<<endl;
//                        }
//                    }
//                }
//            }
//            system("Pause");
//            break;
        }//FINAL CASO 9
        }//SWITCH
    }//DO
    while(eleccion!= 0);


}//FINAL MAIN
