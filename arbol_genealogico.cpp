/*
 * ==========================================================================
 *  RETO ABR: "El arbol genealogico de la civilizacion perdida"
 *  Asignatura: Estructura de Datos (Universidad Continental)
 *
 *  Programa que modela un arbol genealogico usando un Arbol Binario de
 *  Busqueda (ABB). La clave de ordenamiento es el ID del miembro:
 *      - IDs menores van al subarbol IZQUIERDO
 *      - IDs mayores van al subarbol DERECHO
 *
 *  Operaciones: insertar, buscar, eliminar, recorridos (inorden, preorden,
 *  postorden), visualizacion del arbol, parentescos, descendencia por
 *  generaciones (hijos, nietos, bisnietos...), ancestros, ancestro comun,
 *  descendiente mas joven, pertenencia a una rama y estadisticas.
 *
 *  Mejoras solicitadas por la docente:
 *    1) Cada vez que se ingresa un miembro, se muestra todo lo registrado.
 *    2) Al seleccionar un nodo se muestran sus hijos, nietos y bisnietos.
 *
 *  Requisitos de la estructura del informe:
 *    - No hay datos predeterminados: todo se registra por teclado.
 *    - Hay que registrar integrantes antes de usar las demas opciones.
 *
 *  Compatible con Dev-C++ (no requiere C++11).
 *  Nota: los mensajes de pantalla van sin tildes para que la consola de
 *  Windows no muestre caracteres extranos.
 * ==========================================================================
 */

#include <iostream>
#include <iomanip>   // setw, left
#include <string>
#include <cctype>    // toupper, isdigit, isspace
#include <vector>    // usado solo para balancear el arbol

using namespace std;

// ==========================================================================
//  1. ESTRUCTURA DEL NODO
// ==========================================================================
struct Nodo
{
    int ID;                  // Clave del ABB (unica y positiva)
    string nombre;           // Nombre del miembro
    string fechaNacimiento;  // Formato dd-mm-aaaa
    string fechaDefuncion;   // Formato dd-mm-aaaa o "no" si sigue vivo
    char sexo;               // 'M' o 'F'
    Nodo* izquierda;         // Subarbol con IDs menores
    Nodo* derecha;           // Subarbol con IDs mayores
};

// ==========================================================================
//  2. FUNCIONES DE VALIDACION Y LECTURA DE DATOS
// ==========================================================================

// Quita espacios al inicio y al final de un texto
string recortar(const string& s)
{
    size_t ini = 0;
    while (ini < s.size() && isspace((unsigned char)s[ini])) ini++;
    size_t fin = s.size();
    while (fin > ini && isspace((unsigned char)s[fin - 1])) fin--;
    return s.substr(ini, fin - ini);
}

// Lee un numero entero. Si el usuario escribe letras, limpia cin y vuelve
// a pedir el dato (evita el bucle infinito del codigo original).
int leerEntero(const string& mensaje)
{
    int valor;
    while (true)
    {
        cout << mensaje;
        if (cin >> valor)
        {
            cin.ignore(10000, '\n');   // descarta el resto de la linea
            return valor;
        }
        cout << "Error: debe ingresar un numero entero.\n";
        cin.clear();                   // limpia el estado de error
        cin.ignore(10000, '\n');       // descarta lo que se escribio mal
    }
}

// Lee un entero positivo (para IDs)
int leerIDPositivo(const string& mensaje)
{
    int id;
    do
    {
        id = leerEntero(mensaje);
        if (id <= 0) cout << "Error: el ID debe ser un numero positivo.\n";
    } while (id <= 0);
    return id;
}

// Lee una linea de texto que no puede quedar vacia (permite espacios)
string leerTextoNoVacio(const string& mensaje)
{
    string texto;
    do
    {
        cout << mensaje;
        getline(cin, texto);
        texto = recortar(texto);
        if (texto.empty()) cout << "Error: este campo no puede estar vacio.\n";
    } while (texto.empty());
    return texto;
}

// Indica si un anio es bisiesto
bool esBisiesto(int anio)
{
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

// Valida que la fecha tenga el formato dd-mm-aaaa y sea una fecha real
bool esFechaValida(const string& f)
{
    if (f.size() != 10 || f[2] != '-' || f[5] != '-') return false;
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)f[i])) return false;
    }
    int dia  = (f[0] - '0') * 10 + (f[1] - '0');
    int mes  = (f[3] - '0') * 10 + (f[4] - '0');
    int anio = (f[6] - '0') * 1000 + (f[7] - '0') * 100 + (f[8] - '0') * 10 + (f[9] - '0');

    if (anio < 1 || mes < 1 || mes > 12 || dia < 1) return false;
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) diasMes[1] = 29;
    return dia <= diasMes[mes - 1];
}

