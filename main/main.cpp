#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

class CaracterNodo {
	
	public:
		char caracter;
		int pos;
		CaracterNodo* next;
		
		CaracterNodo(char caracterP, int posP){
			caracter = caracterP;
			pos = posP;
			next = NULL;
		} // constructor
}; // fin clase

class ListaCaracterNodo{
	private:
		CaracterNodo* head;
		
	public:	
	
		ListaCaracterNodo () {
			
		} // constructor
		void agregarCaracter(char caracterP, int posP){
			
			CaracterNodo* caracter = new CaracterNodo(caracterP, posP);
        	if (head == NULL) {
            	head = caracter;
            	return;
        	} // if
        	CaracterNodo* temp = head;
        	while (temp->next != NULL) {
            	temp = temp->next;
        	} // while
        	temp->next = caracter;
		} // agregarCaracter
		
		CaracterNodo* buscarCaracter(int posB){
			if (head->pos == posB) {
            	return head;           
        	} // if
        	CaracterNodo* prev = head;
        	CaracterNodo* curr = head->next;
        	while (curr != NULL && curr->pos != posB) {
            	prev = curr;
            	curr = curr->next;
        	} // while
        	if (curr != NULL) {
            	return curr;
        	} // if
		} // buscarCaracter
}; // fin clase

class NodoAVL {
	public:
		// atributos
	
	    string palabra; //palabra que va tener el nodo
	    int* posiciones; //Arreglo dinámico para almacenar las posiciones de la palabra en el texto
	    int num_posiciones;//Número de posiciones almacenadas en el arreglo
	    ListaCaracterNodo* listaCaracteres;
	    // propio del arbol
	    int altura; //altura del nodo en el arbol
	    NodoAVL* izquierda;//puntero al nodo hijo izquierdo
	    NodoAVL* derecha;//puntero al nodo hijo derecho

    NodoAVL(string palabra, int posicion) { //constructor que recibe la palabra y la posicion
        this->palabra = palabra;//inicializa la palabra
        
        this->posiciones = new int[100]; // Máximo de 100 posiciones por palabra
        this->posiciones[0] = posicion;//almacena la primer posicion
        
        this->num_posiciones = 1;//inicializa el contador de posiciones
        this->altura = 1;//inicializa la altura
        this->izquierda = NULL;
        this->derecha = NULL;
        
        listaCaracteres = NULL;
    } // constructor

    ~NodoAVL() {
        delete[] posiciones; // Libera la memoria del arreglo de posiciones
    } // destructor

	// Método para agregar una nueva posición al arreglo de posiciones
    void agregarPosicion(int posicion) {
        posiciones[num_posiciones++] = posicion; // Agrega la posición y actualiza el contador
    } // agregarPosicion
}; // Nodo Arbol

class ArbolAVL {
	public:
	int total;
    NodoAVL* raiz; // Puntero a la raiz del arbol

    // Constructor del arbol AVL
    ArbolAVL() : raiz(NULL) {}

    // Metodo para obtener la altura de un nodo
    int altura(NodoAVL* nodo) {
        return nodo ? nodo->altura : 0; // Devuelve la altura del nodo, o 0 si el nodo es nullptr
    }

    // Método para obtener el factor de balance de un nodo
    int obtenerBalance(NodoAVL* nodo) {
        return nodo ? altura(nodo->izquierda) - altura(nodo->derecha) : 0; // Calcula y devuelve el balance del nodo
    }

    // Método para realizar una rotación derecha
    NodoAVL* rotarDerecha(NodoAVL* y) {
        NodoAVL* x = y->izquierda; // Asigna el hijo izquierdo de y a x
        NodoAVL* T2 = x->derecha; // Almacena el subarbol derecho de x en T2
        x->derecha = y; // Realiza la rotacion
        y->izquierda = T2; // Ajusta el subarbol izquierdo de y
        y->altura = max(altura(y->izquierda), altura(y->derecha)) + 1; // Actualiza la altura de y
        x->altura = max(altura(x->izquierda), altura(x->derecha)) + 1; // Actualiza la altura de x
        return x; // Devuelve el nuevo nodo raiz
    }//rotarDerecha

