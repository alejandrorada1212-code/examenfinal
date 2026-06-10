#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <iomanip>

using namespace std;

struct Usuario {
    int idUsuario;
    string nombre;
    string correo;
    string contrasena;
    string direccion;
    string metodoPago;
};

struct Producto {
    int idProducto;
    string nombre;
    string descripcion;
    double precio;
    int stock;
};

struct Comentario {
    int idComentario;
    string producto;
    string usuario;
    string comentario;
    string fecha;
};

struct Carrito {
    int idCarrito;
    int idUsuario;
    vector<Producto> productos;
    bool pagado;
    bool bono50;
};

struct OrdenDeCompra {
    int idOrden;
    int idUsuario;
    int idCarrito;
    vector<Producto> productos;
    double subtotal;
    double impuestos;
    double envio;
    double descuento;
    double total;
};

struct BonoUsuario {
    int idUsuario;
    bool disponible;
};

vector<Usuario> usuarios;
vector<Producto> productos;
vector<Comentario> comentarios;
vector<Carrito> carritos;
vector<OrdenDeCompra> ordenes;
vector<BonoUsuario> bonos;

const double IVA = 0.19;
const double COSTO_ENVIO = 10000;

string trim(string s) {
    while (!s.empty() && isspace(s[0])) s.erase(0,1);
    while (!s.empty() && isspace(s[s.size()-1])) s.erase(s.size()-1,1);
    return s;
}

string boolTexto(bool valor) {
    return valor ? "SI" : "NO";
}

bool textoBool(string valor) {
    valor = trim(valor);
    return valor == "SI" || valor == "1" || valor == "true";
}

string enteroATexto(int numero) {
    stringstream ss;
    ss << numero;
    return ss.str();
}

Producto buscarProductoPorId(int idProducto) {
    Producto vacio;
    vacio.idProducto = 0;
    vacio.nombre = "Producto no encontrado";
    vacio.descripcion = "";
    vacio.precio = 0;
    vacio.stock = 0;

    for (int i = 0; i < productos.size(); i++) {
        if (productos[i].idProducto == idProducto) {
            return productos[i];
        }
    }
    return vacio;
}

Usuario buscarUsuarioPorId(int idUsuario) {
    Usuario vacio;
    vacio.idUsuario = 0;
    vacio.nombre = "Usuario no encontrado";
    vacio.correo = "";
    vacio.contrasena = "";
    vacio.direccion = "";
    vacio.metodoPago = "";

    for (int i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].idUsuario == idUsuario) {
            return usuarios[i];
        }
    }
    return vacio;
}

vector<Producto> convertirIdsAProductos(string textoIds) {
    vector<Producto> lista;
    stringstream ss(textoIds);
    string temp;

    while (getline(ss, temp, ';')) {
        temp = trim(temp);
        if (temp != "") {
            int idProducto = atoi(temp.c_str());
            Producto p = buscarProductoPorId(idProducto);
            if (p.idProducto != 0) {
                lista.push_back(p);
            }
        }
    }
    return lista;
}

string convertirProductosAIds(vector<Producto> lista) {
    string texto = "";
    for (int i = 0; i < lista.size(); i++) {
        texto += enteroATexto(lista[i].idProducto);
        if (i < lista.size() - 1) texto += ";";
    }
    return texto;
}

void crearArchivoSiNoExiste(string nombreArchivo, string encabezado) {
    ifstream entrada(nombreArchivo.c_str());
    if (!entrada.is_open()) {
        ofstream salida(nombreArchivo.c_str());
        salida << encabezado << endl;
        salida.close();
    }
}

void cargarUsuarios() {
    ifstream file("Usuarios.txt");
    if (!file.is_open()) {
        cout << "Error al abrir Usuarios.txt\n";
        return;
    }

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Usuario u;
        string temp;

        getline(ss, temp, ','); u.idUsuario = atoi(temp.c_str());
        getline(ss, u.nombre, ',');
        getline(ss, u.correo, ',');
        getline(ss, u.contrasena, ',');
        getline(ss, u.direccion, ',');
        getline(ss, u.metodoPago);

        usuarios.push_back(u);
    }
}