// Convierte dd-mm-aaaa a un numero aaaammdd para poder comparar fechas
// Ejemplo: "15-03-1200" -> 12000315
long fechaANumero(const string& f)
{
    int dia  = (f[0] - '0') * 10 + (f[1] - '0');
    int mes  = (f[3] - '0') * 10 + (f[4] - '0');
    int anio = (f[6] - '0') * 1000 + (f[7] - '0') * 100 + (f[8] - '0') * 10 + (f[9] - '0');
    return (long)anio * 10000 + mes * 100 + dia;
}

// Pasa un texto a minusculas (para aceptar "no", "NO", "No")
string aMinusculas(string s)
{
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

// ==========================================================================
//  3. CREACION DE NODOS E INGRESO DE DATOS
// ==========================================================================
Nodo* crearNodo(int ID, string nombre, string nacimiento, string defuncion, char sexo)
{
    Nodo* nuevo = new Nodo;
    nuevo->ID = ID;
    nuevo->nombre = nombre;
    nuevo->fechaNacimiento = nacimiento;
    nuevo->fechaDefuncion = defuncion;
    nuevo->sexo = sexo;
    nuevo->izquierda = NULL;
    nuevo->derecha = NULL;
    return nuevo;
}

// Busqueda recursiva por ID: O(h), donde h es la altura del arbol
Nodo* buscarPorID(Nodo* raiz, int IDbuscado)
{
    if (raiz == NULL || raiz->ID == IDbuscado)
        return raiz;
    if (IDbuscado < raiz->ID)
        return buscarPorID(raiz->izquierda, IDbuscado);
    else
        return buscarPorID(raiz->derecha, IDbuscado);
}

// Pide por teclado todos los datos de un miembro, validando cada campo.
// Devuelve NULL si el ID ya existe en el arbol.
Nodo* ingresarDatosMiembro(Nodo* raiz)
{
    int id = leerIDPositivo("ID (positivo): ");
    if (buscarPorID(raiz, id) != NULL)
    {
        cout << "Error: ya existe un miembro con el ID " << id << ".\n";
        return NULL;
    }

    string nombre = leerTextoNoVacio("Nombre: ");

    string nacimiento;
    do
    {
        nacimiento = leerTextoNoVacio("Fecha de nacimiento (dd-mm-aaaa): ");
        if (!esFechaValida(nacimiento))
            cout << "Error: fecha invalida. Use el formato dd-mm-aaaa (ej: 05-07-1250).\n";
    } while (!esFechaValida(nacimiento));

    string defuncion;
    bool valida;
    do
    {
        defuncion = leerTextoNoVacio("Fecha de defuncion (dd-mm-aaaa o 'no' si vive): ");
        valida = true;
        if (aMinusculas(defuncion) == "no")
        {
            defuncion = "no";
        }
        else if (!esFechaValida(defuncion))
        {
            cout << "Error: fecha invalida. Use dd-mm-aaaa o escriba 'no'.\n";
            valida = false;
        }
        else if (fechaANumero(defuncion) < fechaANumero(nacimiento))
        {
            cout << "Error: la defuncion no puede ser anterior al nacimiento.\n";
            valida = false;
        }
    } while (!valida);

    char sexo;
    do
    {
        string s = leerTextoNoVacio("Sexo (M/F): ");
        sexo = (char)toupper((unsigned char)s[0]);
        if (s.size() != 1 || (sexo != 'M' && sexo != 'F'))
        {
            cout << "Error: solo se permite M o F.\n";
            sexo = ' ';
        }
    } while (sexo != 'M' && sexo != 'F');

    return crearNodo(id, nombre, nacimiento, defuncion, sexo);
}

// ==========================================================================
//  4. OPERACIONES BASICAS DEL ABB: INSERTAR Y ELIMINAR
// ==========================================================================

// Insercion recursiva respetando la regla del ABB.
// (El control de ID duplicado se hace una sola vez antes de llamar a esta
//  funcion, para no repetir la busqueda en cada nivel de la recursion.)
Nodo* insertar(Nodo* raiz, Nodo* nuevo)
{
    if (raiz == NULL)
        return nuevo;
    if (nuevo->ID < raiz->ID)
        raiz->izquierda = insertar(raiz->izquierda, nuevo);
    else
        raiz->derecha = insertar(raiz->derecha, nuevo);
    return raiz;
}

// Devuelve el nodo con el menor ID de un subarbol (el de mas a la izquierda)
Nodo* minimo(Nodo* raiz)
{
    while (raiz != NULL && raiz->izquierda != NULL)
        raiz = raiz->izquierda;
    return raiz;
}

// Eliminacion recursiva. Contempla los 3 casos del ABB:
//   Caso 1: nodo hoja            -> se borra directamente
//   Caso 2: nodo con un hijo     -> el hijo ocupa su lugar
//   Caso 3: nodo con dos hijos   -> se reemplaza por su sucesor inorden
//                                   (menor ID del subarbol derecho)
// El parametro 'mensajes' indica si se muestra en pantalla que caso se aplico.
Nodo* eliminar(Nodo* raiz, int id, bool& eliminado, bool mensajes)
{
    if (raiz == NULL)
        return NULL;

    if (id < raiz->ID)
        raiz->izquierda = eliminar(raiz->izquierda, id, eliminado, mensajes);
    else if (id > raiz->ID)
        raiz->derecha = eliminar(raiz->derecha, id, eliminado, mensajes);
    else
    {
        // Encontramos el nodo a eliminar
        if (raiz->izquierda == NULL && raiz->derecha == NULL)
        {
            if (mensajes) cout << "Caso 1: el miembro era un nodo hoja (sin hijos).\n";
            delete raiz;
            eliminado = true;
            return NULL;
        }
        if (raiz->izquierda == NULL || raiz->derecha == NULL)
        {
            if (mensajes) cout << "Caso 2: el miembro tenia un solo hijo; el hijo ocupa su lugar.\n";
            Nodo* hijo = (raiz->izquierda != NULL) ? raiz->izquierda : raiz->derecha;
            delete raiz;
            eliminado = true;
            return hijo;
        }
        // Caso 3: dos hijos
        Nodo* sucesor = minimo(raiz->derecha);
        if (mensajes) cout << "Caso 3: el miembro tenia dos hijos; se reemplaza por su sucesor inorden "
             << sucesor->nombre << " (ID " << sucesor->ID << ").\n";
        raiz->ID = sucesor->ID;
        raiz->nombre = sucesor->nombre;
        raiz->fechaNacimiento = sucesor->fechaNacimiento;
        raiz->fechaDefuncion = sucesor->fechaDefuncion;
        raiz->sexo = sucesor->sexo;
        // Se elimina el sucesor de su posicion original (siempre es caso 1 o 2)
        // (sin mensajes, porque es un paso interno)
        bool aux = false;
        raiz->derecha = eliminar(raiz->derecha, raiz->ID, aux, false);
        eliminado = true;
    }
    return raiz;
}

// ==========================================================================
//  5. RECORRIDOS DEL ARBOL
// ==========================================================================
void inorden(Nodo* raiz)    // Izquierda - Raiz - Derecha (IDs ascendentes)
{
    if (raiz != NULL)
    {
        inorden(raiz->izquierda);
        cout << raiz->ID << " - " << raiz->nombre << endl;
        inorden(raiz->derecha);
    }
}

void preorden(Nodo* raiz)   // Raiz - Izquierda - Derecha (de padres a hijos)
{
    if (raiz != NULL)
    {
        cout << raiz->ID << " - " << raiz->nombre << endl;
        preorden(raiz->izquierda);
        preorden(raiz->derecha);
    }
}

void postorden(Nodo* raiz)  // Izquierda - Derecha - Raiz (de hijos a padres)
{
    if (raiz != NULL)
    {
        postorden(raiz->izquierda);
        postorden(raiz->derecha);
        cout << raiz->ID << " - " << raiz->nombre << endl;
    }
}

// ==========================================================================
//  6. VISUALIZACION: TABLA DE MIEMBROS Y DIBUJO DEL ARBOL
// ==========================================================================

// Cuenta la cantidad de nodos del arbol
int contarNodos(Nodo* raiz)
{
    if (raiz == NULL) return 0;
    return 1 + contarNodos(raiz->izquierda) + contarNodos(raiz->derecha);
}

void mostrarMiembro(Nodo* nodo)
{
    if (nodo != NULL)
    {
        cout << "\n--- Datos del miembro ---\n";
        cout << "ID         : " << nodo->ID << endl;
        cout << "Nombre     : " << nodo->nombre << endl;
        cout << "Nacimiento : " << nodo->fechaNacimiento << endl;
        cout << "Defuncion  : " << nodo->fechaDefuncion << endl;
        cout << "Sexo       : " << nodo->sexo << endl;
    }
    else
    {
        cout << "Miembro no encontrado.\n";
    }
}

// Imprime una fila de la tabla (recorrido inorden para que salga ordenado)
void filasTabla(Nodo* raiz)
{
    if (raiz == NULL) return;
    filasTabla(raiz->izquierda);
    cout << left << setw(6) << raiz->ID
         << setw(20) << raiz->nombre.substr(0, 19)
         << setw(13) << raiz->fechaNacimiento
         << setw(13) << raiz->fechaDefuncion
         << raiz->sexo << endl;
    filasTabla(raiz->derecha);
}

// MEJORA 1: muestra todos los miembros registrados en forma de tabla
void mostrarTabla(Nodo* raiz)
{
    cout << "\n=============== MIEMBROS REGISTRADOS ===============\n";
    if (raiz == NULL)
    {
        cout << "El arbol esta vacio.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(20) << "Nombre"
         << setw(13) << "Nacimiento" << setw(13) << "Defuncion" << "Sexo" << endl;
    cout << "----------------------------------------------------------\n";
    filasTabla(raiz);
    cout << "----------------------------------------------------------\n";
    cout << "Total de miembros: " << contarNodos(raiz) << endl;
}

// Dibuja recursivamente los hijos de un nodo con lineas ASCII.
// (I) = hijo izquierdo, (D) = hijo derecho
void dibujarHijos(Nodo* nodo, string prefijo)
{
    if (nodo == NULL) return;
    bool tieneIzq = (nodo->izquierda != NULL);
    bool tieneDer = (nodo->derecha != NULL);

    if (tieneIzq)
    {
        bool esUltimo = !tieneDer;
        cout << prefijo << (esUltimo ? "`-- " : "|-- ") << "(I) ["
             << nodo->izquierda->ID << "] " << nodo->izquierda->nombre << endl;
        dibujarHijos(nodo->izquierda, prefijo + (esUltimo ? "    " : "|   "));
    }
    if (tieneDer)
    {
        cout << prefijo << "`-- " << "(D) ["
             << nodo->derecha->ID << "] " << nodo->derecha->nombre << endl;
        dibujarHijos(nodo->derecha, prefijo + "    ");
    }
}

// Visualizacion textual de la estructura jerarquica del arbol
void mostrarArbol(Nodo* raiz)
{
    cout << "\n=============== ESTRUCTURA DEL ARBOL ===============\n";
    if (raiz == NULL)
    {
        cout << "El arbol esta vacio.\n";
        return;
    }
    cout << "[" << raiz->ID << "] " << raiz->nombre << "  (raiz / fundador)\n";
    dibujarHijos(raiz, "");
}

// ==========================================================================
//  7. CONSULTAS DE PARENTESCO
// ==========================================================================

// Busca el padre (nodo anterior) de un ID dentro del ABB
Nodo* buscarPadre(Nodo* raiz, int id, Nodo* padre)
{
    if (raiz == NULL)
        return NULL;
    if (raiz->ID == id)
        return padre;
    if (id < raiz->ID)
        return buscarPadre(raiz->izquierda, id, raiz);
    else
        return buscarPadre(raiz->derecha, id, raiz);
}

// Altura de un arbol (numero de niveles). Arbol vacio = 0
int altura(Nodo* raiz)
{
    if (raiz == NULL) return 0;
    int hi = altura(raiz->izquierda);
    int hd = altura(raiz->derecha);
    return 1 + (hi > hd ? hi : hd);
}

// Nombre del parentesco segun la generacion y el sexo del descendiente
string nombreParentesco(int generacion, char sexo)
{
    bool mujer = (sexo == 'F');
    switch (generacion)
    {
        case 1: return mujer ? "Hija" : "Hijo";
        case 2: return mujer ? "Nieta" : "Nieto";
        case 3: return mujer ? "Bisnieta" : "Bisnieto";
        case 4: return mujer ? "Tataranieta" : "Tataranieto";
        default: return "Descendiente";
    }
}

// Titulo de cada generacion para la salida en pantalla
string tituloGeneracion(int generacion)
{
    switch (generacion)
    {
        case 1: return "HIJOS";
        case 2: return "NIETOS";
        case 3: return "BISNIETOS";
        case 4: return "TATARANIETOS";
        default: return "OTRAS GENERACIONES";
    }
}

// Imprime los descendientes que estan exactamente a 'objetivo' niveles
// debajo del nodo de partida. Tambien indica de quien es hijo cada uno.
void mostrarNivel(Nodo* nodo, Nodo* padre, int nivelActual, int objetivo, int& contador)
{
    if (nodo == NULL) return;
    if (nivelActual == objetivo)
    {
        cout << "   " << left << setw(12) << nombreParentesco(objetivo, nodo->sexo)
             << nodo->nombre << " (ID " << nodo->ID << ")";
        if (objetivo > 1 && padre != NULL)
            cout << "  -> hijo(a) de " << padre->nombre << " (ID " << padre->ID << ")";
        cout << endl;
        contador++;
        return;
    }
    mostrarNivel(nodo->izquierda, nodo, nivelActual + 1, objetivo, contador);
    mostrarNivel(nodo->derecha, nodo, nivelActual + 1, objetivo, contador);
}

// MEJORA 2: al seleccionar un miembro, muestra sus hijos, nietos y
// bisnietos (y si existen, generaciones mas profundas)
void mostrarGeneraciones(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int id = leerIDPositivo("Ingrese el ID del miembro a consultar: ");
    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL) { cout << "Miembro no encontrado.\n"; return; }

    cout << "\n===== DESCENDENCIA DE " << miembro->nombre << " (ID " << miembro->ID << ") =====\n";

    if (miembro->izquierda == NULL && miembro->derecha == NULL)
    {
        cout << miembro->nombre << " no tiene descendientes registrados.\n";
        return;
    }

    int generacionesBajo = altura(miembro) - 1;   // niveles debajo del miembro
    int maxMostrar = (generacionesBajo > 3) ? generacionesBajo : 3;  // siempre 1..3
    int total = 0;

    for (int g = 1; g <= maxMostrar; g++)
    {
        int contador = 0;
        cout << "\n" << tituloGeneracion(g);
        if (g > 4) cout << " (generacion " << g << ")";
        cout << ":\n";
        mostrarNivel(miembro, NULL, 0, g, contador);
        if (contador == 0) cout << "   (ninguno registrado)\n";
        total += contador;
    }
    cout << "\nTotal de descendientes: " << total << endl;
}

// Padre e hijos directos de un miembro
void mostrarParentescos(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int id = leerIDPositivo("Ingrese ID para mostrar parentescos: ");
    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL) { cout << "Miembro no encontrado.\n"; return; }

    Nodo* padre = buscarPadre(raiz, id, NULL);
    if (padre != NULL)
        cout << "Padre/Madre: " << padre->nombre << " (ID " << padre->ID << ")\n";
    else
        cout << "No tiene padre registrado (es la raiz / fundador).\n";

    if (miembro->izquierda != NULL)
        cout << "Hijo izquierdo: " << miembro->izquierda->nombre << " (ID " << miembro->izquierda->ID << ")\n";
    if (miembro->derecha != NULL)
        cout << "Hijo derecho  : " << miembro->derecha->nombre << " (ID " << miembro->derecha->ID << ")\n";
    if (miembro->izquierda == NULL && miembro->derecha == NULL)
        cout << "No tiene hijos registrados.\n";
}

