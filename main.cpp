#include "raylib.h"
#include <iostream>
#include <chrono>

// funcion para elegir la direccion aleatoria de epstein
float elegirDireccion() {
	float numeroEntreUnoYDiez = GetRandomValue(1,10);
	float positivoONegativo = (GetRandomValue(0,1) == 1) ? 1 : -1;
	float numeroFinal = positivoONegativo * numeroEntreUnoYDiez;
	return numeroFinal;
}

int main() {
	//ventana
	const float anchoDePantalla = 500.0f;
	const float altoDePantalla = 375.0f;
	InitWindow(anchoDePantalla,altoDePantalla,"esquiva a epstein");
	Image icono = LoadImage("icono.png");
	SetWindowIcon(icono);
	UnloadImage(icono);
	Texture2D fondo = LoadTexture("fondo.png");
	
	//variable para saber si estamos en el menu (m), en el juego (j) o en el game over (g)
	char escena = 'm'; //empieza en el menu
	
	//posicion, radio de colision, direccion y velocidad de epstein
	Vector2 epsteinPosicion = { anchoDePantalla/2, altoDePantalla/2 }; //empieza en el centro
	Vector2 epsteinDireccion = { elegirDireccion(), elegirDireccion() }; //funcion del inicio del codigo
	float epsteinRadio = 10.0;
	float epsteinVelocidad = 20.0f;
	float epsteinAumentoDeVelocidad = 0.01;
	Texture2D epsteinTextura = LoadTexture("epstein.png");
	
	//variables del jugador
	float radio = 20.0;
	Vector2 posicion = { anchoDePantalla/2, altoDePantalla - radio };
	float velocidad = 80.0;
	Texture2D textura = LoadTexture("jugador.png");
	
	//delta time
	float delta;
	
	//variable para saber si se acaba de cambiar la escena a gameover
	bool acabaDePerder = false;
	
	SetTargetFPS(60);
	while (!WindowShouldClose()) {
		//escena del juego
		if (escena=='j') {
			//delta time
			delta = GetFrameTime();
			
			//jugador
			//movimiento del jugador
			if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
				posicion.y -= velocidad * delta;
			}
			if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
				posicion.y += velocidad * delta;
			}
			if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
				posicion.x += velocidad * delta;
			}
			if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
				posicion.x -= velocidad * delta;
			}
			//reacomodar al jugador por si se sale de la pantalla despues de mover
			if (posicion.y + radio > altoDePantalla) {
				posicion.y = altoDePantalla - radio;
			}
			if (posicion.y - radio < 0) {
				posicion.y = radio;
			}
			if (posicion.x + radio > anchoDePantalla) {
				posicion.x = anchoDePantalla - radio;
			}
			if (posicion.x - radio < 0) {
				posicion.x = radio;
			}
			
			//epstein
			//rebotar y aumentar velocidad a epstein
			//si choca con el borde de abajo se invierte su direccion vertical (pasa de bajar a subir)
			if (epsteinPosicion.y + epsteinRadio == altoDePantalla) {
				epsteinDireccion.y *= -1;
				epsteinVelocidad += epsteinAumentoDeVelocidad;
				epsteinAumentoDeVelocidad *= 1.1;
			}
			//si choca con el borde de arriba se invierte su direccion vertical (pasa de subir a bajar)
			if (epsteinPosicion.y - epsteinRadio == 0) {
				epsteinDireccion.y *= -1;
				epsteinVelocidad += epsteinAumentoDeVelocidad;
				epsteinAumentoDeVelocidad *= 1.1;
			}
			//si choca con el borde de derecha se invierte su direccion horizontal
			if (epsteinPosicion.x + epsteinRadio == anchoDePantalla) {
				epsteinDireccion.x *= -1;
				epsteinVelocidad += epsteinAumentoDeVelocidad;
				epsteinAumentoDeVelocidad *= 1.1;
			}
			//si choca con el borde de izquierda se invierte su direccion horizontal
			if (epsteinPosicion.x - epsteinRadio == 0) {
				epsteinDireccion.x *= -1;
				epsteinVelocidad += epsteinAumentoDeVelocidad;
				epsteinAumentoDeVelocidad *= 1.1;
			}
			
			//mover a epstein
			epsteinPosicion.x += epsteinDireccion.x * epsteinVelocidad * delta;
			epsteinPosicion.y += epsteinDireccion.y * epsteinVelocidad * delta;
			//si despues de mover esta afuera de la pantalla se reacomoda
			if (epsteinPosicion.x - epsteinRadio < 0) {epsteinPosicion.x = 0 + epsteinRadio;}
			if (epsteinPosicion.x + epsteinRadio > anchoDePantalla) {epsteinPosicion.x = anchoDePantalla - epsteinRadio;}
			if (epsteinPosicion.y - epsteinRadio < 0) {epsteinPosicion.y =0 + epsteinRadio;}
			if (epsteinPosicion.y + epsteinRadio > altoDePantalla) {epsteinPosicion.y = altoDePantalla - epsteinRadio;}
			
			//dibujar
			BeginDrawing();
				//fondo azul oscuro
				ClearBackground(DARKBLUE);
				DrawTexture(fondo, 0, 0, WHITE);
				
				//dibujar al jugador
				DrawTexture(textura, posicion.x - radio, posicion.y - radio, WHITE);
				
				//dibujar a epstein
				DrawTexture(epsteinTextura, epsteinPosicion.x - epsteinRadio, epsteinPosicion.y - epsteinRadio, WHITE);
			EndDrawing();
			
			//si chocan epstein y el jugador se cambia la escena a la del game over
			Vector2 vectorPosicion;
			vectorPosicion.x = posicion.x - epsteinPosicion.x;
			vectorPosicion.y = posicion.y - epsteinPosicion.y;
			float distanciaEntreAmbos = (vectorPosicion.x * vectorPosicion.x) + (vectorPosicion.y * vectorPosicion.y); //sin raiz porque segun gemini es mas rapido
			float radioDeAmbos = (radio + epsteinRadio) * (radio + epsteinRadio);
			if (distanciaEntreAmbos < radioDeAmbos) {
				escena = 'g';
				acabaDePerder = true;
			}
		} else {
			//escena del menu
			if (escena=='m') {
				//cambiar la escena a la del juego si se toca cualquier tecla
				if (GetKeyPressed() > 0) {
					escena = 'j';
				}
				BeginDrawing();
					//color del fondo
					ClearBackground({ 175,250,150,255 });
					
					//titulo
					DrawText("Esquiva A Epstein",150,125,20,BLUE);
					
					//texto para jugar
					DrawText("pulsa cualquier tecla para continuar",150,150,10,{ 100,100,225,127 });
				EndDrawing();
			} else {
				BeginDrawing();
					//color del fondo
					ClearBackground({ 175,0,0,255 });
					
					//titulo
					DrawText("habeis perdido tio",150,125,20,BLUE);
					
					//texto para jugar
					DrawText("pulsa cualquier tecla para salir",150,150,10,{ 100,100,225,127 });
				EndDrawing();
				
				//cerrar el juego si se toca cualquier tecla
				if (GetKeyPressed() > 0) {
					if (!(acabaDePerder)) {
						CloseWindow();
						return 0;
					} else {
						std::chrono::seconds(3);
						acabaDePerder = false;
					}
				}
			}
		}
	}
	CloseWindow();
	return 0;
}
