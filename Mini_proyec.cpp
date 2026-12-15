#include <iostream>
#include <string>
using namespace std;

// Admin inicial: usuario admin / clave admin123

class Usuario {
private:
    string usuario, clave, nombre, rol;   // rol: ADMIN, TRABAJADOR o CLIENTE
public:
    void setDatos(string u, string c, string n, string r) {
        usuario = u; clave = c; nombre = n; rol = r;
    }
    string getUsuario() const { 
        return usuario; 
        
    }
    string getNombre() const { 
        return nombre; 
        
    }
    string getRol() const { return rol; }
    bool validarClave(string c) const { return c == clave; }
};

class Cuenta {
private:
    string numero, titular;
    long long saldo = 0;
    string movimientos[50];
    int cantMov = 0;

    void registrar(string texto) {
        if (cantMov < 50) { movimientos[cantMov] = texto; cantMov++; }
    }
public:
    void setNumero(string n) { numero = n; }
    void setTitular(string t) { titular = t; }
    string getNumero() const { return numero; }
    string getTitular() const { return titular; }
    long long getSaldo() const { return saldo; }

    bool depositar(long long monto, string concepto) {
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; }
        saldo = saldo + monto;
        registrar("+" + to_string(monto) + "  " + concepto);
        return true;
    }
    bool retirar(long long monto, string concepto) {
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; }
        if (monto > saldo) { cout << "Saldo insuficiente, su saldo es: " << saldo << "\n"; return false; }
        saldo = saldo - monto;
        registrar("-" + to_string(monto) + "  " + concepto);
        return true;
    }
    void imprimirMovimientos() const {
        if (cantMov == 0) cout << "  Sin movimientos.\n";
        for (int i = 0; i < cantMov; i++) cout << "  " << i + 1 << ". " << movimientos[i] << "\n";
    }
};

Usuario usuarios[20];
int cantUsuarios = 0;
Cuenta cuentas[20];
int cantCuentas = 0;

long long leerNumero(string mensaje) {
    long long n;
    cout << mensaje;
    while (!(cin >> n)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Numero invalido, intente de nuevo: ";
    }
    return n;
}

string leerTexto(string mensaje) {
    string s;
    cout << mensaje;
    cin >> ws;
    getline(cin, s);
    return s;
}

int buscarUsuario(string u) {
    for (int i = 0; i < cantUsuarios; i++)
        if (usuarios[i].getUsuario() == u) return i;
    return -1;
}

int buscarCuenta(string num) {
    for (int i = 0; i < cantCuentas; i++)
        if (cuentas[i].getNumero() == num) return i;
    return -1;
}

// El admin solo crea TRABAJADOR y el trabajador solo crea CLIENTE (se decide en los menus)
void crearUsuario(string rol) {
    string u = leerTexto("Usuario: ");
    if (u.empty() || buscarUsuario(u) != -1) { cout << "Usuario vacio o ya existe.\n"; return; }
    string c = leerTexto("Clave (minimo 4 caracteres): ");
    if (c.size() < 4) { cout << "Clave muy corta.\n"; return; }
    string n = leerTexto("Nombre completo: ");
    if (cantUsuarios >= 20) { cout << "Limite de usuarios alcanzado.\n"; return; }
    usuarios[cantUsuarios].setDatos(u, c, n, rol);
    cantUsuarios++;
    cout << rol << " creado.\n";
}

void listarUsuarios(string rol) {
    for (int i = 0; i < cantUsuarios; i++)
        if (usuarios[i].getRol() == rol)
            cout << "  " << usuarios[i].getUsuario() << " - " << usuarios[i].getNombre() << "\n";
}

void menuAdmin() {
    int op;
    do {
        cout << "\n--- ADMINISTRADOR ---\n1. Crear trabajador\n2. Listar trabajadores\n0. Cerrar sesion\n";
        op = leerNumero("Opcion: ");
        if (op == 1) crearUsuario("TRABAJADOR");
        else if (op == 2) listarUsuarios("TRABAJADOR");
    } while (op != 0);
}