void cargarProductos() {
    ifstream file("Productos.txt");
    if (!file.is_open()) {
        cout << "Error al abrir Productos.txt\n";
        return;
    }

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Producto p;
        string temp;

        getline(ss, temp, ','); p.idProducto = atoi(temp.c_str());
        getline(ss, p.nombre, ',');
        getline(ss, p.descripcion, ',');
        getline(ss, temp, ','); p.precio = atof(temp.c_str());
        getline(ss, temp); p.stock = atoi(temp.c_str());

        productos.push_back(p);
    }
}

void cargarComentarios() {
    ifstream file("Comentarios.txt");
    if (!file.is_open()) {
        cout << "Error al abrir Comentarios.txt\n";
        return;
    }

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Comentario c;
        string temp;

        getline(ss, temp, ','); c.idComentario = atoi(temp.c_str());
        getline(ss, c.producto, ',');
        getline(ss, c.usuario, ',');
        getline(ss, c.comentario, ',');
        getline(ss, c.fecha);

        c.fecha = trim(c.fecha);

        comentarios.push_back(c);
    }
}

void cargarCarritos() {
    crearArchivoSiNoExiste("Carritos.txt", "idCarrito,idUsuario,productos,pagado,bono50");
    ifstream file("Carritos.txt");

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        Carrito c;
        string temp, productosTexto, pagadoTexto, bonoTexto;

        getline(ss, temp, ','); c.idCarrito = atoi(temp.c_str());
        getline(ss, temp, ','); c.idUsuario = atoi(temp.c_str());
        getline(ss, productosTexto, ',');
        getline(ss, pagadoTexto, ',');
        getline(ss, bonoTexto);

        c.productos = convertirIdsAProductos(productosTexto);
        c.pagado = textoBool(pagadoTexto);
        c.bono50 = textoBool(bonoTexto);

        carritos.push_back(c);
    }
}

void cargarOrdenes() {
    crearArchivoSiNoExiste("OrdenesCompra.txt", "idOrden,idUsuario,idCarrito,productos,subtotal,impuestos,envio,descuento,total");
    ifstream file("OrdenesCompra.txt");

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        OrdenDeCompra o;
        string temp, productosTexto;

        getline(ss, temp, ','); o.idOrden = atoi(temp.c_str());
        getline(ss, temp, ','); o.idUsuario = atoi(temp.c_str());
        getline(ss, temp, ','); o.idCarrito = atoi(temp.c_str());
        getline(ss, productosTexto, ',');
        getline(ss, temp, ','); o.subtotal = atof(temp.c_str());
        getline(ss, temp, ','); o.impuestos = atof(temp.c_str());
        getline(ss, temp, ','); o.envio = atof(temp.c_str());
        getline(ss, temp, ','); o.descuento = atof(temp.c_str());
        getline(ss, temp); o.total = atof(temp.c_str());

        o.productos = convertirIdsAProductos(productosTexto);
        ordenes.push_back(o);
    }
}

void cargarBonos() {
    crearArchivoSiNoExiste("Bonos.txt", "idUsuario,disponible");
    ifstream file("Bonos.txt");

    string linea;
    getline(file, linea);

    while (getline(file, linea)) {
        stringstream ss(linea);
        BonoUsuario b;
        string temp;

        getline(ss, temp, ','); b.idUsuario = atoi(temp.c_str());
        getline(ss, temp); b.disponible = textoBool(temp);

        bonos.push_back(b);
    }
}

void guardarCarritos() {
    ofstream file("Carritos.txt");
    file << "idCarrito,idUsuario,productos,pagado,bono50" << endl;

    for (int i = 0; i < carritos.size(); i++) {
        file << carritos[i].idCarrito << ","
             << carritos[i].idUsuario << ","
             << convertirProductosAIds(carritos[i].productos) << ","
             << boolTexto(carritos[i].pagado) << ","
             << boolTexto(carritos[i].bono50) << endl;
    }
}

