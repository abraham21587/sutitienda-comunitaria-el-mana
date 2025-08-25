#include <bits/stdc++.h>
using namespace std;

/* ============================================================
   🥘 Cajero Surtitienda Comunitaria (versión C++ por consola)
   Archivos:
     - clientes.csv  (persistencia de clientes)
     - ventas.csv    (persistencia de ventas)
   Columnas clientes:
     ID, NOMBRE Y APELLIDO COMPLETO, TIPO(1), NUMERO,
     TELEFONO CONTACTO, BARRIO Y/O DIRECCION, COMUNA, DIAS QUE VINO
   Columnas ventas:
     # de pedido, Fecha, Cliente, Vendedor, Producto,
     Cantidad, Total, PagoCon, Devuelta
   ============================================================ */

struct Cliente {
    int id = 0;
    string nombre;
    string tipo;     // CC/TI
    string numero;
    string telefono;
    string barrio;
    string comuna;
    int dias_vino = 0;
};

struct Venta {
    int pedido = 0;
    string fecha;    // YYYY-MM-DD
    string cliente;  // nombre del cliente
    string vendedor; // Jairo / Estefanía
    string producto; // "Almuerzo"
    int cantidad = 0;
    long long total = 0;
    long long pagoCon = 0;
    long long devuelta = 0;
};

// ---------- Utilidades simples ----------
static const string CLIENTES_FILE = "clientes.csv";
static const string VENTAS_FILE   = "ventas.csv";
static const long long PRECIO_ALMUERZO = 2500;

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// CSV simple: separador coma. Evita comas en texto libre para no romper parsing.
vector<string> splitCSV(const string& line) {
    vector<string> out;
    string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '\"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    out.push_back(cur);
    for (auto& s : out) s = trim(s);
    return out;
}
string escapeCSV(const string& s) {
    bool needQuotes = s.find(',') != string::npos || s.find('"') != string::npos || s.find('\n') != string::npos;
    string t = s;
    // duplicar comillas
    size_t pos = 0;
    while ((pos = t.find('"', pos)) != string::npos) {
        t.insert(pos, "\"");
        pos += 2;
    }
    if (needQuotes) return "\"" + t + "\"";
    return t;
}

string fecha_actual() {
    time_t now = time(nullptr);
    tm* lt = localtime(&now);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", lt);
    return string(buf);
}

// ---------- IO de archivos ----------
void asegurar_headers() {
    // clientes.csv
    ifstream ic(CLIENTES_FILE);
    if (!ic.good()) {
        ofstream oc(CLIENTES_FILE);
        oc << "ID,NOMBRE Y APELLIDO COMPLETO,TIPO(1),NUMERO,TELEFONO CONTACTO,BARRIO Y/O DIRECCION,COMUNA,DIAS QUE VINO\n";
    }
    // ventas.csv
    ifstream iv(VENTAS_FILE);
    if (!iv.good()) {
        ofstream ov(VENTAS_FILE);
        ov << "# de pedido,Fecha,Cliente,Vendedor,Producto,Cantidad,Total,PagoCon,Devuelta\n";
    }
}

vector<Cliente> cargar_clientes() {
    asegurar_headers();
    vector<Cliente> v;
    ifstream f(CLIENTES_FILE);
    string line;
    getline(f, line); // header
    while (getline(f, line)) {
        if (trim(line).empty()) continue;
        auto cols = splitCSV(line);
        if (cols.size() < 8) continue;
        Cliente c;
        c.id        = stoi(cols[0]);
        c.nombre    = cols[1];
        c.tipo      = cols[2];
        c.numero    = cols[3];
        c.telefono  = cols[4];
        c.barrio    = cols[5];
        c.comuna    = cols[6];
        c.dias_vino = stoi(cols[7]);
        v.push_back(c);
    }
    return v;
}

void guardar_clientes(const vector<Cliente>& v) {
    ofstream f(CLIENTES_FILE);
    f << "ID,NOMBRE Y APELLIDO COMPLETO,TIPO(1),NUMERO,TELEFONO CONTACTO,BARRIO Y/O DIRECCION,COMUNA,DIAS QUE VINO\n";
    for (auto& c : v) {
        f << c.id << ","
          << escapeCSV(c.nombre) << ","
          << escapeCSV(c.tipo) << ","
          << escapeCSV(c.numero) << ","
          << escapeCSV(c.telefono) << ","
          << escapeCSV(c.barrio) << ","
          << escapeCSV(c.comuna) << ","
          << c.dias_vino << "\n";
    }
}