// Muestra el camino desde el fundador (raiz) hasta el miembro: sus ancestros
void mostrarAncestros(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int id = leerIDPositivo("Ingrese ID para ver sus ancestros: ");
    if (buscarPorID(raiz, id) == NULL) { cout << "Miembro no encontrado.\n"; return; }

    cout << "\nLinea de ancestros (del fundador al miembro):\n";
    Nodo* actual = raiz;
    int nivel = 0;
    while (actual != NULL)
    {
        cout << "   Nivel " << nivel << ": " << actual->nombre << " (ID " << actual->ID << ")";
        if (actual->ID == id) { cout << "  <- miembro consultado\n"; break; }
        cout << endl;
        actual = (id < actual->ID) ? actual->izquierda : actual->derecha;
        nivel++;
    }
    cout << "Cantidad de ancestros: " << nivel << endl;
}

// Ancestro comun mas cercano de dos miembros (aprovecha la propiedad del ABB)
Nodo* ancestroComun(Nodo* raiz, int a, int b)
{
    while (raiz != NULL)
    {
        if (a < raiz->ID && b < raiz->ID)
            raiz = raiz->izquierda;        // ambos estan a la izquierda
        else if (a > raiz->ID && b > raiz->ID)
            raiz = raiz->derecha;          // ambos estan a la derecha
        else
            return raiz;                   // aqui se separan sus ramas
    }
    return NULL;
}

