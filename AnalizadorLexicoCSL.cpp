#include <iostream>
#include <fstream>
#include <sstream>
#include <list>
#include <string>
#include <cctype>
 
using namespace std;
 
//====================================================
// CONSTANTES GENERALES
//====================================================
#define NULL_STR "NULL"
#define VACIO    "-"
 
// ESTRUCTURAS PRINCIPALES
#define TOK_ACTOR                  0
#define TOK_ACTORES                1
#define TOK_EVENTO                 2
#define TOK_EVENTOS                3
#define TOK_ESCENARIO              4
#define TOK_ENTORNO                5
#define TOK_REGLA                  6
#define TOK_REGLAS                 7
#define TOK_VARIABLE               8
#define TOK_VARIABLES              9
 
// ESTRUCTURAS AVANZADAS (Redes y Coaliciones)
#define TOK_RED                    10
#define TOK_NODO                   11
#define TOK_INFLUENCIA             12
#define TOK_COALICION              13
#define TOK_MIEMBRO                14
 
// CONTROL DE FLUJO
#define TOK_CUANDO                 15
#define TOK_ENTONCES               16
#define TOK_SIMULAR                17
#define TOK_SALIDA                 18
 
// FUNCIONES DEL MOTOR (aumentar y disminuir eliminados)
#define TOK_REGISTRAR              19
#define TOK_EVALUAR                20
#define TOK_ESTABLECER             23
#define TOK_DISPARAR               24
#define TOK_ALERTA                 25
#define TOK_CALCULAR               26
 
// ATRIBUTOS DE SISTEMA
#define TOK_TIPO                   27
#define TOK_INTERES                28
#define TOK_PODER                  29
#define TOK_POSTURA                30
#define TOK_PRIORIDAD              31
#define TOK_FLEXIBLE               32
#define TOK_VALOR                  33
#define TOK_UNIDAD                 34
#define TOK_UMBRAL                 35
#define TOK_TENDENCIA              36
 
// SÍMBOLOS DE AGRUPACIÓN Y PUNTUACIÓN
#define TOK_LLAVE_A                37
#define TOK_LLAVE_C                38
#define TOK_PAR_A                  39
#define TOK_PAR_C                  40
#define TOK_COR_A                  41
#define TOK_COR_C                  42
#define TOK_PCOMA                  43
#define TOK_DOSPUNTOS              44
#define TOK_COMA                   45
#define TOK_PUNTO                  46
 
// OPERADORES RELACIONALES Y DE ASIGNACIÓN
#define TOK_IGUAL                  47
#define TOK_IGUALIGUAL             48
#define TOK_DISTINTO               49
#define TOK_MENOR                  50
#define TOK_MAYOR                  51
#define TOK_MENORIGUAL             52
#define TOK_MAYORIGUAL             53
 
// TOKENS DINÁMICOS Y GENÉRICOS
#define TOK_IDENTIFICADOR          54
#define TOK_NUMERO                 55
#define TOK_CADENA                 56
 
// NUEVAS PALABRAS RESERVADAS
#define TOK_NEGOCIACION            57
#define TOK_PARTE                  58
#define TOK_VERDADERO              59
#define TOK_FALSO                  60

// [NUEVO] OPERADORES ARITMÉTICOS
#define TOK_MAS                    61
#define TOK_MENOS                  62
#define TOK_MULT                   63
#define TOK_DIV                    64

// [NUEVO] MÉTRICAS DEL DOMINIO
#define TOK_CONFLICTO              65
#define TOK_ACUERDO                66
#define TOK_CONSENSO               67
 
// CONTROL DE ARCHIVO
#define TOK_FIN                    666
#define TOK_ERROR                  999
 
//====================================================
// CLASE ATRIBUTOS
//====================================================
class Atributos {
public:
    string lexema;
    int    token;
    string tipo;
    string valor;
    string estado;
 
    Atributos() {
        lexema = "";
        token  = TOK_ERROR;
        tipo   = "";
        valor  = NULL_STR;
        estado = "";
    }
 
