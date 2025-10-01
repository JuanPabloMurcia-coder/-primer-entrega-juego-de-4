#include <iostream> 
using namespace std; 
// juan pablo murcia santiago vasquez
// juegoconecta 4 
// lo primero es declarar   las filas y las columnas, usamos const  para que no cambien
const int FILAS = 6;    // Numero de filas en el tablero
const int COLUMNAS = 7; // Numero de columnas en el tablero

// aqui lo primero es inicializar el tablero
void inicializarTablero(char tablero[FILAS][COLUMNAS]) { //usamos void porque no retorna nada
	// Recorremos cada fila con un buclefor
    for (int i = 0; i < FILAS; i++) {
        // Recorremos cada columna dentro de esa fila
        for (int j = 0; j < COLUMNAS; j++) {
            tablero[i][j] = '.'; // Ponemos un punto que significa casilla vacía
        }
    }
}
// ahora mostramos el tablero
void mostrarTablero(char tablero[FILAS][COLUMNAS]) {
	// eso es para mostrar los números de las columnas
    cout << " ";
	for (int j = 0; j < COLUMNAS; j++) { // bucle para las columnas
		cout << j << " "; // aqui se muestran los números de las columnas
    }
    cout << endl;

	// aqui es para el borde del tablero
	cout << "+"; // el + es la esquina
	for (int j = 0; j < COLUMNAS; j++) {// bucle para las columnas
		cout << "--";// el -- es el borde horizontal
    }
	cout << "+" << endl; // cout para cerrar el borde derecho

    // aqui con for mosstramos las filas y lo que tiene el tyablero
    for (int i = 0; i < FILAS; i++) {// filas
        cout << "|"; // Borde izquierdo
		for (int j = 0; j < COLUMNAS; j++) {// columnas
            cout << tablero[i][j] << " "; // Mostramos el contenido de la casilla
        }
        cout << "|" << endl; // Borde derecho
    }

	//aqui cerramos el borde inferior del tablero con otro for
	cout << "+"; // cout para la esquina inferior izquierda
	for (int j = 0; j < COLUMNAS; j++) { // el for para las columnas
		cout << "--";// el -- es el borde horizontal
    }
	cout << "+" << endl;// + es ka esquina inferior derecha
}

// lo siguiente es pedir la columna
// Le pedimos al jugador una columna y tenemos que validar que sea correcta
int pedirColumna(int jugador) { // aqui usamos int porque retorna un numero
	int columna; // int para almacenar la columna elegida
	cout << "Jugador " << jugador << ", elige una columna (0-" << COLUMNAS - 1 << "): ";// el cout para pedir la columna y tambien mostramos hasta que numero puede elegir
    cin >> columna; // El jugador escribe el número de la columna

	// aqui validamos que la columna esté dentro del rango permitido con un while
	while (columna < 0 || columna >= COLUMNAS) { // Si el número está fuera de rango
        cout << "Columna invalida, intenta de nuevo: ";
        cin >> columna; // Se vuelve a pedir si el número está fuera de rango
    }
    return columna; // Retornamos la columna válida
}

// sigue la función para colocar la ficha
bool colocarFicha(char tablero[FILAS][COLUMNAS], int columna, char ficha) { // usamos bool porque retorna true o false y esto sirve para saber si se pudo colocar o no
	// ahora con for recorremos las filas desde abajo hacia arriba
	for (int fila = FILAS - 1; fila >= 0; fila--) { // aqui el for empieza desde la ultima fila hasta la primera
		if (tablero[fila][columna] == '.') { // este if verifica si la casilla está vacía
			tablero[fila][columna] = ficha; // Y si está vacía, colocamos la ficha
			return true; // EStamos retornando true porque se pudo colocar la ficha
        }
    }
    // Si la columna está llena, devolvemos false
    cout << "Columna llena, intenta de nuevo." << endl;
    return false;
}

