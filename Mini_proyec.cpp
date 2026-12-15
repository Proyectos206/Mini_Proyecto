#include <iostream>
#include <string>
using namespace std;

// Admin inicial: usuario admin / clave admin123

class Usuario {
protected:
    string usuario, clave, nombre, rol;

public:
    Usuario() {}
    Usuario(string u, string c, string n, string r) : usuario(u), clave(c), nombre(n), rol(r) {}
    ~Usuario() {} 

    string getUsuario() const { return usuario; }
    string getNombre() const { return nombre; }
    string getRol() const { return rol; }
    bool validarClave(string c) const { return c == clave; }
};

class Admin : public Usuario {
public:
    Admin(string u, string c, string n) : Usuario(u, c, n, "ADMIN") {}
    ~Admin() {}
};

class Trabajador : public Usuario {
public:
    Trabajador(string u, string c, string n) : Usuario(u, c, n, "TRABAJADOR") {}
    ~Trabajador() {}
};

class Cliente : public Usuario {
public:
    Cliente(string u, string c, string n) : Usuario(u, c, n, "CLIENTE") {}
    ~Cliente() {}
};

class Cuenta {
private:
    int numero = 0;
    string titular;
    int saldo = 0;
    int movMontos[50];
    string movConceptos[50];
    int cantMov = 0;

    void registrar(int monto, string texto) {
        movMontos[cantMov] = monto;
        movConceptos[cantMov] = texto;
        cantMov++;
    }

public:
    ~Cuenta() {} 

    void setNumero(int n) { numero = n; }
    void setTitular(string t) { titular = t; }
    int getNumero() const { return numero; }
    string getTitular() const { return titular; }
    int getSaldo() const { return saldo; }

    bool depositar(int monto, string concepto) {
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; }
        saldo += monto;
        registrar(monto, concepto);
        return true;
    }

    bool retirar(int monto, string concepto) {
        if (monto <= 0) { cout << "El monto debe ser mayor a cero.\n"; return false; }
        if (monto > saldo) { cout << "Saldo insuficiente, su saldo es: " << saldo << "\n"; return false; }
        saldo -= monto;
        registrar(-monto, concepto);
        return true;
    }

    void imprimirMovimientos() const {
        if (cantMov == 0) cout << "  Sin movimientos.\n";
        for (int i = 0; i < cantMov; i++) {
            cout << "  " << i + 1 << ". ";
            if (movMontos[i] > 0) cout << "+";
            cout << movMontos[i] << "  " << movConceptos[i] << "\n";
        }
    }
};

Usuario usuarios[20];
int cantUsuarios = 0;

Cuenta cuentas[20];
int cantCuentas = 0;

int leerNumero(string mensaje) {
    int n;
    cout << mensaje;
    cin >> n;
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

int buscarCuenta(int num) {
    for (int i = 0; i < cantCuentas; i++)
        if (cuentas[i].getNumero() == num) return i;
    return -1;
}

void crearUsuario(string rol) {
    string u = leerTexto("Usuario: ");
    if (buscarUsuario(u) != -1) { cout << "El usuario ya existe.\n"; return; }
    string c = leerTexto("Clave: ");
    string n = leerTexto("Nombre: ");

    if (rol == "TRABAJADOR") usuarios[cantUsuarios] = Trabajador(u, c, n);
    else if (rol == "CLIENTE") usuarios[cantUsuarios] = Cliente(u, c, n);
    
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
            else {
                int dep = leerNumero("Deposito inicial (0 si no hay): ");
                cuentas[cantCuentas].setNumero(1001 + cantCuentas);
                cuentas[cantCuentas].setTitular(u);
                if (dep > 0) cuentas[cantCuentas].depositar(dep, "Deposito inicial");
                cout << "Cuenta creada. Numero: " << cuentas[cantCuentas].getNumero() << "\n";
                cantCuentas++;
            }
        } else if (op == 3) {
            int i = buscarCuenta(leerNumero("Numero de cuenta: "));
            int monto = leerNumero("Monto a depositar: ");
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
            int i = buscarCuenta(leerNumero("Numero de su cuenta: "));
            if (i == -1 || cuentas[i].getTitular() != usuario) cout << "Cuenta invalida.\n";
            else cuentas[i].imprimirMovimientos();
        } else if (op == 3) {
            int origen = leerNumero("Numero de su cuenta de origen: ");
            int destino = leerNumero("Numero de la cuenta destino: ");
            int monto = leerNumero("Monto: ");
            int o = buscarCuenta(origen);
            int d = buscarCuenta(destino);
            if (o == -1 || cuentas[o].getTitular() != usuario) cout << "Cuenta de origen invalida.\n";
            else if (d == -1 || d == o) cout << "Cuenta destino invalida.\n";
            else if (cuentas[o].retirar(monto, "Transferencia enviada")) {
                cuentas[d].depositar(monto, "Transferencia recibida");
                cout << "Transferencia exitosa.\n";
            }
        } else if (op == 4) {
            int numero = leerNumero("Numero de su cuenta: ");
            cout << "1. Energia  2. Agua  3. Internet\n";
            int s = leerNumero("Servicio: ");
            int monto = leerNumero("Valor de la factura: ");
            string nombres[3] = {"Energia", "Agua", "Internet"};
            int i = buscarCuenta(numero);
            if (i == -1 || cuentas[i].getTitular() != usuario) cout << "Cuenta invalida.\n";
            else if (s < 1 || s > 3) cout << "Servicio invalido.\n";
            else if (cuentas[i].retirar(monto, "Pago " + nombres[s - 1])) cout << "Pago exitoso.\n";
        }
    } while (op != 0);
}

int main() {
    usuarios[0] = Admin("admin", "admin123", "Administrador");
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