    Atributos(string lex, int tok, string tip, string val, string est) {
        lexema = lex;
        token  = tok;
        tipo   = tip;
        valor  = val;
        estado = est;
    }
 
    void Mostrar() const {
        cout << "Tipo("   << tipo   << ")\t";
        cout << "Lexema(" << lexema << ")\t";
        cout << "Token("  << token  << ")\t";
        cout << "Valor("  << valor  << ")\t";
        cout << "Estado(" << estado << ")" << endl;
    }
};
 
//====================================================
// TABLA DE SÍMBOLOS
//====================================================
class TablaSimbolos {
private:
    list<Atributos> tabla;
 
public:
    void Insertar(string lex, int tok, string tip, string val, string est) {
        tabla.push_back(Atributos(lex, tok, tip, val, est));
    }
 
    bool Buscar(string lex, Atributos &attr) {
        for (auto &item : tabla) {
            if (item.lexema == lex) {
                attr = item;
                return true;
            }
        }
        return false;
    }
 
    bool BuscarPClave(string lex, Atributos &attr) {
        for (auto &item : tabla) {
            if (item.lexema == lex && item.tipo == "pclave") {
                attr = item;
                return true;
            }
        }
        return false;
    }
 
    void Mostrar() {
        for (auto &item : tabla) {
            item.Mostrar();
        }
    }
};
 
//====================================================
// ANALIZADOR LÉXICO
//====================================================
class Analisis {
private:
    string fuente;
    size_t i;
    TablaSimbolos ts;
 
    string ultimoLexema;
    string ultimoNumero;
    string ultimaCadena;
 
    int lineaActual;
 
public:
    Analisis() {
        i           = 0;
        lineaActual = 1;        // El archivo empieza en la línea 1
        cargarTablaSimbolos();
    }
 