void consultarAncestroComun(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int a = leerIDPositivo("ID del primer miembro : ");
    int b = leerIDPositivo("ID del segundo miembro: ");
    if (buscarPorID(raiz, a) == NULL || buscarPorID(raiz, b) == NULL)
    {
        cout << "Uno o ambos miembros no existen.\n";
        return;
    }
    Nodo* comun = ancestroComun(raiz, a, b);
    cout << "Ancestro comun mas cercano: " << comun->nombre << " (ID " << comun->ID << ")\n";
    if (comun->ID == a || comun->ID == b)
        cout << "(Uno de los miembros es ancestro directo del otro.)\n";
}

// Recorre un subarbol y guarda el miembro con la fecha de nacimiento mas reciente
void buscarMasJoven(Nodo* nodo, Nodo*& masJoven)
{
    if (nodo == NULL) return;
    if (masJoven == NULL ||
        fechaANumero(nodo->fechaNacimiento) > fechaANumero(masJoven->fechaNacimiento))
        masJoven = nodo;
    buscarMasJoven(nodo->izquierda, masJoven);
    buscarMasJoven(nodo->derecha, masJoven);
}

// Descendiente mas joven = el de nacimiento mas reciente dentro de su rama
void consultarDescendienteMasJoven(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int id = leerIDPositivo("Ingrese ID del miembro: ");
    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL) { cout << "Miembro no encontrado.\n"; return; }

    Nodo* masJoven = NULL;
    buscarMasJoven(miembro->izquierda, masJoven);
    buscarMasJoven(miembro->derecha, masJoven);

    if (masJoven == NULL)
        cout << miembro->nombre << " no tiene descendientes.\n";
    else
        cout << "Descendiente mas joven de " << miembro->nombre << ": "
             << masJoven->nombre << " (ID " << masJoven->ID
             << ", nacido el " << masJoven->fechaNacimiento << ")\n";
}

