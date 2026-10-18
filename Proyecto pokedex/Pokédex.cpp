#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Pokemon {
	int numero;
	string nombre;
	string tipo1;
	string tipo2;
	int total;
	int hp;
	int ataque;
	int defensa;
	int ataqueEspecial;
	int defensaEspecial;
	int velocidad;
	int generacion;
	bool legendario;
};

const vector<string> nombresCampos = {
	"Nombre", "Tipo 1", "Tipo 2", "Numero Pokedex", "Total", "HP",
	"Ataque", "Defensa", "Ataque especial", "Defensa especial",
	"Velocidad", "Generacion", "Legendario"
};

vector<string> separarCSV(const string& linea) {
	vector<string> campos;
	string campo;
	bool entreComillas = false;

	for (size_t i = 0; i < linea.size(); ++i) {
		char caracter = linea[i];
		if (caracter == '"') {
			if (entreComillas && i + 1 < linea.size() && linea[i + 1] == '"') {
				campo += '"';
				++i;
			} else {
				entreComillas = !entreComillas;
			}
		} else if (caracter == ',' && !entreComillas) {
			campos.push_back(campo);
			campo.clear();
		} else {
			campo += caracter;
		}
	}
	campos.push_back(campo);
	return campos;
}

bool cargarPokemon(const string& ruta, vector<Pokemon>& pokemones) {
	ifstream archivo(ruta.c_str());
	if (!archivo.is_open()) {
		return false;
	}

	string linea;
	getline(archivo, linea);
	while (getline(archivo, linea)) {
		if (!linea.empty() && linea[linea.size() - 1] == '\r') {
			linea.erase(linea.size() - 1);
		}
		vector<string> campos = separarCSV(linea);
		if (campos.size() != 13) {
			continue;
		}

		try {
			Pokemon pokemon;
			pokemon.numero = stoi(campos[0]);
			pokemon.nombre = campos[1];
			pokemon.tipo1 = campos[2];
			pokemon.tipo2 = campos[3];
			pokemon.total = stoi(campos[4]);
			pokemon.hp = stoi(campos[5]);
			pokemon.ataque = stoi(campos[6]);
			pokemon.defensa = stoi(campos[7]);
			pokemon.ataqueEspecial = stoi(campos[8]);
			pokemon.defensaEspecial = stoi(campos[9]);
			pokemon.velocidad = stoi(campos[10]);
			pokemon.generacion = stoi(campos[11]);
			pokemon.legendario = campos[12] == "True" || campos[12] == "true";
			pokemones.push_back(pokemon);
		} catch (const exception&) {
			continue;
		}
	}
	return true;
}

string minusculas(string texto) {
	transform(texto.begin(), texto.end(), texto.begin(), [](unsigned char caracter) {
		return static_cast<char>(tolower(caracter));
	});
	return texto;
}

int leerEntero(const string& mensaje, int minimo, int maximo) {
	while (true) {
		cout << mensaje;
		string entrada;
		getline(cin, entrada);
		stringstream conversor(entrada);
		int valor;
		char sobrante;
		if (conversor >> valor && !(conversor >> sobrante) && valor >= minimo && valor <= maximo) {
			return valor;
		}
		cout << "Ingresa un numero entre " << minimo << " y " << maximo << ".\n";
	}
}

int leerOpcionMenu() {
	while (true) {
		cout << "Opcion: ";
		string entrada;
		getline(cin, entrada);
		stringstream conversor(entrada);
		int opcion;
		char sobrante;
		if (conversor >> opcion && !(conversor >> sobrante) &&
			((opcion >= 1 && opcion <= 6) || opcion == 7)) {
			return opcion;
		}
		cout << "Ingresa un numero entre 1 y 6.\n";
	}
}

string leerTexto(const string& mensaje) {
	cout << mensaje;
	string texto;
	getline(cin, texto);
	return texto;
}

void limpiarTerminal() {
	system("cls");
}

int valorNumerico(const Pokemon& pokemon, int campo) {
	switch (campo) {
		case 3: return pokemon.numero;
		case 4: return pokemon.total;
		case 5: return pokemon.hp;
		case 6: return pokemon.ataque;
		case 7: return pokemon.defensa;
		case 8: return pokemon.ataqueEspecial;
		case 9: return pokemon.defensaEspecial;
		case 10: return pokemon.velocidad;
		default: return pokemon.generacion;
	}
}

string valorTexto(const Pokemon& pokemon, int campo) {
	switch (campo) {
		case 0: return pokemon.nombre;
		case 1: return pokemon.tipo1;
		case 2: return pokemon.tipo2;
		default: return pokemon.legendario ? "True" : "False";
	}
}

void mostrarCampos() {
	for (size_t i = 0; i < nombresCampos.size(); ++i) {
		cout << i + 1 << ". " << nombresCampos[i] << "\n";
	}
}