    //================================================
    // CARGAR PALABRAS CLAVE (DICCIONARIO DEL LENGUAJE)
    //================================================
    void cargarTablaSimbolos() {
 
        // ESTRUCTURAS PRINCIPALES
        ts.Insertar("actor",       TOK_ACTOR,       "pclave", VACIO, VACIO);
        ts.Insertar("actores",     TOK_ACTORES,     "pclave", VACIO, VACIO);
        ts.Insertar("evento",      TOK_EVENTO,      "pclave", VACIO, VACIO);
        ts.Insertar("eventos",     TOK_EVENTOS,     "pclave", VACIO, VACIO);
        ts.Insertar("escenario",   TOK_ESCENARIO,   "pclave", VACIO, VACIO);
        ts.Insertar("entorno",     TOK_ENTORNO,     "pclave", VACIO, VACIO);
        ts.Insertar("regla",       TOK_REGLA,       "pclave", VACIO, VACIO);
        ts.Insertar("reglas",      TOK_REGLAS,      "pclave", VACIO, VACIO);
        ts.Insertar("variable",    TOK_VARIABLE,    "pclave", VACIO, VACIO);
        ts.Insertar("variables",   TOK_VARIABLES,   "pclave", VACIO, VACIO);
 
        // ESTRUCTURAS AVANZADAS
        ts.Insertar("red",         TOK_RED,         "pclave", VACIO, VACIO);
        ts.Insertar("nodo",        TOK_NODO,        "pclave", VACIO, VACIO);
        ts.Insertar("influencia",  TOK_INFLUENCIA,  "pclave", VACIO, VACIO);
        ts.Insertar("coalicion",   TOK_COALICION,   "pclave", VACIO, VACIO);
        ts.Insertar("miembro",     TOK_MIEMBRO,     "pclave", VACIO, VACIO);
 
        // CONTROL DE FLUJO
        ts.Insertar("cuando",      TOK_CUANDO,      "pclave", VACIO, VACIO);
        ts.Insertar("entonces",    TOK_ENTONCES,    "pclave", VACIO, VACIO);
        ts.Insertar("simular",     TOK_SIMULAR,     "pclave", VACIO, VACIO);
        ts.Insertar("salida",      TOK_SALIDA,      "pclave", VACIO, VACIO);
 
        // FUNCIONES DEL MOTOR
        ts.Insertar("registrar",   TOK_REGISTRAR,   "pclave", VACIO, VACIO);
        ts.Insertar("evaluar",     TOK_EVALUAR,     "pclave", VACIO, VACIO);
        ts.Insertar("establecer",  TOK_ESTABLECER,  "pclave", VACIO, VACIO);
        ts.Insertar("disparar",    TOK_DISPARAR,    "pclave", VACIO, VACIO);
        ts.Insertar("alerta",      TOK_ALERTA,      "pclave", VACIO, VACIO);
        ts.Insertar("calcular",    TOK_CALCULAR,    "pclave", VACIO, VACIO);
 
        // ATRIBUTOS DE SISTEMA
        ts.Insertar("tipo",        TOK_TIPO,        "pclave", VACIO, VACIO);
        ts.Insertar("interes",     TOK_INTERES,     "pclave", VACIO, VACIO);
        ts.Insertar("poder",       TOK_PODER,       "pclave", VACIO, VACIO);
        ts.Insertar("postura",     TOK_POSTURA,     "pclave", VACIO, VACIO);
        ts.Insertar("prioridad",   TOK_PRIORIDAD,   "pclave", VACIO, VACIO);
        ts.Insertar("flexible",    TOK_FLEXIBLE,    "pclave", VACIO, VACIO);
        ts.Insertar("valor",       TOK_VALOR,       "pclave", VACIO, VACIO);
        ts.Insertar("unidad",      TOK_UNIDAD,      "pclave", VACIO, VACIO);
        ts.Insertar("umbral",      TOK_UMBRAL,      "pclave", VACIO, VACIO);
        ts.Insertar("tendencia",   TOK_TENDENCIA,   "pclave", VACIO, VACIO);
 
        // PALABRAS RESERVADAS (Negociación y booleanos)
        ts.Insertar("negociacion", TOK_NEGOCIACION, "pclave", VACIO, VACIO);
        ts.Insertar("parte",       TOK_PARTE,       "pclave", VACIO, VACIO);
        ts.Insertar("true",        TOK_VERDADERO,   "pclave", VACIO, VACIO);
        ts.Insertar("false",       TOK_FALSO,       "pclave", VACIO, VACIO);

        // [NUEVO] MÉTRICAS DEL DOMINIO
        ts.Insertar("conflicto",   TOK_CONFLICTO,   "pclave", VACIO, VACIO);
        ts.Insertar("acuerdo",     TOK_ACUERDO,     "pclave", VACIO, VACIO);
        ts.Insertar("consenso",    TOK_CONSENSO,    "pclave", VACIO, VACIO);
 
        // OPERADORES RELACIONALES Y DE ASIGNACIÓN
        ts.Insertar("=",  TOK_IGUAL,      "pclave", VACIO, VACIO);
        ts.Insertar("==", TOK_IGUALIGUAL, "pclave", VACIO, VACIO);
        ts.Insertar("!=", TOK_DISTINTO,   "pclave", VACIO, VACIO);
        ts.Insertar("<",  TOK_MENOR,      "pclave", VACIO, VACIO);
        ts.Insertar(">",  TOK_MAYOR,      "pclave", VACIO, VACIO);
        ts.Insertar("<=", TOK_MENORIGUAL, "pclave", VACIO, VACIO);
        ts.Insertar(">=", TOK_MAYORIGUAL, "pclave", VACIO, VACIO);

        // [NUEVO] OPERADORES ARITMÉTICOS
        ts.Insertar("+",  TOK_MAS,        "pclave", VACIO, VACIO);
        ts.Insertar("-",  TOK_MENOS,      "pclave", VACIO, VACIO);
        ts.Insertar("*",  TOK_MULT,       "pclave", VACIO, VACIO);
        ts.Insertar("/",  TOK_DIV,        "pclave", VACIO, VACIO);
 
        // SÍMBOLOS
        ts.Insertar("{", TOK_LLAVE_A,   "pclave", VACIO, VACIO);
        ts.Insertar("}", TOK_LLAVE_C,   "pclave", VACIO, VACIO);
        ts.Insertar("(", TOK_PAR_A,     "pclave", VACIO, VACIO);
        ts.Insertar(")", TOK_PAR_C,     "pclave", VACIO, VACIO);
        ts.Insertar("[", TOK_COR_A,     "pclave", VACIO, VACIO);
        ts.Insertar("]", TOK_COR_C,     "pclave", VACIO, VACIO);
        ts.Insertar(";", TOK_PCOMA,     "pclave", VACIO, VACIO);
        ts.Insertar(":", TOK_DOSPUNTOS, "pclave", VACIO, VACIO);
        ts.Insertar(",", TOK_COMA,      "pclave", VACIO, VACIO);
        ts.Insertar(".", TOK_PUNTO,     "pclave", VACIO, VACIO);
    }
 