// Verifica si un miembro pertenece a la rama (subarbol) de otro
void verificarRama(Nodo* raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int idRama = leerIDPositivo("ID del miembro cabeza de la rama: ");
    int idBuscado = leerIDPositivo("ID del miembro a verificar     : ");

    Nodo* cabeza = buscarPorID(raiz, idRama);
    if (cabeza == NULL) { cout << "El miembro cabeza de rama no existe.\n"; return; }
    if (buscarPorID(raiz, idBuscado) == NULL) { cout << "El miembro a verificar no existe.\n"; return; }

    if (idRama == idBuscado)
        cout << "Es el mismo miembro.\n";
    else if (buscarPorID(cabeza, idBuscado) != NULL)
        cout << "SI: el ID " << idBuscado << " pertenece a la rama de " << cabeza->nombre << ".\n";
    else
        cout << "NO: el ID " << idBuscado << " no pertenece a la rama de " << cabeza->nombre << ".\n";
}

// ==========================================================================
//  8. ESTADISTICAS Y ANALISIS DE BALANCE
// ==========================================================================
int contarHojas(Nodo* raiz)
{
    if (raiz == NULL) return 0;
    if (raiz->izquierda == NULL && raiz->derecha == NULL) return 1;
    return contarHojas(raiz->izquierda) + contarHojas(raiz->derecha);
}