    // Método para realizar una rotacion izquierda
    NodoAVL* rotarIzquierda(NodoAVL* x) {
        NodoAVL* y = x->derecha; // Asigna el hijo derecho de x a y
        NodoAVL* T2 = y->izquierda; // Almacena el subarbol izquierdo de y en T2
        y->izquierda = x; // Realiza la rotacion
        x->derecha = T2; // Ajusta el subárbol derecho de x
        x->altura = max(altura(x->izquierda), altura(x->derecha)) + 1; // Actualiza la altura de x
        y->altura = max(altura(y->izquierda), altura(y->derecha)) + 1; // Actualiza la altura de y
        return y; // Devuelve el nuevo nodo raiz
    }//rotarIzquierda

    // Metodo para insertar una nueva palabra en el arbol AVL
    NodoAVL* insertar(NodoAVL* nodo, string palabra, int posicion) {
        // Caso base si el nodo es nulo, crea un nuevo nodo
        if (!nodo)
            return new NodoAVL(palabra, posicion);

        // Insercion recursiva inserta la palabra en el subarbol izquierdo o derecho segun corresponda
        if (palabra < nodo->palabra)
            nodo->izquierda = insertar(nodo->izquierda, palabra, posicion);
        else if (palabra > nodo->palabra)
            nodo->derecha = insertar(nodo->derecha, palabra, posicion);
        else {//Si la palabra ya existe, agrega la posicion al arreglo de posiciones
            nodo->agregarPosicion(posicion);
            return nodo;
        }

        //Actualiza la altura del nodo actual
        nodo->altura = 1 + max(altura(nodo->izquierda), altura(nodo->derecha));

        //Calcula el factor de balance del nodo
        int balance = obtenerBalance(nodo);

        //Realiza rotaciones para balancear el arbol si es necesario
        if (balance > 1 && palabra < nodo->izquierda->palabra)
            return rotarDerecha(nodo);
        if (balance < -1 && palabra > nodo->derecha->palabra)
            return rotarIzquierda(nodo);
        if (balance > 1 && palabra > nodo->izquierda->palabra) {
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
            return rotarDerecha(nodo);
        }
        if (balance < -1 && palabra < nodo->derecha->palabra) {
            nodo->derecha = rotarDerecha(nodo->derecha);
            return rotarIzquierda(nodo);
        }

        // Devuelve el nodo
        return nodo;
    }//insertar

    //Metodo para buscar una palabra en el arbol AVL
    NodoAVL* buscar(NodoAVL* nodo, string palabra) {
        // Caso base si el nodo es nulo o la palabra del nodo es igual a la palabra buscada, devuelve el nodo
        if (!nodo || nodo->palabra == palabra)
            return nodo;

        // Busqueda recursiva busca la palabra en el subarbol izquierdo o derecho segun corresponda
        if (nodo->palabra < palabra)
            return buscar(nodo->derecha, palabra);
        return buscar(nodo->izquierda, palabra);
    }//buscar

	void buscarPalabra(string palabra){
    	NodoAVL* nodo = buscar(raiz,palabra); // llama al metodo de busqueda pasando por parametro la raiz y la palabra
    	 if(nodo == NULL){
    	 	cout<<"Palabra no encontrada"<<endl; // sino la encuentra muestra este mensaje
		 }else {
		 	cout<<"Palabra encontrada: "<<nodo->palabra<<endl;
		 	for(int i = 0; i < nodo->num_posiciones; i++){
		 		cout<<"Posiciones de la palabra: "<<nodo->posiciones[i]<<endl; // recorremos todos los nodos buscando la palabra
			 } // for
			 cout<<"Altura del nodo: "<< nodo->altura<<endl;
		 } // if
		 cout<<endl;
	} // buscarPalabra
	
    void recorridoPreOrden(NodoAVL* raiz) {
	    if (raiz) {// Verifica si el nodo actual no es nulo
	        cout << raiz->palabra << ": ";// Imprime la palabra almacenada en el nodo actual
	        for (int i = 0; i < raiz->num_posiciones; i++) {// Itera a traves del arreglo de posiciones del nodo actual  
	            cout << raiz->posiciones[i] << " ";//Imprime cada posicion seguida de un espacio
	        } //for
	        cout << endl;// Imprime un salto de linea al final de las posiciones
	        recorridoPreOrden(raiz->izquierda);// Llama recursivamente al metodo para el subarbol izquierdo
	        recorridoPreOrden(raiz->derecha);// Llama recursivamente al metodo para el subarbol derecho
	    } // if
	} //recorridoPreOrden