    //================================================
    // LEER ARCHIVO
    //================================================
    bool leerArchivo(const char direccion[]) {
        ifstream archivo(direccion);
        if (!archivo.is_open()) return false;
 
        stringstream buffer;
        buffer << archivo.rdbuf();
        fuente = buffer.str();
        archivo.close();
        i           = 0;
        lineaActual = 1;        // Reiniciar línea al abrir un nuevo archivo
        return true;
    }
 
    //================================================
    // IGNORAR ESPACIOS Y COMENTARIOS
    //================================================
    void saltarEspaciosYComentarios() {
        while (i < fuente.size()) {
 
            // ESPACIOS EN BLANCO (con rastreo de líneas)
            if (isspace((unsigned char)fuente[i])) {
                if (fuente[i] == '\n') lineaActual++;
                i++;
                continue;
            }
 
            // COMENTARIO DE UNA LÍNEA (//)
            if (fuente[i] == '/' && i + 1 < fuente.size() && fuente[i + 1] == '/') {
                while (i < fuente.size() && fuente[i] != '\n') i++;
                continue;
            }
 
            // COMENTARIO MULTILINEA (/* */)
            if (fuente[i] == '/' && i + 1 < fuente.size() && fuente[i + 1] == '*') {
                i += 2;
                while (i + 1 < fuente.size() && !(fuente[i] == '*' && fuente[i + 1] == '/')) {
                    if (fuente[i] == '\n') lineaActual++;
                    i++;
                }
                if (i + 1 < fuente.size()) i += 2;
                continue;
            }
 
            break;
        }
    }
 
    bool esInicioIdentificador(char c) {
        return isalpha((unsigned char)c) || c == '_';
    }
 
    bool esParteIdentificador(char c) {
        return isalnum((unsigned char)c) || c == '_';
    }
 
    //================================================
    // ANALIZADOR LÉXICO PRINCIPAL
    //================================================
    int getToken() {
        saltarEspaciosYComentarios();
        if (i >= fuente.size()) return TOK_FIN;
 
        char c = fuente[i];
 
        // CADENAS DE TEXTO ("...")
        if (c == '"') {
            i++;
            string tmp = "";
            while (i < fuente.size() && fuente[i] != '"') {
                if (fuente[i] == '\n') lineaActual++;
                tmp += fuente[i];
                i++;
            }
            if (i >= fuente.size()) {
                Error(101);
                return TOK_ERROR;
            }
            i++;
            ultimaCadena = tmp;
            return TOK_CADENA;
        }
 
        // NÚMEROS (enteros y decimales)
        if (isdigit((unsigned char)c)) {
            string tmp  = "";
            bool punto  = false;
            while (i < fuente.size() && (isdigit((unsigned char)fuente[i]) || fuente[i] == '.')) {
                if (fuente[i] == '.') {
                    if (punto) {
                        Error(102);
                        return TOK_ERROR;
                    }
                    punto = true;
                }
                tmp += fuente[i];
                i++;
            }
            ultimoNumero = tmp;
            return TOK_NUMERO;
        }
 
        // IDENTIFICADORES Y PALABRAS CLAVE
        if (esInicioIdentificador(c)) {
            string tmp = "";
            while (i < fuente.size() && esParteIdentificador(fuente[i])) {
                tmp += fuente[i];
                i++;
            }
            ultimoLexema = tmp;
            Atributos attr;
            if (ts.BuscarPClave(tmp, attr)) {
                return attr.token;      // Palabra reservada del DSL
            }
            return TOK_IDENTIFICADOR;  // Nombre libre definido por el usuario
        }
 
        // OPERADORES DE DOS CARACTERES
        if (i + 1 < fuente.size()) {
            string op = "";
            op += fuente[i];
            op += fuente[i + 1];
            Atributos attr;
            if (ts.BuscarPClave(op, attr)) {
                i += 2;
                return attr.token;
            }
        }
 
        // OPERADORES DE UN CARÁCTER Y SÍMBOLOS
        string op = "";
        op += fuente[i];
        Atributos attr;
        if (ts.BuscarPClave(op, attr)) {
            i++;
            return attr.token;
        }
 
        // CARÁCTER NO RECONOCIDO
        Error(100);
        i++;
        return TOK_ERROR;
    }
 