// Un arbol esta balanceado si en cada nodo la diferencia de alturas
// entre sus subarboles es como maximo 1 (criterio AVL)
bool estaBalanceado(Nodo* raiz)
{
    if (raiz == NULL) return true;
    int dif = altura(raiz->izquierda) - altura(raiz->derecha);
    if (dif < -1 || dif > 1) return false;
    return estaBalanceado(raiz->izquierda) && estaBalanceado(raiz->derecha);
}

void mostrarEstadisticas(Nodo* raiz)
{
    cout << "\n=============== ESTADISTICAS DEL ARBOL ===============\n";
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int n = contarNodos(raiz);
    int h = altura(raiz);
    cout << "Fundador (raiz)        : " << raiz->nombre << " (ID " << raiz->ID << ")\n";
    cout << "Total de miembros      : " << n << endl;
    cout << "Miembros sin hijos     : " << contarHojas(raiz) << endl;
    cout << "Altura (generaciones)  : " << h << endl;
    cout << "Menor ID               : " << minimo(raiz)->ID << endl;
    cout << "Balanceado (AVL)       : " << (estaBalanceado(raiz) ? "Si" : "No") << endl;
    if (n > 2 && h == n)
        cout << "ADVERTENCIA: el arbol esta DEGENERADO (parece una lista). "
                "Las busquedas pasan de O(log n) a O(n).\n"
                "Use la opcion 17 para balancearlo.\n";
}