vector<Venta> cargar_ventas() {
    asegurar_headers();
    vector<Venta> v;
    ifstream f(VENTAS_FILE);
    string line;
    getline(f, line); // header
    while (getline(f, line)) {
        if (trim(line).empty()) continue;
        auto cols = splitCSV(line);
        if (cols.size() < 9) continue;
        Venta x;
        x.pedido   = stoi(cols[0]);
        x.fecha    = cols[1];
        x.cliente  = cols[2];
        x.vendedor = cols[3];
        x.producto = cols[4];
        x.cantidad = stoi(cols[5]);
        x.total    = stoll(cols[6]);
        x.pagoCon  = stoll(cols[7]);
        x.devuelta = stoll(cols[8]);
        v.push_back(x);
    }
    return v;
}

void guardar_ventas(const vector<Venta>& v) {
    ofstream f(VENTAS_FILE);
    f << "# de pedido,Fecha,Cliente,Vendedor,Producto,Cantidad,Total,PagoCon,Devuelta\n";
    for (auto& x : v) {
        f << x.pedido << ","
          << escapeCSV(x.fecha) << ","
          << escapeCSV(x.cliente) << ","
          << escapeCSV(x.vendedor) << ","
          << escapeCSV(x.producto) << ","
          << x.cantidad << ","
          << x.total << ","
          << x.pagoCon << ","
          << x.devuelta << "\n";
    }
}

// ---------- helpers ----------
int siguiente_id_cliente(const vector<Cliente>& v) {
    int mx = 0;
    for (auto& c : v) mx = max(mx, c.id);
    return mx + 1;
}
int siguiente_pedido(const vector<Venta>& v) {
    int mx = 0;
    for (auto& x : v) mx = max(mx, x.pedido);
    return mx + 1;
}

string tolower_copy(string s) {
    for (auto& ch : s) ch = (char)tolower((unsigned char)ch);
    return s;
}

bool existe_duplicado(const vector<Cliente>& v, const string& nombre, const string& numero, const string& tel) {
    string n = tolower_copy(trim(nombre));
    string num = trim(numero);
    string t = trim(tel);
    for (auto& c : v) {
        if (tolower_copy(trim(c.nombre)) == n) return true;
        if (trim(c.numero) == num && !num.empty()) return true;
        if (trim(c.telefono) == t && !t.empty()) return true;
    }
    return false;
}

int buscar_cliente_por_nombre(const vector<Cliente>& v, const string& nombre) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (trim(v[i].nombre) == trim(nombre)) return (int)i;
    }
    return -1;
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ---------- Menús ----------
void menu_principal() {
    cout << "\n==== 🥘 Cajero Surtitienda Comunitaria ====\n";
    cout << "1) Registrar Venta\n";
    cout << "2) Registrar Cliente\n";
    cout << "3) Actualizar/Eliminar Cliente\n";
    cout << "4) Premios\n";
    cout << "5) Resumen de Ventas\n";
    cout << "6) Eliminar Venta\n";
    cout << "7) Salir\n";
    cout << "Seleccione una opcion: ";
}

// ---------- Acciones ----------
void accion_registrar_cliente() {
    auto clientes = cargar_clientes();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Cliente c;
    c.id = siguiente_id_cliente(clientes);

    cout << "👤 Nombre y apellido completo: ";
    getline(cin, c.nombre); if (c.nombre.empty()) c.nombre = "N/A";
    cout << "🆔 Tipo de documento (CC/TI): ";
    getline(cin, c.tipo); if (c.tipo.empty()) c.tipo = "CC";
    cout << "🔢 Numero: ";
    getline(cin, c.numero); if (c.numero.empty()) c.numero = "N/A";
    cout << "📞 Telefono de contacto: ";
    getline(cin, c.telefono); if (c.telefono.empty()) c.telefono = "N/A";
    cout << "📍 Barrio y/o direccion: ";
    getline(cin, c.barrio); if (c.barrio.empty()) c.barrio = "N/A";
    cout << "🏘️ Comuna: ";
    getline(cin, c.comuna); if (c.comuna.empty()) c.comuna = "N/A";
    c.dias_vino = 0;

    if (existe_duplicado(clientes, c.nombre, c.numero, c.telefono)) {
        cout << "⚠️ Cliente duplicado. No se registró.\n";
    } else {
        clientes.push_back(c);
        guardar_clientes(clientes);
        cout << "✅ Cliente registrado correctamente. ID = " << c.id << "\n";
    }
    // no pausar aquí para fluidez si se encadena acciones
}