// ahora la función para verificar la victoria
bool verificarVictoria(char tablero[FILAS][COLUMNAS], char ficha) { // usamos bool porque retorna true o false
	// con estos for revisamos todas las posibles formas de ganar
	for (int i = 0; i < FILAS; i++) { // este for recorre las filas
		for (int j = 0; j <= COLUMNAS - 4; j++) {// este for recorre las columnas pero solo hasta COLUMNAS - 4 para evitar que se salga del tablero
			if (tablero[i][j] == ficha && tablero[i][j + 1] == ficha &&// este if revisa horizontalmente que haya 4 fichas iguales seguidas
				tablero[i][j + 2] == ficha && tablero[i][j + 3] == ficha) { // si se cumple la condición entonces hay victoria
                return true;
            }
        }
    }

	// aqui revisamos verticalmente
	for (int i = 0; i <= FILAS - 4; i++) { // este for recorre las filas pero solo hasta FILAS - 4 para evitar que se salga del tablero
		for (int j = 0; j < COLUMNAS; j++) {// este for recorre las columnas
			if (tablero[i][j] == ficha && tablero[i + 1][j] == ficha && // este if revisa verticalmente que haya 4 fichas iguales seguidas
				tablero[i + 2][j] == ficha && tablero[i + 3][j] == ficha) { // si se cumple la condición entonces hay victoria
				return true; // retornamos true porque hay victoria
            }
        }
    }

	// SIGUE revisar diagonales
	for (int i = 0; i <= FILAS - 4; i++) { // este for recorre las filas pero solo hasta FILAS - 4 para evitar que se salga del tablero
		for (int j = 0; j <= COLUMNAS - 4; j++) { // este for recorre las columnas pero solo hasta COLUMNAS - 4 para evitar que se salga del tablero
			if (tablero[i][j] == ficha && tablero[i + 1][j + 1] == ficha && // este if revisa diagonalmente (abajo a la derecha) que haya 4 fichas iguales seguidas
				tablero[i + 2][j + 2] == ficha && tablero[i + 3][j + 3] == ficha) { // si se cumple la condición entonces hay victoria
				return true;    // retornamos true porque hay victoria  
            }
        }
    }

	//  AQUI revisamos la otra diagonal
	for (int i = 0; i <= FILAS - 4; i++) { // este for recorre las filas pero solo hasta FILAS - 4 para evitar que se salga del tablero
		for (int j = 3; j < COLUMNAS; j++) { // este for recorre las columnas pero empieza desde 3 para evitar que se salga del tablero
			if (tablero[i][j] == ficha && tablero[i + 1][j - 1] == ficha &&// este if revisa diagonalmente (abajo a la izquierda) que haya 4 fichas iguales seguidas
				tablero[i + 2][j - 2] == ficha && tablero[i + 3][j - 3] == ficha) {// si se cumple la condición entonces hay victoria
                return true;
            }
        }
    }

    // Si no se encontró victoria
    return false;
}

// SIGUE la función main
int main() { 
    // Creamos el tablero como una matriz de 6x7
	char tablero[FILAS][COLUMNAS]; // aqui declaramos el tablero

    // Inicializamos el tablero vacío
	inicializarTablero(tablero); // llamamos a la función para inicializar el tablero

    // Variables para el control del juego
	int turno = 1; // Jugador actual (1 o 2) y es 1 porque empieza el jugador 1
	bool victoria = false; // Bandera para detectar si alguien ganó y es false porque nadie ha ganado al inicio
	int movimientos = 0; // Contador de jugadas hechas y es 0 porque no se ha hecho ninguna jugada al inicio
	const int MAX_MOVIMIENTOS = FILAS * COLUMNAS; // Número máximo posible el cual es 42 (creo)

    // Mostramos tablero inicial
    mostrarTablero(tablero);

    // Bucle principal del juego
	while (!victoria && movimientos < MAX_MOVIMIENTOS) { // el whiles es por que sigue hasta que alguien gane o se llené el tablero
		// aqui definimos la ficha del jugador actual es decir si es X o O
        char ficha = (turno == 1) ? 'X' : 'O';

		// Pedimos columna al jugador actual es decir si es 1 o 2
        int columna = pedirColumna(turno);

		// Intentamos colocar la ficha es decir si se pudo colocar o no
		if (colocarFicha(tablero, columna, ficha)) {// este if verifica si se pudo colocar la ficha
            // Si se pudo colocar, aumentamos movimientos
			movimientos++; // aumentamos el contador de movimientos

            // Mostramos el tablero actualizado
            mostrarTablero(tablero);

            // Revisamos si este jugador ganó
			if (verificarVictoria(tablero, ficha)) { // este if verifica si el jugador actual ganó
				cout << "¡Jugador " << turno << " ha ganado!" << endl; // mensaje de victoria
                victoria = true; // Activamos la bandera de victoriaES Decir si alguien gano
            }
            else {
                // Cambiamos de turno si no hubo victoria
                turno = (turno == 1) ? 2 : 1; 
            }
        }
    }

    // Si se llenó el tablero y no hubo ganador
    if (!victoria) {
        cout << "El juego termino en empate." << endl;
    }

    return 0; // Fin del programa
}