void imprimirTabla(const vector<Pokemon>& pokemones) {
	cout << left << setw(6) << "Nro" << setw(16) << "Nombre" << setw(12) << "Tipo 1"
		 << setw(12) << "Tipo 2" << right << setw(7) << "Total" << setw(6) << "HP"
		 << setw(9) << "Ataque" << setw(10) << "Defensa" << setw(10) << "Atq.Esp"
		 << setw(10) << "Def.Esp" << setw(10) << "Velocidad" << setw(6) << "Gen"
		 << setw(12) << "Legendario" << "\n";
	cout << string(126, '-') << "\n";

	for (size_t i = 0; i < pokemones.size(); ++i) {
		const Pokemon& p = pokemones[i];
		cout << left << setw(6) << p.numero << setw(16) << p.nombre
			 << setw(12) << (p.tipo1.empty() ? "-" : p.tipo1)
			 << setw(12) << (p.tipo2.empty() ? "-" : p.tipo2)
			 << right << setw(7) << p.total << setw(6) << p.hp << setw(9) << p.ataque
			 << setw(10) << p.defensa << setw(10) << p.ataqueEspecial
			 << setw(10) << p.defensaEspecial << setw(10) << p.velocidad
			 << setw(6) << p.generacion << setw(12) << (p.legendario ? "Si" : "No") << "\n";
	}
	cout << "Resultados: " << pokemones.size() << "\n";
}

void filtrar(const vector<Pokemon>& pokemones) {
	mostrarCampos();
	int campo = leerEntero("Campo para filtrar: ", 1, 13) - 1;
	vector<Pokemon> resultados;

	if (campo == 0) {
		string consulta = minusculas(leerTexto("Texto a buscar (puede ser parcial): "));
		for (size_t i = 0; i < pokemones.size(); ++i) {
			if (minusculas(valorTexto(pokemones[i], campo)).find(consulta) != string::npos) {
				resultados.push_back(pokemones[i]);
			}
		}
	} else if (campo == 1 || campo == 2) {
		vector<string> opciones;
		for (size_t i = 0; i < pokemones.size(); ++i) {
			string tipo = valorTexto(pokemones[i], campo);
			if (find(opciones.begin(), opciones.end(), tipo) == opciones.end()) {
				opciones.push_back(tipo);
			}
		}
		sort(opciones.begin(), opciones.end(), [](const string& a, const string& b) {
			return minusculas(a) < minusculas(b);
		});
		for (size_t i = 0; i < opciones.size(); ++i) {
			cout << i + 1 << ". " << (opciones[i].empty() ? "Sin tipo secundario" : opciones[i]) << "\n";
		}
		int seleccion = leerEntero("Elige un tipo: ", 1, static_cast<int>(opciones.size())) - 1;
		for (size_t i = 0; i < pokemones.size(); ++i) {
			if (valorTexto(pokemones[i], campo) == opciones[seleccion]) {
				resultados.push_back(pokemones[i]);
			}
		}
	} else if (campo == 12) {
		cout << "1. Legendario\n2. No legendario\n";
		int seleccion = leerEntero("Elige una opcion: ", 1, 2);
		bool buscarLegendario = seleccion == 1;
		for (size_t i = 0; i < pokemones.size(); ++i) {
			if (pokemones[i].legendario == buscarLegendario) {
				resultados.push_back(pokemones[i]);
			}
		}
	} else {
		cout << "Usa el mismo minimo y maximo para buscar un valor exacto.\n";
		int minimo = leerEntero("Valor minimo: ", 0, 10000);
		int maximo = leerEntero("Valor maximo: ", minimo, 10000);
		for (size_t i = 0; i < pokemones.size(); ++i) {
			int valor = valorNumerico(pokemones[i], campo);
			if (valor >= minimo && valor <= maximo) {
				resultados.push_back(pokemones[i]);
			}
		}
	}
	imprimirTabla(resultados);
}

void ordenar(const vector<Pokemon>& pokemones) {
	mostrarCampos();
	int campo = leerEntero("Ordenar por campo: ", 1, 13) - 1;
	int direccion = leerEntero("1. Menor a mayor / A-Z\n2. Mayor a menor / Z-A\nOpcion: ", 1, 2);
	vector<Pokemon> ordenados = pokemones;

	stable_sort(ordenados.begin(), ordenados.end(), [campo, direccion](const Pokemon& a, const Pokemon& b) {
		bool menor;
		if (campo <= 2 || campo == 12) {
			menor = minusculas(valorTexto(a, campo)) < minusculas(valorTexto(b, campo));
		} else {
			menor = valorNumerico(a, campo) < valorNumerico(b, campo);
		}
		return direccion == 1 ? menor : !menor &&
			(campo <= 2 || campo == 12
				? minusculas(valorTexto(a, campo)) != minusculas(valorTexto(b, campo))
				: valorNumerico(a, campo) != valorNumerico(b, campo));
	});
	imprimirTabla(ordenados);
}