void guardarOrdenes() {
    ofstream file("OrdenesCompra.txt");
    file << "idOrden,idUsuario,idCarrito,productos,subtotal,impuestos,envio,descuento,total" << endl;

    for (int i = 0; i < ordenes.size(); i++) {
        file << ordenes[i].idOrden << ","
             << ordenes[i].idUsuario << ","
             << ordenes[i].idCarrito << ","
             << convertirProductosAIds(ordenes[i].productos) << ","
             << fixed << setprecision(2)
             << ordenes[i].subtotal << ","
             << ordenes[i].impuestos << ","
             << ordenes[i].envio << ","
             << ordenes[i].descuento << ","
             << ordenes[i].total << endl;
    }
}

void guardarBonos() {
    ofstream file("Bonos.txt");
    file << "idUsuario,disponible" << endl;

    for (int i = 0; i < bonos.size(); i++) {
        file << bonos[i].idUsuario << "," << boolTexto(bonos[i].disponible) << endl;
    }
}

int login() {
    string correo, pass;

    cout << "Correo: ";
    cin >> correo;
    cout << "Contrasena: ";
    cin >> pass;

    for (int i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].correo == correo && usuarios[i].contrasena == pass) {
            return usuarios[i].idUsuario;
        }
    }

    return -1;
}

void listarProductosBajoStock() {
    cout << "\nProductos con stock menor a 15:\n";
    for (int i = 0; i < productos.size(); i++) {
        if (productos[i].stock < 15) {
            cout << productos[i].idProducto << " - "
                 << productos[i].nombre << " - Stock: "
                 << productos[i].stock << endl;
        }
    }
}

void comentariosDesdeFecha() {
    string fecha;
    cout << "Ingrese fecha (YYYY-MM-DD): ";
    cin >> fecha;

    bool existe = false;

    for (int i = 0; i < comentarios.size(); i++) {
        if (comentarios[i].fecha == fecha) {
            existe = true;
            break;
        }
    }

    if (!existe) {
        cout << "\nNo hay comentarios en esa fecha.\n";
        return;
    }

    cout << "\nComentarios:\n";
    for (int i = 0; i < comentarios.size(); i++) {
        if (comentarios[i].fecha == fecha) {
            cout << comentarios[i].producto << " - "
                 << comentarios[i].usuario << ": "
                 << comentarios[i].comentario << endl;
        }
    }
}

void listarUsuarios() {
    cout << "\nUsuarios:\n";

    for (int i = 0; i < usuarios.size(); i++) {
        string nombre = usuarios[i].nombre;

        for (int j = 0; j < nombre.length(); j++) {
            nombre[j] = toupper((unsigned char)nombre[j]);
        }

        cout << usuarios[i].idUsuario << " - "
             << nombre << " - "
             << usuarios[i].correo << endl;
    }
}

int contarCarritosUsuario(int idUsuario) {
    int contador = 0;
    for (int i = 0; i < carritos.size(); i++) {
        if (carritos[i].idUsuario == idUsuario) {
            contador++;
        }
    }
    return contador;
}

int buscarCarrito(int idUsuario) {
    for (int i = 0; i < carritos.size(); i++) {
        if (carritos[i].idUsuario == idUsuario && !carritos[i].pagado) {
            return i;
        }
    }
    return -1;
}

int generarIdCarrito() {
    if (carritos.empty()) return 1;

    int mayor = carritos[0].idCarrito;
    for (int i = 1; i < carritos.size(); i++) {
        if (carritos[i].idCarrito > mayor) mayor = carritos[i].idCarrito;
    }
    return mayor + 1;
}

int generarIdOrden() {
    if (ordenes.empty()) return 1;

    int mayor = ordenes[0].idOrden;
    for (int i = 1; i < ordenes.size(); i++) {
        if (ordenes[i].idOrden > mayor) mayor = ordenes[i].idOrden;
    }
    return mayor + 1;
}

