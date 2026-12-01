#include <iostream>
#include <string>
#include <cctype>
using namespace std;

class EmpleadoRFC {
private:
    string nombre;
    string paterno;
    string materno;
    string dia;
    string mes;
    string anio;

    string aMayusculas(string texto) {
        for (int i = 0; i < (int)texto.length(); i++) {
            texto[i] = toupper(texto[i]);
        }
        return texto;
    }

    bool esVocal(char c) {
        c = toupper(c);
        return (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
    }

    char primeraVocalInterna(const string& apellido) {
        for (int i = 1; i < (int)apellido.length(); i++) {
            if (esVocal(apellido[i])) {
                return toupper(apellido[i]);
            }
        }
        return 'X'; 
    }

    string formatoDosDigitos(string valor) {
        if (valor.length() == 1) {
            return "0" + valor;
        }
        return valor.substr(0, 2);
    }

public:
    void capturarDatos() {
        cout << "Calculo de RFC" << endl;
        cout << "Introduce tu nombre: ";
        getline(cin, nombre);

        cout << "Introduce tu apellido paterno: ";
        getline(cin, paterno);

        cout << "Introduce tu apellido materno: ";
        getline(cin, materno);

        cout << "Fecha de nacimiento (solo numeros)" << endl;
        cout << "Dia: ";
        cin >> dia;

        cout << "Mes: ";
        cin >> mes;

        cout << "Ano: ";
        cin >> anio;

        nombre = aMayusculas(nombre);
        paterno = aMayusculas(paterno);
        materno = aMayusculas(materno);
    }

    string calcularRFC() {
        char letra1 = !paterno.empty() ? paterno[0] : 'X';
        char letra2 = !paterno.empty() ? primeraVocalInterna(paterno) : 'X';
        char letra3 = !materno.empty() ? materno[0] : 'X';
        char letra4 = !nombre.empty() ? nombre[0] : 'X';

        string d = formatoDosDigitos(dia);
        string m = formatoDosDigitos(mes);

        string a = (anio.length() >= 2) ? anio.substr(anio.length() - 2, 2) : "00";

        string rfc = "";
        rfc += letra1;
        rfc += letra2;
        rfc += letra3;
        rfc += letra4;
        rfc += a + m + d;

        return rfc;
    }

    void mostrarResultado() {
        cout << "Tu RFC sin homoclave es: " << calcularRFC() << endl;
    }
};

int main() {
    EmpleadoRFC empleado; 
    empleado.capturarDatos();
    empleado.mostrarResultado();
    return 0;
}