void mostrarTopTres(const vector<Pokemon>& pokemones) {
	vector<Pokemon> ordenados = pokemones;
	stable_sort(ordenados.begin(), ordenados.end(), [](const Pokemon& a, const Pokemon& b) {
		return a.total < b.total;
	});

	size_t cantidad = min(static_cast<size_t>(3), ordenados.size());
	vector<Pokemon> debiles;
	vector<Pokemon> fuertes;
	for (size_t i = 0; i < cantidad; ++i) {
		debiles.push_back(ordenados[i]);
		fuertes.push_back(ordenados[ordenados.size() - 1 - i]);
	}

	cout << "Top 3 Pokemon mas debiles (menor Total):\n";
	imprimirTabla(debiles);
	cout << "\nTop 3 Pokemon mas fuertes (mayor Total):\n";
	imprimirTabla(fuertes);
}

bool desbloquearCharmaKneider(vector<Pokemon>& pokemones) {
	for (size_t i = 0; i < pokemones.size(); ++i) {
		if (pokemones[i].nombre == "Victor67Kneider") {
			return false;
		}
	}

	Pokemon especial;
	especial.numero = 151;
	especial.nombre = "Victor67Kneider";
	especial.tipo1 = "Omni";
	especial.tipo2 = "Omni";
	especial.hp = 999;
	especial.ataque = 999;
	especial.defensa = 999;
	especial.ataqueEspecial = 999;
	especial.defensaEspecial = 999;
	especial.velocidad = 999;
	especial.total = especial.hp + especial.ataque + especial.defensa +
		especial.ataqueEspecial + especial.defensaEspecial + especial.velocidad;
	especial.generacion = 1;
	especial.legendario = true;
	pokemones.push_back(especial);
	return true;
}

const Pokemon* buscarPorNumero(const vector<Pokemon>& pokemones, int numero) {
	for (size_t i = 0; i < pokemones.size(); ++i) {
		if (pokemones[i].numero == numero) {
			return &pokemones[i];
		}
	}
	return NULL;
}

void comparar(const vector<Pokemon>& pokemones) {
	int numero1 = leerEntero("Numero Pokedex del primer Pokemon: ", 1, 151);
	int numero2 = leerEntero("Numero Pokedex del segundo Pokemon: ", 1, 151);
	const Pokemon* primero = buscarPorNumero(pokemones, numero1);
	const Pokemon* segundo = buscarPorNumero(pokemones, numero2);

	if (primero == NULL || segundo == NULL) {
		cout << "No se encontro uno de los Pokemon en el CSV.\n";
		return;
	}

	vector<Pokemon> seleccion;
	seleccion.push_back(*primero);
	seleccion.push_back(*segundo);
	imprimirTabla(seleccion);
	cout << "Comparacion de stats (gana el valor mas alto):\n";
	const int camposStats[] = {4, 5, 6, 7, 8, 9, 10};
	for (size_t i = 0; i < sizeof(camposStats) / sizeof(camposStats[0]); ++i) {
		int campo = camposStats[i];
		int valor1 = valorNumerico(*primero, campo);
		int valor2 = valorNumerico(*segundo, campo);
		cout << nombresCampos[campo] << ": ";
		if (valor1 == valor2) {
			cout << "empate (" << valor1 << ")\n";
		} else if (valor1 > valor2) {
			cout << primero->nombre << " (" << valor1 << ")\n";
		} else {
			cout << segundo->nombre << " (" << valor2 << ")\n";
		}
	}
}

int main() {
	vector<Pokemon> pokemones;
	string ruta = "pokemon_150_registros.csv";
	if (!cargarPokemon(ruta, pokemones)) {
		cout << "No encontre " << ruta << " en la carpeta actual.\n";
		ruta = leerTexto("Escribe la ruta del archivo CSV: ");
		if (!cargarPokemon(ruta, pokemones)) {
			cout << "No se pudo abrir el archivo.\n";
			return 1;
		}
	}
	if (pokemones.empty()) {
		cout << "El CSV no contiene registros validos.\n";
		return 1;
	}

	while (true) {
		limpiarTerminal();
		cout << "Se cargaron " << pokemones.size() << " Pokemon.\n";
		cout << "\n--- POKEDEX ---\n"
			 << "1. Mostrar todos\n"
			 << "2. Filtrar por campo\n"
			 << "3. Ordenar por campo\n"
			 << "4. Comparar dos Pokemon\n"
			 << "5. Ver Top 3 fuertes y debiles\n"
			 << "6. Salir\n";
		int opcion = leerOpcionMenu();
		limpiarTerminal();
		if (opcion == 1) {
			imprimirTabla(pokemones);
		} else if (opcion == 2) {
			filtrar(pokemones);
		} else if (opcion == 3) {
			ordenar(pokemones);
		} else if (opcion == 4) {
			comparar(pokemones);
		} else if (opcion == 5) {
			mostrarTopTres(pokemones);
		} else if (opcion == 7) {
			if (desbloquearCharmaKneider(pokemones)) {
				cout << "Victor67Kneider ha sido desbloqueado y agregado a la Pokedex.\n";
			} else {
				cout << "Victor67Kneider ya esta desbloqueado.\n";
			}
		} else {
			break;
		}
		cout << "\nPresiona Enter para volver al menu...";
		string pausa;
		getline(cin, pausa);
	}
	return 0;
}