    //================================================
    // NOMBRE TOKEN
    //================================================
    string nombreToken(int token) {
        switch (token) {
            case TOK_ACTOR:         return "ACTOR";
            case TOK_ACTORES:       return "ACTORES";
            case TOK_EVENTO:        return "EVENTO";
            case TOK_EVENTOS:       return "EVENTOS";
            case TOK_ESCENARIO:     return "ESCENARIO";
            case TOK_ENTORNO:       return "ENTORNO";
            case TOK_REGLA:         return "REGLA";
            case TOK_REGLAS:        return "REGLAS";
            case TOK_VARIABLE:      return "VARIABLE";
            case TOK_VARIABLES:     return "VARIABLES";
            case TOK_RED:           return "RED";
            case TOK_NODO:          return "NODO";
            case TOK_INFLUENCIA:    return "INFLUENCIA";
            case TOK_COALICION:     return "COALICION";
            case TOK_MIEMBRO:       return "MIEMBRO";
            case TOK_CUANDO:        return "CUANDO";
            case TOK_ENTONCES:      return "ENTONCES";
            case TOK_SIMULAR:       return "SIMULAR";
            case TOK_SALIDA:        return "SALIDA";
            case TOK_REGISTRAR:     return "REGISTRAR";
            case TOK_EVALUAR:       return "EVALUAR";
            case TOK_ESTABLECER:    return "ESTABLECER";
            case TOK_DISPARAR:      return "DISPARAR";
            case TOK_ALERTA:        return "ALERTA";
            case TOK_CALCULAR:      return "CALCULAR";
            case TOK_TIPO:          return "TIPO";
            case TOK_INTERES:       return "INTERES";
            case TOK_PODER:         return "PODER";
            case TOK_POSTURA:       return "POSTURA";
            case TOK_PRIORIDAD:     return "PRIORIDAD";
            case TOK_FLEXIBLE:      return "FLEXIBLE";
            case TOK_VALOR:         return "VALOR";
            case TOK_UNIDAD:        return "UNIDAD";
            case TOK_UMBRAL:        return "UMBRAL";
            case TOK_TENDENCIA:     return "TENDENCIA";
            case TOK_LLAVE_A:       return "LLAVE_A";
            case TOK_LLAVE_C:       return "LLAVE_C";
            case TOK_PAR_A:         return "PAR_A";
            case TOK_PAR_C:         return "PAR_C";
            case TOK_COR_A:         return "COR_A";
            case TOK_COR_C:         return "COR_C";
            case TOK_PCOMA:         return "PCOMA";
            case TOK_DOSPUNTOS:     return "DOSPUNTOS";
            case TOK_COMA:          return "COMA";
            case TOK_PUNTO:         return "PUNTO";
            case TOK_IGUAL:         return "IGUAL";
            case TOK_IGUALIGUAL:    return "IGUALIGUAL";
            case TOK_DISTINTO:      return "DISTINTO";
            case TOK_MENOR:         return "MENOR";
            case TOK_MAYOR:         return "MAYOR";
            case TOK_MENORIGUAL:    return "MENORIGUAL";
            case TOK_MAYORIGUAL:    return "MAYORIGUAL";
            case TOK_IDENTIFICADOR: return "IDENTIFICADOR";
            case TOK_NUMERO:        return "NUMERO";
            case TOK_CADENA:        return "CADENA";
            case TOK_NEGOCIACION:   return "NEGOCIACION";
            case TOK_PARTE:         return "PARTE";
            case TOK_VERDADERO:     return "VERDADERO";
            case TOK_FALSO:         return "FALSO";
            
            // [NUEVO] OPERADORES
            case TOK_MAS:           return "MAS";
            case TOK_MENOS:         return "MENOS";
            case TOK_MULT:          return "MULT";
            case TOK_DIV:           return "DIV";
            
            // [NUEVO] MÉTRICAS DEL DOMINIO
            case TOK_CONFLICTO:     return "CONFLICTO";
            case TOK_ACUERDO:       return "ACUERDO";
            case TOK_CONSENSO:      return "CONSENSO";

            case TOK_FIN:           return "FIN_ARCHIVO";
            case TOK_ERROR:         return "ERROR_LEXICO";
            default:                return "TOKEN_DESCONOCIDO[" + to_string(token) + "]";
        }
    }
 