// ==========================================================================
//  8b. BALANCEO DEL ARBOL
//  Si los IDs se ingresan en orden (1, 2, 3, ...) todos caen a la derecha y
//  el arbol se vuelve DEGENERADO (una lista). Para corregirlo:
//    1) Se guardan los nodos en un vector con un recorrido inorden
//       (quedan ordenados por ID).
//    2) Se reconstruye el arbol tomando el elemento del MEDIO como raiz,
//       la mitad izquierda como subarbol izquierdo y la derecha como
//       subarbol derecho (recursivamente). Asi el arbol tiene dos ramas
//       y su altura baja a aproximadamente log2(n).
//  No se crean ni borran nodos: solo se reacomodan los punteros.
// ==========================================================================
void guardarInorden(Nodo* raiz, vector<Nodo*>& lista)
{
    if (raiz == NULL) return;
    guardarInorden(raiz->izquierda, lista);
    lista.push_back(raiz);
    guardarInorden(raiz->derecha, lista);
}

Nodo* construirBalanceado(vector<Nodo*>& lista, int inicio, int fin)
{
    if (inicio > fin) return NULL;
    int medio = (inicio + fin) / 2;
    Nodo* raiz = lista[medio];
    raiz->izquierda = construirBalanceado(lista, inicio, medio - 1);
    raiz->derecha   = construirBalanceado(lista, medio + 1, fin);
    return raiz;
}

void balancearArbol(Nodo*& raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int alturaAntes = altura(raiz);
    vector<Nodo*> lista;
    guardarInorden(raiz, lista);
    raiz = construirBalanceado(lista, 0, (int)lista.size() - 1);
    cout << "Arbol balanceado. Altura antes: " << alturaAntes
         << "  ->  altura ahora: " << altura(raiz) << endl;
    cout << "Nueva raiz: " << raiz->nombre << " (ID " << raiz->ID << ")\n";
    mostrarArbol(raiz);
}

// Libera toda la memoria del arbol (recorrido postorden)
void liberarArbol(Nodo* raiz)
{
    if (raiz == NULL) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}

// ==========================================================================
//  9. FUNCIONES LLAMADAS DESDE EL MENU
// ==========================================================================
void insertarMiembro(Nodo*& raiz)
{
    cout << "\n--- Registrar nuevo miembro ---\n";
    if (raiz == NULL)
        cout << "Sugerencia: use un ID intermedio para el fundador (ej: 50), asi\n"
                "los IDs menores iran a la izquierda y los mayores a la derecha.\n";
    Nodo* nuevo = ingresarDatosMiembro(raiz);
    if (nuevo == NULL) return;

    raiz = insertar(raiz, nuevo);
    cout << "\nMiembro registrado correctamente";
    Nodo* padre = buscarPadre(raiz, nuevo->ID, NULL);
    if (padre == NULL)
        cout << " como RAIZ (fundador).";
    else
        cout << " como hijo " << (nuevo->ID < padre->ID ? "IZQUIERDO" : "DERECHO")
             << " de " << padre->nombre << " (ID " << padre->ID << ")"
             << (nuevo->ID < padre->ID ? " porque su ID es menor." : " porque su ID es mayor.");
    mostrarMiembro(nuevo);

    // MEJORA 1: despues de cada ingreso se muestra todo lo registrado
    mostrarTabla(raiz);
    mostrarArbol(raiz);
}

void buscarMiembro(Nodo* raiz)
{
    int id = leerIDPositivo("Ingrese ID a buscar: ");
    mostrarMiembro(buscarPorID(raiz, id));
}

void eliminarMiembro(Nodo*& raiz)
{
    if (raiz == NULL) { cout << "El arbol esta vacio.\n"; return; }
    int id = leerIDPositivo("Ingrese ID del miembro a eliminar: ");
    Nodo* miembro = buscarPorID(raiz, id);
    if (miembro == NULL) { cout << "Miembro no encontrado.\n"; return; }

    mostrarMiembro(miembro);
    if (miembro == raiz) cout << "Atencion: se eliminara la RAIZ (fundador) del arbol.\n";

    string resp = leerTextoNoVacio("Confirmar eliminacion (S/N): ");
    if (toupper((unsigned char)resp[0]) != 'S') { cout << "Eliminacion cancelada.\n"; return; }

    bool eliminado = false;
    raiz = eliminar(raiz, id, eliminado, true);
    if (eliminado)
    {
        cout << "Miembro eliminado correctamente.\n";
        mostrarTabla(raiz);
        mostrarArbol(raiz);
    }
}