int buscarBonoUsuario(int idUsuario) {
    for (int i = 0; i < bonos.size(); i++) {
        if (bonos[i].idUsuario == idUsuario) {
            return i;
        }
    }
    return -1;
}

bool usuarioTieneBono(int idUsuario) {
    int pos = buscarBonoUsuario(idUsuario);
    if (pos == -1) return false;
    return bonos[pos].disponible;
}

void asignarBono(int idUsuario) {
    int pos = buscarBonoUsuario(idUsuario);

    if (pos == -1) {
        BonoUsuario b;
        b.idUsuario = idUsuario;
        b.disponible = true;
        bonos.push_back(b);
    } else {
        bonos[pos].disponible = true;
    }
    guardarBonos();
}

void consumirBono(int idUsuario) {
    int pos = buscarBonoUsuario(idUsuario);
    if (pos != -1) {
        bonos[pos].disponible = false;
    }
    guardarBonos();
}

void agregarProducto(int idUsuario) {
    int idProd, cantidad;

    cout << "ID Producto: ";
    cin >> idProd;
    cout << "Cantidad: ";
    cin >> cantidad;

    for (int i = 0; i < productos.size(); i++) {

        if (productos[i].idProducto == idProd) {

            if (productos[i].stock < cantidad) {
                cout << "Stock insuficiente\n";
                return;
            }

            int pos = buscarCarrito(idUsuario);

            if (pos == -1) {
                if (contarCarritosUsuario(idUsuario) >= 2) {
                    cout << "El usuario ya tiene el maximo de 2 carritos.\n";
                    return;
                }

                Carrito c;
                c.idCarrito = generarIdCarrito();
                c.idUsuario = idUsuario;
                c.pagado = false;
                c.bono50 = usuarioTieneBono(idUsuario);
                carritos.push_back(c);
                pos = carritos.size() - 1;
            }

            for (int j = 0; j < cantidad; j++) {
                carritos[pos].productos.push_back(productos[i]);
            }

            productos[i].stock -= cantidad;
            guardarCarritos();

            cout << "Producto agregado al carrito\n";
            if (carritos[pos].bono50) {
                cout << "Este carrito tiene bono de descuento del 50%.\n";
            }
            return;
        }
    }

    cout << "Producto no encontrado\n";
}

void listarCarrito(int idUsuario) {
    int pos = buscarCarrito(idUsuario);

    if (pos == -1 || carritos[pos].productos.empty()) {
        cout << "No tiene productos en el carrito.\n";
        return;
    }

    cout << "\nCarrito #" << carritos[pos].idCarrito << endl;
    cout << "Bono 50%: " << boolTexto(carritos[pos].bono50) << endl;

    double total = 0;

    for (int i = 0; i < carritos[pos].productos.size(); i++) {
        cout << carritos[pos].productos[i].nombre
             << " - $" << carritos[pos].productos[i].precio << endl;

        total += carritos[pos].productos[i].precio;
    }

    cout << "Subtotal: $" << total << endl;
    if (carritos[pos].bono50) {
        cout << "Descuento bono 50%: $" << total * 0.50 << endl;
    }
}

void listarProductosCarritoPorUsuario() {
    int idUsuario;
    cout << "Ingrese id del usuario: ";
    cin >> idUsuario;

    bool encontro = false;

    for (int i = 0; i < carritos.size(); i++) {
        if (carritos[i].idUsuario == idUsuario) {
            encontro = true;
            cout << "\nCarrito #" << carritos[i].idCarrito
                 << " - Pagado: " << boolTexto(carritos[i].pagado)
                 << " - Bono 50%: " << boolTexto(carritos[i].bono50) << endl;

            if (carritos[i].productos.empty()) {
                cout << "Sin productos.\n";
            }

            for (int j = 0; j < carritos[i].productos.size(); j++) {
                cout << carritos[i].productos[j].idProducto << " - "
                     << carritos[i].productos[j].nombre << " - $"
                     << carritos[i].productos[j].precio << endl;
            }
        }
    }

    if (!encontro) {
        cout << "El usuario no tiene carritos registrados.\n";
    }
}