    //================================================
    // ERRORES
    //================================================
    void Error(int nroError) {
        cout << "\nERROR LÉXICO " << nroError
             << " (línea " << lineaActual << "): ";
        if (nroError == 100) {
            cout << "Carácter no reconocido: '"
                 << fuente[i] << "'";
        }
        else if (nroError == 101) cout << "Cadena de texto no cerrada.";
        else if (nroError == 102) cout << "Número decimal mal formado.";
        cout << endl;
    }
 
    //================================================
    // ANÁLISIS LÉXICO COMPLETO
    //================================================
    bool Lexico() {
        i           = 0;
        lineaActual = 1;
        int errores = 0;
 
        while (true) {
            int token = getToken();
 
            if (token == TOK_FIN) {
                cout << "\n--- FIN DEL ANÁLISIS LÉXICO ---";
                if (errores > 0)
                    cout << " (" << errores << " error(es) encontrado(s))";
                cout << "\n";
                return (errores == 0);
            }
 
            if (token == TOK_ERROR) {
                errores++;
                continue;
            }
 
            cout << "[L" << lineaActual << "] " << nombreToken(token);
 
            if (token == TOK_IDENTIFICADOR) {
                cout << " -> " << ultimoLexema;
                Atributos attr;
                if (!ts.Buscar(ultimoLexema, attr)) {
                    ts.Insertar(ultimoLexema, TOK_IDENTIFICADOR, "variable", NULL_STR, VACIO);
                }
            } else if (token == TOK_NUMERO) {
                cout << " -> " << ultimoNumero;
            } else if (token == TOK_CADENA) {
                cout << " -> \"" << ultimaCadena << "\"";
            }
            cout << endl;
        }
    }
 
    void MostrarTablaSimbolos() {
        cout << "\n========== TABLA DE SIMBOLOS ==========\n";
        ts.Mostrar();
    }
 
    string getLexema() { return ultimoLexema; }
    string getNumero() { return ultimoNumero; }
    string getCadena() { return ultimaCadena; }
    int    getLinea()  { return lineaActual;  }
 
    bool Sintactico() {
        return true;
    }
};
 
//====================================================
// MAIN
//====================================================
int main() {
    Analisis obj;
 
    if (!obj.leerArchivo("ejemplos_de_prueba.csl")) {
        cout << "No se pudo abrir el archivo fuente." << endl;
        return 1;
    }
 
    if (obj.Lexico()) {
        obj.MostrarTablaSimbolos();
        obj.Sintactico();
    }
 
    return 0;
}