// Ingreso guiado de varios miembros seguidos (por ejemplo, los integrantes
// del grupo). No usa datos predeterminados: cada dato lo escribe el usuario
// y pasa por las mismas validaciones que el registro individual.
void registrarVarios(Nodo*& raiz)
{
    cout << "\n--- Ingreso guiado de miembros ---\n";
    if (raiz == NULL)
        cout << "Sugerencia: use un ID intermedio para el fundador (ej: 50), asi\n"
                "los IDs menores iran a la izquierda y los mayores a la derecha.\n";
    int cantidad = 0;
    do
    {
        cantidad = leerEntero("Cuantos miembros desea registrar?: ");
        if (cantidad <= 0) cout << "Error: la cantidad debe ser mayor que 0.\n";
    } while (cantidad <= 0);

    int registrados = 0;
    for (int i = 1; i <= cantidad; i++)
    {
        cout << "\n>> Miembro " << i << " de " << cantidad << "\n";
        Nodo* nuevo = ingresarDatosMiembro(raiz);
        if (nuevo == NULL)
        {
            i--;   // ID repetido: se vuelve a pedir el mismo miembro
            continue;
        }
        raiz = insertar(raiz, nuevo);
        registrados++;
    }
    cout << "\nSe registraron " << registrados << " miembros.\n";
    mostrarTabla(raiz);
    mostrarArbol(raiz);
}

// ==========================================================================
//  10. PROGRAMA PRINCIPAL
// ==========================================================================
int main()
{
    Nodo* raiz = NULL;
    int opcion;

    do
    {
        cout << "\n========== ARBOL GENEALOGICO (ABB) ==========\n";
        cout << " 1. Insertar nuevo miembro\n";
        cout << " 2. Buscar miembro por ID\n";
        cout << " 3. Eliminar miembro\n";
        cout << " 4. Mostrar todos los miembros (tabla)\n";
        cout << " 5. Mostrar estructura del arbol\n";
        cout << " 6. Recorrido Inorden   (IDs de menor a mayor)\n";
        cout << " 7. Recorrido Preorden  (de padres a hijos)\n";
        cout << " 8. Recorrido Postorden (de hijos a padres)\n";
        cout << " 9. Parentescos (padre e hijos directos)\n";
        cout << "10. Descendencia: hijos, nietos y bisnietos\n";
        cout << "11. Ancestros de un miembro\n";
        cout << "12. Ancestro comun de dos miembros\n";
        cout << "13. Descendiente mas joven de un miembro\n";
        cout << "14. Verificar si un miembro pertenece a una rama\n";
        cout << "15. Estadisticas del arbol (altura, balance)\n";
        cout << "16. Ingreso guiado de varios miembros\n";
        cout << "17. Balancear el arbol\n";
        cout << " 0. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        // Los datos son obligatorios: sin miembros solo se puede registrar o salir
        if (raiz == NULL && opcion != 0 && opcion != 1 && opcion != 16
            && opcion >= 2 && opcion <= 17)
        {
            cout << "\nPrimero debe registrar al menos un miembro (opcion 1 o 16).\n";
            continue;
        }

        switch (opcion)
        {
            case 1:  insertarMiembro(raiz); break;
            case 2:  buscarMiembro(raiz); break;
            case 3:  eliminarMiembro(raiz); break;
            case 4:  mostrarTabla(raiz); break;
            case 5:  mostrarArbol(raiz); break;
            case 6:  cout << "\n--- Recorrido Inorden ---\n";
                     if (raiz == NULL) cout << "El arbol esta vacio.\n"; else inorden(raiz);
                     break;
            case 7:  cout << "\n--- Recorrido Preorden ---\n";
                     if (raiz == NULL) cout << "El arbol esta vacio.\n"; else preorden(raiz);
                     break;
            case 8:  cout << "\n--- Recorrido Postorden ---\n";
                     if (raiz == NULL) cout << "El arbol esta vacio.\n"; else postorden(raiz);
                     break;
            case 9:  mostrarParentescos(raiz); break;
            case 10: mostrarGeneraciones(raiz); break;
            case 11: mostrarAncestros(raiz); break;
            case 12: consultarAncestroComun(raiz); break;
            case 13: consultarDescendienteMasJoven(raiz); break;
            case 14: verificarRama(raiz); break;
            case 15: mostrarEstadisticas(raiz); break;
            case 16: registrarVarios(raiz); break;
            case 17: balancearArbol(raiz); break;
            case 0:  cout << "Saliendo del programa...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    liberarArbol(raiz);   // se libera la memoria antes de terminar
    return 0;
}