    void guardarArbol(NodoAVL* raiz, ofstream& archivo) {
    
	    if (raiz) {// Verifica si el nodo actual no es nulo
	        archivo << raiz->palabra << " ";// Escribe la palabra almacenada en el nodo actual en el archivo, seguida de un espacio
	        for (int i = 0; i < raiz->num_posiciones; i++) { // Itera a traves del arreglo de posiciones del nodo actual
	            archivo << raiz->posiciones[i] << " ";// Escribe cada posicion en el archivo seguida de un espacio
	        } //for
	        archivo << endl;// Escribe un salto de linea al final de las posiciones para este nodo
	        guardarArbol(raiz->izquierda, archivo);// Llama recursivamente al metodo para guardar el subarbol izquierdo
	        guardarArbol(raiz->derecha, archivo);// Llama recursivamente a al metodo para guardar el subarbol derecho
	    } //if
	} //guardarArbol

	void cargarArbol(ifstream& archivo) {
	    string linea;
	    while (getline(archivo, linea)) {// Lee el archivo linea por linea
	        istringstream iss(linea);// Crea un objeto istringstream a partir de la linea leida
	        string palabra;
	        // Lee la palabra de la linea
	        iss >> palabra;
	        int posicion;
	        // Lee las posiciones restantes de la linea
	        while (iss >> posicion) {
	            raiz = insertar(raiz, palabra, posicion);// Inserta la palabra y su posicion en el arbol
	        } //while
	    } //while
	} //cargarArbol
    
    string mostrarTextoCompleto() {
    	string textoCompleto;
    	for(int i = 0; i < total; i++){
    		concatenarTexto(raiz,i,textoCompleto);
		}
    	return textoCompleto;
	} // mostrarTextoCompleto
	
	void concatenarTexto(NodoAVL* raiz, int ite, string& textoCompleto) {
        if (raiz) {
            for (int i = 0; i < raiz->num_posiciones; i++){
            	if(raiz->posiciones[i] == ite) // compara para encontrar los nodos en orden
					textoCompleto += raiz->palabra += " "; // agrega a un string todo lo que recupero de todos los nodos
			} // for
	        concatenarTexto(raiz->izquierda,ite,textoCompleto); // hacemos la misma busqueda del lado izquierdo
	        concatenarTexto(raiz->derecha,ite,textoCompleto); // hacemos la misma busqueda del lado derecha
        } // if
    } // concatenarTexto
    
    void validarPalabra(string palabra){
    	if(!palabra.empty() && (palabra[palabra.size() - 1] == ',' || palabra[palabra.size() - 1] == '.')){
    		
		} // if
	} // validarPalabra
}; // Arbol AVL



int main(int argc, char** argv) {
	ArbolAVL arbol;
    string rutaArchivo;

    cout << "Ingrese la ruta del archivo de texto: ";
    cin >> rutaArchivo;
	rutaArchivo += ".txt";
	
    ifstream archivoEntrada(rutaArchivo.c_str());
    if (!archivoEntrada) {
        cerr << "Error al abrir el archivo: " << rutaArchivo << endl;
        return 1;
    } // if

    string palabra;
    int posicion = 0;

    // Leer palabras del archivo y construir el árbol AVL
    while (archivoEntrada >> palabra) {
    	arbol.validarPalabra(palabra);
        arbol.raiz = arbol.insertar(arbol.raiz, palabra, posicion+1);
        posicion++;
    }
    archivoEntrada.close();

	// Buscar una palabra
	string palabraABuscar;

    cout << "Ingrese la palabra que desea buscar: ";
    cin >> palabraABuscar;
    arbol.buscarPalabra(palabraABuscar);
    
    // Mostrar el árbol en recorrido preorden
    cout << "Recorrido preorden del árbol AVL:" << endl;
    arbol.recorridoPreOrden(arbol.raiz);

	cout<<arbol.mostrarTextoCompleto()<<endl;

	cout<<"Arbol del archivo"<<endl;
	
    // Guardar el árbol en un archivo
    ofstream archivoSalida("arbol_avl.txt");
    arbol.guardarArbol(arbol.raiz, archivoSalida);
    archivoSalida.close();

    // Cargar el árbol desde un archivo
    ArbolAVL nuevoArbol;
    ifstream archivoEntradaNuevo("arbol_avl.txt");
    nuevoArbol.cargarArbol(archivoEntradaNuevo);
    archivoEntradaNuevo.close();

    // Mostrar el árbol cargado en recorrido preorden
    cout << "Recorrido preorden del arbol AVL cargado:" << endl;
    nuevoArbol.recorridoPreOrden(nuevoArbol.raiz);

    return 0;
} // main