void pagarCarrito(int idUsuario) {
    int pos = buscarCarrito(idUsuario);

    if (pos == -1 || carritos[pos].productos.empty()) {
        cout << "No tiene carrito pendiente para pagar.\n";
        return;
    }

    double valorMinimoBono;
    cout << "Valor minimo para regalar bono 50%: ";
    cin >> valorMinimoBono;

    OrdenDeCompra o;
    o.idOrden = generarIdOrden();
    o.idUsuario = idUsuario;
    o.idCarrito = carritos[pos].idCarrito;
    o.productos = carritos[pos].productos;
    o.subtotal = 0;

    for (int i = 0; i < carritos[pos].productos.size(); i++) {
        o.subtotal += carritos[pos].productos[i].precio;
    }

    o.descuento = 0;
    if (carritos[pos].bono50) {
        o.descuento = o.subtotal * 0.50;
        consumirBono(idUsuario);
    }

    o.impuestos = (o.subtotal - o.descuento) * IVA;
    o.envio = COSTO_ENVIO;
    o.total = (o.subtotal - o.descuento) + o.impuestos + o.envio;

    ordenes.push_back(o);
    carritos[pos].pagado = true;

    if (o.total > valorMinimoBono) {
        asignarBono(idUsuario);
    }

    guardarOrdenes();
    guardarCarritos();

    cout << "\nOrden de compra generada correctamente.\n";
    cout << "Orden #" << o.idOrden << endl;
    cout << "Subtotal: $" << o.subtotal << endl;
    cout << "Descuento: $" << o.descuento << endl;
    cout << "Impuestos: $" << o.impuestos << endl;
    cout << "Envio: $" << o.envio << endl;
    cout << "Total: $" << o.total << endl;

    if (o.total > valorMinimoBono) {
        cout << "El usuario recibio bono del 50% para su proximo carrito.\n";
    }
}

void listarProductosMasVendidos() {
    cout << "\nProductos vendidos:\n";

    for (int i = 0; i < productos.size(); i++) {
        int cantidad = 0;
        string listaOrdenes = "";

        for (int j = 0; j < ordenes.size(); j++) {
            bool apareceEnOrden = false;

            for (int k = 0; k < ordenes[j].productos.size(); k++) {
                if (ordenes[j].productos[k].idProducto == productos[i].idProducto) {
                    cantidad++;
                    apareceEnOrden = true;
                }
            }

            if (apareceEnOrden) {
                if (listaOrdenes != "") listaOrdenes += ", ";
                listaOrdenes += enteroATexto(ordenes[j].idOrden);
            }
        }

        if (cantidad > 0) {
            cout << productos[i].idProducto << " - "
                 << productos[i].nombre << " - Vendidos: "
                 << cantidad << " - Ordenes: "
                 << listaOrdenes << endl;
        }
    }
}

void listarGanancias() {
    double subtotal = 0;
    double impuestos = 0;
    double total = 0;

    for (int i = 0; i < ordenes.size(); i++) {
        subtotal += ordenes[i].subtotal;
        impuestos += ordenes[i].impuestos;
        total += ordenes[i].total;
    }

    cout << "\nGanancias de la plataforma:\n";
    cout << "Subtotal de todas las ordenes: $" << subtotal << endl;
    cout << "Impuestos de todas las ordenes: $" << impuestos << endl;
    cout << "Total de todas las ordenes: $" << total << endl;
}


bool compararStockAscendente(Producto a, Producto b) {
    return a.stock < b.stock;
}

