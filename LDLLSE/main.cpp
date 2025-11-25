#include <iostream>
#include <string>
using namespace std;

template<class T>
class LDLLSE;

template<class T>
class nodo{
private:
    T data;
    nodo<T>* sig;
    nodo<T>* ant;
public:
    nodo():sig(nullptr), ant(nullptr){}
    friend class LDLLSE<T>;
    T& getData() { return data; }
    nodo<T>* getSig() { return sig; }
};

template<class T>
class LDLLSE{
private:
    nodo<T>* ancla;
public:
    LDLLSE(): ancla(nullptr){}
    bool vacia()const;
    nodo<T>* primero()const;
    nodo<T>* ultimo()const;
    nodo<T>* anterior(nodo<T>*)const;
    nodo<T>* siguiente(nodo<T>*)const;
    nodo<T>* localiza(T)const;
    T recupera(nodo<T>*)const;
    void imprime()const;
    void anula();
    void inserta(nodo<T>* pos);
    void elimina(nodo<T>* pos);
};


//metodos
template<class T>
bool LDLLSE<T>::vacia()const{
    return ancla == nullptr;
}

template<class T>
nodo<T>* LDLLSE<T>::primero()const{
    return ancla;
}

template<class T>
nodo<T>* LDLLSE<T>::ultimo()const{
    if(vacia())
        return nullptr;

    nodo<T>* aux = ancla;
    while(aux->sig != nullptr)
        aux = aux->sig;
    return aux;
}

template<class T>
nodo<T>* LDLLSE<T>::anterior(nodo<T>* pos)const{
    if(vacia() || pos == nullptr)
        return nullptr;
    return pos->ant;
}

template<class T>
nodo<T>* LDLLSE<T>::siguiente(nodo<T>* pos)const{
    if(vacia() || pos == nullptr)
        return nullptr;
    return pos->sig;
}

template<class T>
nodo<T>* LDLLSE<T>::localiza(T elem)const{
    nodo<T>* aux = ancla;
    while(aux != nullptr && !(aux->data == elem))
        aux = aux->sig;
    return aux;
}

template<class T>
T LDLLSE<T>::recupera(nodo<T>* pos)const{
    if(vacia() || pos == nullptr)
        throw runtime_error("Posicion inválida");
    return pos->data;
}

template<class T>
void LDLLSE<T>::imprime()const{
    nodo<T>* aux = ancla;
    while(aux != nullptr){
        cout << aux->data << endl;
        aux = aux->sig;
    }
}

template<class T>
void LDLLSE<T>::anula(){
    nodo<T>* aux;
    while(ancla != nullptr){
        aux = ancla;
        ancla = aux->sig;
        delete aux;
    }
}

//metodo inserta
template<class T>
void LDLLSE<T>::inserta(nodo<T>* nuevo){
    if(nuevo == nullptr) return;

    if(ancla == nullptr){  // lista vacía
        nuevo->ant = nullptr;
        nuevo->sig = nullptr;
        ancla = nuevo;
        return;
    }

    nodo<T>* ult = ultimo();  //  insertar  al final
    nuevo->ant = ult;
    nuevo->sig = nullptr;
    ult->sig = nuevo;
}

//metodo elimina

template<class T>
void LDLLSE<T>::elimina(nodo<T>* pos){
    if(vacia() || pos == nullptr)
        return;

    if(pos->ant != nullptr)
        pos->ant->sig = pos->sig;

    if(pos->sig != nullptr)
        pos->sig->ant = pos->ant;

    if(pos == ancla)
        ancla = ancla->sig;

    delete pos;
}

//clase socioclub

class SocioClub {
private:
    int NumeroSocio;
    string Nombre;
    string Domicilio;
    string Telefono;
    int Edad;

public:
    SocioClub() : NumeroSocio(0), Edad(0) {}

    SocioClub(int ns, string nom, string dom, string tel, int ed)
        : NumeroSocio(ns), Nombre(nom), Domicilio(dom), Telefono(tel), Edad(ed) {}

    bool operator==(const SocioClub& otro) const {
        return NumeroSocio == otro.NumeroSocio;
    }

    friend ostream& operator<<(ostream& os, const SocioClub& s) {
        os << "Numero de socio: " << s.NumeroSocio << "\n"
           << "Nombre: " << s.Nombre << "\n"
           << "Domicilio: " << s.Domicilio << "\n"
           << "Telefono: " << s.Telefono << "\n"
           << "Edad: " << s.Edad << "\n";
        return os;
    }

    string getNombre() const { return Nombre; }
    string getDomicilio() const { return Domicilio; }
};

//principal
int main(){
    LDLLSE<SocioClub> lista;
    int opcion;

    do{
        cout << "\n===== MENU CLUB DE SOCIOS =====\n";
        cout << "1. Registrar nuevo socio\n";
        cout << "2. Dar de baja socio\n";
        cout << "3. Reporte de todos los socios\n";
        cout << "4. Buscar socio por nombre y domicilio\n";
        cout << "5. Imprimir lista\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch(opcion){

        case 1:{
    int num, edad;
    string nom, dom, tel;

    cout << "Numero de socio: "; cin >> num;
    cin.ignore();
    cout << "Nombre: "; getline(cin, nom);
    cout << "Domicilio: "; getline(cin, dom);
    cout << "Telefono: "; getline(cin, tel);
    cout << "Edad: "; cin >> edad;

    SocioClub s(num, nom, dom, tel, edad);

    // evitar duplicados
    if(lista.localiza(s) != nullptr){
        cout << "ERROR: ya existe un socio con ese numero.\n";
    }
    else {
        nodo<SocioClub>* nuevo = new nodo<SocioClub>();
        nuevo->getData() = s;

        //nodo<SocioClub>* ult = lista.ultimo();

        lista.inserta(nuevo);


        cout << "Socio agregado.\n";
    }
}
break;

        case 2:{
            int num;
            cout << "Numero de socio a eliminar: ";
            cin >> num;

            SocioClub temp(num, "", "", "", 0);
            nodo<SocioClub>* p = lista.localiza(temp);

            if(p == nullptr)
                cout << "No existe ese socio.\n";
            else{
                lista.elimina(p);
                cout << "Socio eliminado.\n";
            }
        } break;

        case 3:{
            cout << "\n=== REPORTE DE SOCIOS ===\n";
            lista.imprime();
        } break;

        case 4:{
            string nom, dom;
            cin.ignore();
            cout << "Nombre: "; getline(cin, nom);
            cout << "Domicilio: "; getline(cin, dom);

            nodo<SocioClub>* aux = lista.primero();
            bool encontrado = false;

            while(aux != nullptr){
                SocioClub s = aux->getData();
                if(s.getNombre() == nom && s.getDomicilio() == dom){
                    cout << "\nSocio encontrado:\n" << s;
                    encontrado = true;
                }
                aux = aux->getSig();
            }
            if(!encontrado)
                cout << "No se encontro.\n";
        } break;

        case 5:
            lista.imprime();
            break;
        }
    } while(opcion != 0);

    return 0;
}
