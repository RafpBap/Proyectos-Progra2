#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

const int TAM_NOMBRE = 50;
const int TAM_TIPO = 20;
const int CANT_CAMPOS = 13;
const int TAM_CAMPO_CSV = 256;
const int TAM_LINEA_CSV = 4096;

struct Pokemon {
	int numero;
	char nombre[TAM_NOMBRE];
	char tipo1[TAM_TIPO];
	char tipo2[TAM_TIPO];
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

const char* nombresCampos[CANT_CAMPOS] = {
	"Nombre", "Tipo 1", "Tipo 2", "Numero Pokedex", "Total", "HP",
	"Ataque", "Defensa", "Ataque especial", "Defensa especial",
	"Velocidad", "Generacion", "Legendario"
};

bool copiarTexto(char* destino, int capacidad, const char* origen) {
	int longitud = static_cast<int>(strlen(origen));
	if (longitud >= capacidad) {
		return false;
	}
	strcpy(destino, origen);
	return true;
}

bool convertirEntero(const char* texto, int& valor) {
	char* final;
	long resultado = strtol(texto, &final, 10);
	while (*final != '\0' && isspace(static_cast<unsigned char>(*final))) {
		++final;
	}
	if (texto == final || *final != '\0' ||
		resultado < numeric_limits<int>::min() ||
		resultado > numeric_limits<int>::max()) {
		return false;
	}
	valor = static_cast<int>(resultado);
	return true;
}

bool separarCSV(const char* linea, char campos[CANT_CAMPOS][TAM_CAMPO_CSV]) {
	int indiceCampo = 0;
	int indiceCaracter = 0;
	bool entreComillas = false;

	for (int i = 0; linea[i] != '\0'; ++i) {
		char caracter = linea[i];
		if (caracter == '"') {
			if (entreComillas && linea[i + 1] == '"') {
				if (indiceCaracter >= TAM_CAMPO_CSV - 1) {
					return false;
				}
				campos[indiceCampo][indiceCaracter++] = '"';
				++i;
			} else {
				entreComillas = !entreComillas;
			}
		} else if (caracter == ',' && !entreComillas) {
			if (indiceCampo >= CANT_CAMPOS - 1) {
				return false;
			}
			campos[indiceCampo][indiceCaracter] = '\0';
			++indiceCampo;
			indiceCaracter = 0;
		} else {
			if (indiceCaracter >= TAM_CAMPO_CSV - 1) {
				return false;
			}
			campos[indiceCampo][indiceCaracter++] = caracter;
		}
	}

	if (entreComillas) {
		return false;
	}
	campos[indiceCampo][indiceCaracter] = '\0';
	return indiceCampo == CANT_CAMPOS - 1;
}

bool convertirRegistro(const char campos[CANT_CAMPOS][TAM_CAMPO_CSV], Pokemon& pokemon) {
	pokemon = Pokemon();
	if (!convertirEntero(campos[0], pokemon.numero) ||
		!copiarTexto(pokemon.nombre, TAM_NOMBRE, campos[1]) ||
		!copiarTexto(pokemon.tipo1, TAM_TIPO, campos[2]) ||
		!copiarTexto(pokemon.tipo2, TAM_TIPO, campos[3]) ||
		!convertirEntero(campos[4], pokemon.total) ||
		!convertirEntero(campos[5], pokemon.hp) ||
		!convertirEntero(campos[6], pokemon.ataque) ||
		!convertirEntero(campos[7], pokemon.defensa) ||
		!convertirEntero(campos[8], pokemon.ataqueEspecial) ||
		!convertirEntero(campos[9], pokemon.defensaEspecial) ||
		!convertirEntero(campos[10], pokemon.velocidad) ||
		!convertirEntero(campos[11], pokemon.generacion)) {
		return false;
	}
	pokemon.legendario = strcmp(campos[12], "True") == 0 ||
		strcmp(campos[12], "true") == 0;
	return true;
}

bool ampliarCapacidad(Pokemon*& pokemones, int& capacidad, int necesaria,
		int cantidadUsada) {
	if (necesaria <= capacidad) {
		return true;
	}

	int nuevaCapacidad = capacidad > 0 ? capacidad : 16;
	while (nuevaCapacidad < necesaria) {
		if (nuevaCapacidad > numeric_limits<int>::max() / 2) {
			nuevaCapacidad = necesaria;
			break;
		}
		nuevaCapacidad *= 2;
	}

	Pokemon* nuevosPokemones = new Pokemon[nuevaCapacidad];
	for (int i = 0; i < cantidadUsada; ++i) {
		nuevosPokemones[i] = pokemones[i];
	}
	delete[] pokemones;
	pokemones = nuevosPokemones;
	capacidad = nuevaCapacidad;
	return true;
}

bool cargarPokemon(const char* ruta, Pokemon*& pokemones, int& cantidad, int& capacidad) {
	ifstream archivo(ruta);
	if (!archivo.is_open()) {
		return false;
	}

	char linea[TAM_LINEA_CSV];
	archivo.getline(linea, TAM_LINEA_CSV);
	while (archivo.getline(linea, TAM_LINEA_CSV)) {
		int longitud = static_cast<int>(strlen(linea));
		if (longitud > 0 && linea[longitud - 1] == '\r') {
			linea[longitud - 1] = '\0';
		}

		char campos[CANT_CAMPOS][TAM_CAMPO_CSV] = {};
		Pokemon pokemon;
		if (!separarCSV(linea, campos) || !convertirRegistro(campos, pokemon)) {
			continue;
		}
		ampliarCapacidad(pokemones, capacidad, cantidad + 1, cantidad);
		pokemones[cantidad] = pokemon;
		++cantidad;
	}
	return !archivo.bad();
}

bool guardarArchivoBinario(const char* ruta, Pokemon* pokemones, int cantidad) {
	ofstream archivo(ruta, ios::binary | ios::out | ios::trunc);
	if (!archivo.is_open()) {
		return false;
	}

	for (int i = 0; i < cantidad; ++i) {
		streamoff desplazamiento = static_cast<streamoff>(i) *
			static_cast<streamoff>(sizeof(Pokemon));
		archivo.seekp(desplazamiento, ios::beg);
		archivo.write(reinterpret_cast<char*>(&pokemones[i]), sizeof(Pokemon));
		if (!archivo) {
			return false;
		}
	}
	return archivo.good();
}

bool leerPokemonBinarioPorIndice(const char* ruta, int indice, Pokemon& pokemon) {
	ifstream archivo(ruta, ios::binary | ios::in);
	if (!archivo.is_open()) {
		return false;
	}

	streamoff desplazamiento = static_cast<streamoff>(indice) *
		static_cast<streamoff>(sizeof(Pokemon));
	archivo.seekg(desplazamiento, ios::beg);
	if (!archivo) {
		return false;
	}
	archivo.read(reinterpret_cast<char*>(&pokemon), sizeof(Pokemon));
	return archivo.gcount() == static_cast<streamsize>(sizeof(Pokemon));
}

int compararTexto(const char* primero, const char* segundo) {
	int i = 0;
	while (primero[i] != '\0' && segundo[i] != '\0') {
		int caracter1 = tolower(static_cast<unsigned char>(primero[i]));
		int caracter2 = tolower(static_cast<unsigned char>(segundo[i]));
		if (caracter1 < caracter2) {
			return -1;
		}
		if (caracter1 > caracter2) {
			return 1;
		}
		++i;
	}
	if (primero[i] == segundo[i]) {
		return 0;
	}
	return primero[i] == '\0' ? -1 : 1;
}

bool contieneTexto(const char* texto, const char* consulta) {
	int longitudTexto = static_cast<int>(strlen(texto));
	int longitudConsulta = static_cast<int>(strlen(consulta));
	if (longitudConsulta == 0) {
		return true;
	}
	for (int i = 0; i <= longitudTexto - longitudConsulta; ++i) {
		int j = 0;
		while (j < longitudConsulta &&
			tolower(static_cast<unsigned char>(texto[i + j])) ==
			tolower(static_cast<unsigned char>(consulta[j]))) {
			++j;
		}
		if (j == longitudConsulta) {
			return true;
		}
	}
	return false;
}

bool leerLinea(const char* mensaje, char* destino, int capacidad) {
	cout << mensaje;
	cin.getline(destino, capacidad);
	if (cin.fail()) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "La entrada es demasiado larga.\n";
		return false;
	}
	return true;
}