void informeCincoProductosMenorStock() {
    vector<Producto> copia = productos;
    sort(copia.begin(), copia.end(), compararStockAscendente);

    cout << "\n5 productos con menor stock:\n";
    cout << "idProducto\tNombre\tStock\n";

    int limite = 5;
    if (copia.size() < 5) {
        limite = copia.size();
    }

    for (int i = 0; i < limite; i++) {
        cout << copia[i].idProducto << "\t"
             << copia[i].nombre << "\t"
             << copia[i].stock << endl;
    }
}

void informeCantidadComentariosPorFecha() {
    string fecha;
    int cantidad = 0;

    cout << "Ingrese fecha (YYYY-MM-DD): ";
    cin >> fecha;

    for (int i = 0; i < comentarios.size(); i++) {
        if (comentarios[i].fecha == fecha) {
            cantidad++;
        }
    }

    cout << "\nInforme de comentarios por fecha:\n";
    cout << "Fecha\t\tCantidad de comentarios\n";
    cout << fecha << "\t" << cantidad << endl;
}

void informePrecioMaximoMinimoProductos() {
    if (productos.empty()) {
        cout << "\nNo hay productos registrados.\n";
        return;
    }

    Producto productoMaximo = productos[0];
    Producto productoMinimo = productos[0];

    for (int i = 1; i < productos.size(); i++) {
        if (productos[i].precio > productoMaximo.precio) {
            productoMaximo = productos[i];
        }
        if (productos[i].precio < productoMinimo.precio) {
            productoMinimo = productos[i];
        }
    }

    cout << "\nInforme de precio maximo y minimo:\n";
    cout << "Precio maximo: " << productoMaximo.idProducto << " - "
         << productoMaximo.nombre << " - $" << productoMaximo.precio << endl;
    cout << "Precio minimo: " << productoMinimo.idProducto << " - "
         << productoMinimo.nombre << " - $" << productoMinimo.precio << endl;
}

void menuReportesFinales() {
    int opcionReporte;

    do {
        cout << "\n--- MENU DE REPORTES ---\n";
        cout << "1. Mostrar los 5 productos con menor stock\n";
        cout << "2. Mostrar cantidad de comentarios por fecha\n";
        cout << "3. Mostrar precio maximo y minimo de productos\n";
        cout << "0. Volver al menu principal\n";
        cin >> opcionReporte;

        switch (opcionReporte) {
            case 1: informeCincoProductosMenorStock(); break;
            case 2: informeCantidadComentariosPorFecha(); break;
            case 3: informePrecioMaximoMinimoProductos(); break;
        }

    } while (opcionReporte != 0);
}

int main() {

    cargarUsuarios();
    cargarProductos();
    cargarComentarios();
    cargarCarritos();
    cargarOrdenes();
    cargarBonos();

    int idUsuario = login();

    if (idUsuario == -1) {
        cout << "Usuario invalido\n";
        return 0;
    }

    int opcion;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Productos bajo stock\n";
        cout << "2. Comentarios por fecha exacta\n";
        cout << "3. Listar usuarios\n";
        cout << "4. Agregar producto al carrito\n";
        cout << "5. Ver carrito activo\n";
        cout << "6. Listar productos del carrito por usuario\n";
        cout << "7. Pagar carrito y generar orden de compra\n";
        cout << "8. Listar productos mas vendidos\n";
        cout << "9. Listar ganancias de la plataforma\n";
        cout << "10. Menu de reportes finales profe esto corresponde al examen final \n";
        cout << "0. Salir\n";

        cin >> opcion;

        switch (opcion) {
            case 1: listarProductosBajoStock(); break;
            case 2: comentariosDesdeFecha(); break;
            case 3: listarUsuarios(); break;
            case 4: agregarProducto(idUsuario); break;
            case 5: listarCarrito(idUsuario); break;
            case 6: listarProductosCarritoPorUsuario(); break;
            case 7: pagarCarrito(idUsuario); break;
            case 8: listarProductosMasVendidos(); break;
            case 9: listarGanancias(); break;
            case 10: menuReportesFinales(); break;
        }

    } while (opcion != 0);

    return 0;
}