void accion_registrar_venta() {
    auto clientes = cargar_clientes();
    auto ventas   = cargar_ventas();

    if (clientes.empty()) {
        cout << "⚠️ No hay clientes registrados. Registre un cliente primero.\n";
        return;
    }

    cout << "\nClientes:\n";
    for (auto& c : clientes) {
        cout << "  [" << c.id << "] " << c.nombre << "  (dias vino: " << c.dias_vino << ")\n";
    }

    cout << "Ingrese ID de cliente: ";
    int idc; cin >> idc;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    auto it = find_if(clientes.begin(), clientes.end(), [&](const Cliente& c){return c.id==idc;});
    if (it == clientes.end()) {
        cout << "❌ ID no valido.\n";
        return;
    }

    string vendedor;
    cout << "👨‍💼 Vendedor (Jairo/Estefania): ";
    getline(cin, vendedor);
    if (vendedor.empty()) vendedor = "Jairo";

    int cantidad;
    cout << "🍱 Cantidad de almuerzos: ";
    cin >> cantidad;
    if (cantidad < 1) cantidad = 1;

    long long total = cantidad * PRECIO_ALMUERZO;

    long long pago;
    cout << "💵 Pago con: ";
    cin >> pago;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    long long devuelta = max(0LL, pago - total);

    Venta v;
    v.pedido   = siguiente_pedido(ventas);
    v.fecha    = fecha_actual();
    v.cliente  = it->nombre;
    v.vendedor = vendedor;
    v.producto = "Almuerzo";
    v.cantidad = cantidad;
    v.total    = total;
    v.pagoCon  = pago;
    v.devuelta = devuelta;

    ventas.push_back(v);
    guardar_ventas(ventas);

    // Incrementar "DIAS QUE VINO" en 1 por venta (como el Python)
    it->dias_vino += 1;
    guardar_clientes(clientes);

    cout << "✅ Venta registrada. Pedido #" << v.pedido
         << " | Total: $" << v.total << " | Devuelta: $" << v.devuelta << "\n";
}

void accion_actualizar_eliminar_cliente() {
    auto clientes = cargar_clientes();
    if (clientes.empty()) {
        cout << "⚠️ No hay clientes.\n";
        return;
    }
    cout << "\nClientes:\n";
    for (auto& c : clientes) cout << "  [" << c.id << "] " << c.nombre << "\n";
    cout << "Ingrese ID de cliente a gestionar: ";
    int idc; cin >> idc;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int idx = -1;
    for (int i = 0; i < (int)clientes.size(); ++i) if (clientes[i].id == idc) { idx = i; break; }
    if (idx == -1) { cout << "❌ ID no valido.\n"; return; }

    cout << "\n1) Actualizar  2) Eliminar\nOpcion: ";
    int op; cin >> op; cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (op == 1) {
        Cliente& c = clientes[idx];
        cout << "Nombre (" << c.nombre << "): ";
        string s; getline(cin, s); if (!s.empty()) c.nombre = s;
        cout << "Tipo (" << c.tipo << "): ";
        getline(cin, s); if (!s.empty()) c.tipo = s;
        cout << "Numero (" << c.numero << "): ";
        getline(cin, s); if (!s.empty()) c.numero = s;
        cout << "Telefono (" << c.telefono << "): ";
        getline(cin, s); if (!s.empty()) c.telefono = s;
        cout << "Barrio (" << c.barrio << "): ";
        getline(cin, s); if (!s.empty()) c.barrio = s;
        cout << "Comuna (" << c.comuna << "): ";
        getline(cin, s); if (!s.empty()) c.comuna = s;

        guardar_clientes(clientes);
        cout << "✅ Cliente actualizado.\n";
    } else if (op == 2) {
        // **Advertencia**: si eliminas cliente, no tocamos ventas históricas.
        clientes.erase(remove_if(clientes.begin(), clientes.end(),
                                 [&](const Cliente& c){return c.id==idc;}), clientes.end());
        guardar_clientes(clientes);
        cout << "✅ Cliente eliminado.\n";
    } else {
        cout << "Opcion invalida.\n";
    }
}