int leerEntero(const char* mensaje, int minimo, int maximo) {
	char entrada[128];
	while (true) {
		if (!leerLinea(mensaje, entrada, 128)) {
			continue;
		}
		int valor;
		if (convertirEntero(entrada, valor) && valor >= minimo && valor <= maximo) {
			return valor;
		}
		cout << "Ingresa un numero entre " << minimo << " y " << maximo << ".\n";
	}
}

int leerOpcionMenu() {
	return leerEntero("Opcion: ", 1, 8);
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

const char* valorTexto(const Pokemon& pokemon, int campo) {
	switch (campo) {
		case 0: return pokemon.nombre;
		case 1: return pokemon.tipo1;
		case 2: return pokemon.tipo2;
		default: return pokemon.legendario ? "True" : "False";
	}
}

int compararCampo(const Pokemon& primero, const Pokemon& segundo, int campo) {
	if (campo <= 2 || campo == 12) {
		return compararTexto(valorTexto(primero, campo), valorTexto(segundo, campo));
	}
	int valor1 = valorNumerico(primero, campo);
	int valor2 = valorNumerico(segundo, campo);
	if (valor1 < valor2) {
		return -1;
	}
	return valor1 > valor2 ? 1 : 0;
}

void mostrarCampos() {
	for (int i = 0; i < CANT_CAMPOS; ++i) {
		cout << i + 1 << ". " << nombresCampos[i] << "\n";
	}
}

void imprimirTabla(const Pokemon* pokemones, int cantidad) {
	cout << left << setw(6) << "Nro" << setw(16) << "Nombre" << setw(12) << "Tipo 1"
		 << setw(12) << "Tipo 2" << right << setw(7) << "Total" << setw(6) << "HP"
		 << setw(9) << "Ataque" << setw(10) << "Defensa" << setw(10) << "Atq.Esp"
		 << setw(10) << "Def.Esp" << setw(10) << "Velocidad" << setw(6) << "Gen"
		 << setw(12) << "Legendario" << "\n";
	cout << "------------------------------------------------------------------------------------------------------------------------------\n";

	for (int i = 0; i < cantidad; ++i) {
		const Pokemon& pokemon = pokemones[i];
		cout << left << setw(6) << pokemon.numero << setw(16) << pokemon.nombre
			 << setw(12) << (pokemon.tipo1[0] == '\0' ? "-" : pokemon.tipo1)
			 << setw(12) << (pokemon.tipo2[0] == '\0' ? "-" : pokemon.tipo2)
			 << right << setw(7) << pokemon.total << setw(6) << pokemon.hp
			 << setw(9) << pokemon.ataque << setw(10) << pokemon.defensa
			 << setw(10) << pokemon.ataqueEspecial << setw(10) << pokemon.defensaEspecial
			 << setw(10) << pokemon.velocidad << setw(6) << pokemon.generacion
			 << setw(12) << (pokemon.legendario ? "Si" : "No") << "\n";
	}
	cout << "Resultados: " << cantidad << "\n";
}

void ordenarTipos(char (*opciones)[TAM_TIPO], int cantidad) {
	for (int i = 0; i < cantidad - 1; ++i) {
		for (int j = 0; j < cantidad - i - 1; ++j) {
			if (compararTexto(opciones[j], opciones[j + 1]) > 0) {
				char temporal[TAM_TIPO];
				strcpy(temporal, opciones[j]);
				strcpy(opciones[j], opciones[j + 1]);
				strcpy(opciones[j + 1], temporal);
			}
		}
	}
}

void filtrar(const Pokemon* pokemones, int cantidad) {
	mostrarCampos();
	int campo = leerEntero("Campo para filtrar: ", 1, CANT_CAMPOS) - 1;
	Pokemon* resultados = new Pokemon[cantidad];
	int cantidadResultados = 0;

	if (campo == 0) {
		char consulta[128];
		while (!leerLinea("Texto a buscar (puede ser parcial): ", consulta, 128)) {
		}
		for (int i = 0; i < cantidad; ++i) {
			if (contieneTexto(pokemones[i].nombre, consulta)) {
				resultados[cantidadResultados++] = pokemones[i];
			}
		}
	} else if (campo == 1 || campo == 2) {
		char (*opciones)[TAM_TIPO] = new char[cantidad][TAM_TIPO];
		int cantidadOpciones = 0;
		for (int i = 0; i < cantidad; ++i) {
			const char* tipo = valorTexto(pokemones[i], campo);
			int j = 0;
			while (j < cantidadOpciones && strcmp(opciones[j], tipo) != 0) {
				++j;
			}
			if (j == cantidadOpciones) {
				strcpy(opciones[cantidadOpciones], tipo);
				++cantidadOpciones;
			}
		}
		ordenarTipos(opciones, cantidadOpciones);
		for (int i = 0; i < cantidadOpciones; ++i) {
			cout << i + 1 << ". "
				 << (opciones[i][0] == '\0' ? "Sin tipo secundario" : opciones[i]) << "\n";
		}
		int seleccion = leerEntero("Elige un tipo: ", 1, cantidadOpciones) - 1;
		for (int i = 0; i < cantidad; ++i) {
			if (strcmp(valorTexto(pokemones[i], campo), opciones[seleccion]) == 0) {
				resultados[cantidadResultados++] = pokemones[i];
			}
		}
		delete[] opciones;
	} else if (campo == 12) {
		cout << "1. Legendario\n2. No legendario\n";
		bool buscarLegendario = leerEntero("Elige una opcion: ", 1, 2) == 1;
		for (int i = 0; i < cantidad; ++i) {
			if (pokemones[i].legendario == buscarLegendario) {
				resultados[cantidadResultados++] = pokemones[i];
			}
		}
	} else {
		cout << "Usa el mismo minimo y maximo para buscar un valor exacto.\n";
		int minimo = leerEntero("Valor minimo: ", 0, 10000);
		int maximo = leerEntero("Valor maximo: ", minimo, 10000);
		for (int i = 0; i < cantidad; ++i) {
			int valor = valorNumerico(pokemones[i], campo);
			if (valor >= minimo && valor <= maximo) {
				resultados[cantidadResultados++] = pokemones[i];
			}
		}
	}
	imprimirTabla(resultados, cantidadResultados);
	delete[] resultados;
}

void ordenar(const Pokemon* pokemones, int cantidad) {
	mostrarCampos();
	int campo = leerEntero("Ordenar por campo: ", 1, CANT_CAMPOS) - 1;
	int direccion = leerEntero("1. Menor a mayor / A-Z\n2. Mayor a menor / Z-A\nOpcion: ", 1, 2);
	Pokemon* ordenados = new Pokemon[cantidad];
	for (int i = 0; i < cantidad; ++i) {
		ordenados[i] = pokemones[i];
	}

	for (int i = 0; i < cantidad - 1; ++i) {
		for (int j = 0; j < cantidad - i - 1; ++j) {
			int comparacion = compararCampo(ordenados[j], ordenados[j + 1], campo);
			if ((direccion == 1 && comparacion > 0) ||
				(direccion == 2 && comparacion < 0)) {
				Pokemon temporal = ordenados[j];
				ordenados[j] = ordenados[j + 1];
				ordenados[j + 1] = temporal;
			}
		}
	}
	imprimirTabla(ordenados, cantidad);
	delete[] ordenados;
}

void mostrarTopTres(const Pokemon* pokemones, int cantidad) {
	Pokemon* ordenados = new Pokemon[cantidad];
	for (int i = 0; i < cantidad; ++i) {
		ordenados[i] = pokemones[i];
	}
	for (int i = 0; i < cantidad - 1; ++i) {
		for (int j = 0; j < cantidad - i - 1; ++j) {
			if (ordenados[j].total > ordenados[j + 1].total) {
				Pokemon temporal = ordenados[j];
				ordenados[j] = ordenados[j + 1];
				ordenados[j + 1] = temporal;
			}
		}
	}

	int cantidadTop = cantidad < 3 ? cantidad : 3;
	Pokemon* seleccion = new Pokemon[cantidadTop];
	for (int i = 0; i < cantidadTop; ++i) {
		seleccion[i] = ordenados[i];
	}
	cout << "Top 3 Pokemon mas debiles (menor Total):\n";
	imprimirTabla(seleccion, cantidadTop);
	for (int i = 0; i < cantidadTop; ++i) {
		seleccion[i] = ordenados[cantidad - 1 - i];
	}
	cout << "\nTop 3 Pokemon mas fuertes (mayor Total):\n";
	imprimirTabla(seleccion, cantidadTop);
	delete[] seleccion;
	delete[] ordenados;
}

bool desbloquearCharmaKneider(Pokemon*& pokemones, int& cantidad, int& capacidad) {
	for (int i = 0; i < cantidad; ++i) {
		if (strcmp(pokemones[i].nombre, "Victor67Kneider") == 0) {
			cout << "Victor67Kneider ya esta desbloqueado.\n";
			imprimirTabla(&pokemones[i], 1);
			return false;
		}
	}

	Pokemon especial = {};
	especial.numero = 151;
	strcpy(especial.nombre, "Victor67Kneider");
	strcpy(especial.tipo1, "Omni");
	strcpy(especial.tipo2, "Omni");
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

	ampliarCapacidad(pokemones, capacidad, cantidad + 1, cantidad);
	pokemones[cantidad] = especial;
	++cantidad;
	return true;
}

const Pokemon* buscarPorNumero(const Pokemon* pokemones, int cantidad, int numero) {
	for (int i = 0; i < cantidad; ++i) {
		if (pokemones[i].numero == numero) {
			return &pokemones[i];
		}
	}
	return NULL;
}

void comparar(const Pokemon* pokemones, int cantidad) {
	int numero1 = leerEntero("Numero Pokedex del primer Pokemon: ", 1, 151);
	int numero2 = leerEntero("Numero Pokedex del segundo Pokemon: ", 1, 151);
	const Pokemon* primero = buscarPorNumero(pokemones, cantidad, numero1);
	const Pokemon* segundo = buscarPorNumero(pokemones, cantidad, numero2);

	if (primero == NULL || segundo == NULL) {
		cout << "No se encontro uno de los Pokemon en el archivo cargado.\n";
		return;
	}

	Pokemon seleccion[2];
	seleccion[0] = *primero;
	seleccion[1] = *segundo;
	imprimirTabla(seleccion, 2);
	cout << "Comparacion de stats (gana el valor mas alto):\n";
	const int camposStats[] = {4, 5, 6, 7, 8, 9, 10};
	for (int i = 0; i < 7; ++i) {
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

void consultarBinario(const char* ruta, int cantidad) {
	int indice = leerEntero("Indice del Pokemon en el archivo (comienza en 1): ", 1, cantidad) - 1;
	Pokemon pokemon;
	if (!leerPokemonBinarioPorIndice(ruta, indice, pokemon)) {
		cout << "No se pudo leer el registro solicitado del archivo binario.\n";
		return;
	}
	cout << "Registro leido directamente del archivo binario:\n";
	imprimirTabla(&pokemon, 1);
}

int main() {
	Pokemon* pokemones = new Pokemon[16];
	int cantidad = 0;
	int capacidad = 16;
	char ruta[512] = "pokemon_150_registros.csv";
	const char* rutaBinaria = "pokemon_150_registros.bin";

	if (!cargarPokemon(ruta, pokemones, cantidad, capacidad)) {
		cout << "No encontre " << ruta << " en la carpeta actual.\n";
		if (!leerLinea("Escribe la ruta del archivo CSV: ", ruta, 512) ||
			!cargarPokemon(ruta, pokemones, cantidad, capacidad)) {
			cout << "No se pudo abrir o leer el archivo CSV.\n";
			delete[] pokemones;
			return 1;
		}
	}
	if (cantidad == 0) {
		cout << "El CSV no contiene registros validos.\n";
		delete[] pokemones;
		return 1;
	}
	if (!guardarArchivoBinario(rutaBinaria, pokemones, cantidad)) {
		cout << "No se pudo crear o escribir el archivo binario "
			 << rutaBinaria << ".\n";
		delete[] pokemones;
		return 1;
	}

	bool salir = false;
	while (!salir) {
		limpiarTerminal();
		cout << "Se cargaron " << cantidad << " Pokemon.\n";
		cout << "\n--- POKEDEX ---\n"
			 << "1. Mostrar todos\n"
			 << "2. Filtrar por campo\n"
			 << "3. Ordenar por campo\n"
			 << "4. Comparar dos Pokemon\n"
			 << "5. Ver Top 3 fuertes y debiles\n"
			 << "6. Leer Pokemon por indice desde el archivo binario\n"
			 << "7. Salir\n";
		int opcion = leerOpcionMenu();
		limpiarTerminal();
		if (opcion == 1) {
			imprimirTabla(pokemones, cantidad);
		} else if (opcion == 2) {
			filtrar(pokemones, cantidad);
		} else if (opcion == 3) {
			ordenar(pokemones, cantidad);
		} else if (opcion == 4) {
			comparar(pokemones, cantidad);
		} else if (opcion == 5) {
			mostrarTopTres(pokemones, cantidad);
		} else if (opcion == 6) {
			consultarBinario(rutaBinaria, cantidad);
		} else if (opcion == 7) {
			salir = true;
		} else if (opcion == 8) {
			if (desbloquearCharmaKneider(pokemones, cantidad, capacidad)) {
				if (guardarArchivoBinario(rutaBinaria, pokemones, cantidad)) {
					cout << "Victor67Kneider se ha desbloqueado y agregado a la Pokedex:\n";
					imprimirTabla(&pokemones[cantidad - 1], 1);
				} else {
					cout << "Victor67Kneider se agrego a la Pokedex, pero no se pudo "
							"actualizar el archivo binario.\n";
				}
			}
		}

		if (!salir) {
			char pausa[2];
			leerLinea("\nPresiona Enter para volver al menu...", pausa, 2);
		}
	}

	delete[] pokemones;
	return 0;
}