void menuTrabajador() {
    int op;
    do {
        cout << "\n--- TRABAJADOR ---\n1. Crear cliente\n2. Abrir cuenta a un cliente\n"
             << "3. Depositar en una cuenta\n4. Listar cuentas\n0. Cerrar sesion\n";
        op = leerNumero("Opcion: ");
        if (op == 1) {
            crearUsuario("CLIENTE");
        } else if (op == 2) {
            string u = leerTexto("Usuario del cliente: ");
            int i = buscarUsuario(u);
            if (i == -1 || usuarios[i].getRol() != "CLIENTE") { cout << "Cliente no encontrado.\n"; }
            else if (cantCuentas >= 20) { cout << "Limite de cuentas alcanzado.\n"; }
            else {
                long long dep = leerNumero("Deposito inicial (0 si no hay): ");
                cuentas[cantCuentas].setNumero(to_string(1001 + cantCuentas));
                cuentas[cantCuentas].setTitular(u);
                if (dep > 0) cuentas[cantCuentas].depositar(dep, "Deposito inicial");
                cout << "Cuenta creada. Numero: " << cuentas[cantCuentas].getNumero() << "\n";
                cantCuentas++;
            }
        } else if (op == 3) {
            int i = buscarCuenta(leerTexto("Numero de cuenta: "));
            long long monto = leerNumero("Monto a depositar: ");
            if (i == -1) cout << "Cuenta no encontrada.\n";
            else if (cuentas[i].depositar(monto, "Deposito en ventanilla")) cout << "Deposito exitoso.\n";
        } else if (op == 4) {
            for (int i = 0; i < cantCuentas; i++)
                cout << "  Cuenta " << cuentas[i].getNumero() << " | " << cuentas[i].getTitular()
                     << " | Saldo: " << cuentas[i].getSaldo() << "\n";
        }
    } while (op != 0);
}

void menuCliente(string usuario) {
    int op;
    do {
        cout << "\n--- CLIENTE ---\n1. Ver mis cuentas y saldos\n2. Ver movimientos\n"
             << "3. Transferir a otra cuenta\n4. Pagar un servicio\n0. Cerrar sesion\n";
        op = leerNumero("Opcion: ");
        if (op == 1) {
            for (int i = 0; i < cantCuentas; i++)
                if (cuentas[i].getTitular() == usuario)
                    cout << "  Cuenta " << cuentas[i].getNumero() << " | Saldo: " << cuentas[i].getSaldo() << "\n";
        } else if (op == 2) {
            int i = buscarCuenta(leerTexto("Numero de su cuenta: "));
            if (i == -1 || cuentas[i].getTitular() != usuario) cout << "Cuenta invalida.\n";
            else cuentas[i].imprimirMovimientos();
        } else if (op == 3) {
            string origen = leerTexto("Numero de su cuenta de origen: ");
            string destino = leerTexto("Numero de la cuenta destino: ");
            long long monto = leerNumero("Monto: ");
            int o = buscarCuenta(origen);
            int d = buscarCuenta(destino);
            if (o == -1 || cuentas[o].getTitular() != usuario) cout << "Cuenta de origen invalida.\n";
            else if (d == -1 || d == o) cout << "Cuenta destino invalida.\n";
            else if (cuentas[o].retirar(monto, "Transferencia a " + destino)) {
                cuentas[d].depositar(monto, "Transferencia de " + origen);
                cout << "Transferencia exitosa.\n";
            }
        } else if (op == 4) {
            string numero = leerTexto("Numero de su cuenta: ");
            cout << "1. Energia  2. Agua  3. Internet\n";
            int s = leerNumero("Servicio: ");
            long long monto = leerNumero("Valor de la factura: ");
            string nombres[3] = {"Energia", "Agua", "Internet"};
            int i = buscarCuenta(numero);
            if (i == -1 || cuentas[i].getTitular() != usuario) cout << "Cuenta invalida.\n";
            else if (s < 1 || s > 3) cout << "Servicio invalido.\n";
            else if (cuentas[i].retirar(monto, "Pago " + nombres[s - 1])) cout << "Pago exitoso.\n";
        }
    } while (op != 0);
}

int main() {
    usuarios[0].setDatos("admin", "admin123", "Administrador", "ADMIN");
    cantUsuarios = 1;
    int op;
    do {
        cout << "\n=== BANCO ===\n1. Iniciar sesion\n0. Salir\n";
        op = leerNumero("Opcion: ");
        if (op == 1) {
            string u = leerTexto("Usuario: ");
            string c = leerTexto("Clave: ");
            int i = buscarUsuario(u);
            if (i == -1 || !usuarios[i].validarClave(c)) cout << "Usuario o clave incorrectos.\n";
            else if (usuarios[i].getRol() == "ADMIN") menuAdmin();
            else if (usuarios[i].getRol() == "TRABAJADOR") menuTrabajador();
            else menuCliente(u);
        }
    } while (op != 0);
    return 0;
}

67