void accion_premios() {
    auto ventas = cargar_ventas();
    if (ventas.empty()) {
        cout << "❗ No hay ventas.\n";
        return;
    }
    // sumar almuerzos por cliente
    unordered_map<string, long long> suma;
    for (auto& v : ventas) suma[v.cliente] += v.cantidad;

    struct Row { string cliente; long long alm; long long premios; };
    vector<Row> rows;
    rows.reserve(suma.size());
    for (auto& kv : suma) {
        long long alm = kv.second;
        long long prem = alm / 30;
        rows.push_back({kv.first, alm, prem});
    }
    sort(rows.begin(), rows.end(), [](const Row& a, const Row& b){
        if (a.alm != b.alm) return a.alm > b.alm;
        return a.cliente < b.cliente;
    });

    cout << "\n🎁 Premios por Almuerzos Comprados\n";
    cout << left << setw(30) << "Cliente" << setw(20) << "Almuerzos" << "Premios\n";
    for (auto& r : rows) {
        cout << left << setw(30) << r.cliente << setw(20) << r.alm << r.premios << "\n";
    }
}

void accion_resumen_ventas() {
    auto ventas = cargar_ventas();
    if (ventas.empty()) {
        cout << "❗ No hay ventas.\n";
        return;
    }
    // mostrar tabla simple
    cout << "\n📊 Ventas registradas\n";
    for (auto& v : ventas) {
        cout << "Pedido #" << v.pedido << " | Fecha: " << v.fecha
             << " | Cliente: " << v.cliente
             << " | Cantidad: " << v.cantidad
             << " | Total: $" << v.total
             << " | Vendedor: " << v.vendedor << "\n";
    }
    // totales por día
    map<string, long long> total_por_dia;
    for (auto& v : ventas) total_por_dia[v.fecha] += v.total;

    if (!total_por_dia.empty()) {
        cout << "\n📈 Ventas por dia\n";
        for (auto& kv : total_por_dia) {
            cout << kv.first << "  ->  $" << kv.second << "\n";
        }
        // max y min
        auto itMax = max_element(total_por_dia.begin(), total_por_dia.end(),
                                 [](auto& a, auto& b){return a.second < b.second;});
        auto itMin = min_element(total_por_dia.begin(), total_por_dia.end(),
                                 [](auto& a, auto& b){return a.second < b.second;});
        cout << "\n📅 Dia con mas ventas: " << itMax->first << " - 💰 $" << itMax->second << "\n";
        cout << "📅 Dia con menos ventas: " << itMin->first << " - 💸 $" << itMin->second << "\n";
    }
}

void accion_eliminar_venta() {
    auto ventas   = cargar_ventas();
    auto clientes = cargar_clientes();

    if (ventas.empty()) {
        cout << "❗ No hay ventas.\n";
        return;
    }
    cout << "\nVentas:\n";
    for (auto& v : ventas) {
        cout << "  Pedido #" << v.pedido << " | Cliente: " << v.cliente
             << " | Fecha: " << v.fecha << " | Total: $" << v.total << "\n";
    }
    cout << "Ingrese # de pedido a eliminar: ";
    int pid; cin >> pid;

    // Encontrar venta
    auto it = find_if(ventas.begin(), ventas.end(), [&](const Venta& x){return x.pedido==pid;});
    if (it == ventas.end()) {
        cout << "❌ Pedido no encontrado.\n";
        return;
    }

    // Decrementar DIAS QUE VINO del cliente asociado (en 1, igual que Python)
    int idx = buscar_cliente_por_nombre(clientes, it->cliente);
    if (idx != -1) {
        if (clientes[idx].dias_vino > 0) clientes[idx].dias_vino -= 1;
        guardar_clientes(clientes);
    }

    // Eliminar venta
    ventas.erase(it);
    guardar_ventas(ventas);

    cout << "✅ Venta eliminada y 'DIAS QUE VINO' ajustado.\n";
}

// ---------- main ----------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    asegurar_headers();

    while (true) {
        menu_principal();
        int op;
        if (!(cin >> op)) break;

        switch (op) {
            case 1: accion_registrar_venta(); break;
            case 2: accion_registrar_cliente(); break;
            case 3: accion_actualizar_eliminar_cliente(); break;
            case 4: accion_premios(); break;
            case 5: accion_resumen_ventas(); break;
            case 6: accion_eliminar_venta(); break;
            case 7: cout << "👋 Saliendo...\n"; return 0;
            default: cout << "Opcion invalida.\n"; break;
        }
    }
    return 0;
}
