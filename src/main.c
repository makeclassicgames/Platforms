/*
* Fisicas de Videojuegos: Plataformas
* Ejemplo basico de como implementar Un juego de Plataformas con detección de Físicas
* usando raylib.
* Licencia MIT
*/
#include "raylib.h"

#define MAP_WIDTH 40
#define MAP_HEIGHT 28

#define TILE_SIZE 16

#define GRAVITY 500.0f
#define JUMP_VELOCITY -300.0f

 //estructura para el jugador
typedef struct {
    Rectangle AABB; // Para colisiones
    Vector2 velocity; // Velocidad actual
} Player;

//Mapa de colisiones: 0 = vacío, 1 = sólido
int Map[MAP_WIDTH*MAP_HEIGHT] = {
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,
1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,
1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,
1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,
1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1};
    
Texture2D mapTexture; //Se usará una textura para dibujar el mapa, aunque en este ejemplo se dibuja con rectángulos

int main(void) {
    //inicializcion de la ventana y contexto GL
    InitWindow(640, 448, "Fisicas de Videojuegos: Plataformas");
    SetTargetFPS(60);

    Player player = {0};
    player.AABB = (Rectangle){20, 20, 16, 16};
    player.velocity = (Vector2){0, 0};
    mapTexture = LoadTexture("../resources/map.png"); // Cargar la textura del mapa (opcional, se puede dibujar con rectángulos)
    while (!WindowShouldClose()) {
        // Delta time (tiempo entre frames)
        float dt = GetFrameTime();

        // Entrada de usuario
        if (IsKeyDown(KEY_RIGHT)) player.velocity.x = 100;
        else if (IsKeyDown(KEY_LEFT)) player.velocity.x = -100;
        else player.velocity.x = 0; // Detener horizontalmente si no se presiona ninguna tecla

        if (IsKeyPressed(KEY_SPACE) && player.velocity.y == 0) {
            player.velocity.y = JUMP_VELOCITY; // Saltar
        }
        player.velocity.y += GRAVITY * dt; // Aplicar gravedad
        player.AABB.x += player.velocity.x * dt;
        player.AABB.y += player.velocity.y * dt;

        // Detección de colisiones con el mapa
        int leftTile = (int)(player.AABB.x / TILE_SIZE);
        int rightTile = (int)((player.AABB.x + player.AABB.width) / TILE_SIZE);
        int topTile = (int)(player.AABB.y / TILE_SIZE);
        int bottomTile = (int)((player.AABB.y-0.01f + player.AABB.height) / TILE_SIZE);
        
        //Comprobar si alguna de las esquinas del jugador colisiona con un tile sólido
        bool collisionTop = Map[leftTile + topTile * MAP_WIDTH] == 1 || Map[rightTile + topTile * MAP_WIDTH] == 1;
        bool collisionBottom = Map[leftTile + bottomTile * MAP_WIDTH] == 1 || Map[rightTile + bottomTile * MAP_WIDTH] == 1;
        
        if (collisionTop || collisionBottom) {
            // Colisión detectada, ajustar posición y velocidad
            if (player.velocity.y > 0) { // Cayendo
            player.AABB.y = bottomTile * TILE_SIZE - player.AABB.height;
            player.velocity.y = 0;
            } else if (player.velocity.y < 0) { // Subiendo
            player.AABB.y = (topTile + 1) * TILE_SIZE;
            player.velocity.y = 0;
            }
        }
        
        // Comprobar colisiones horizontales por separado
        int newLeftTile = (int)(player.AABB.x / TILE_SIZE);
        int newRightTile = (int)((player.AABB.x + player.AABB.width) / TILE_SIZE);
        
        bool collisionLeft = Map[newLeftTile + topTile * MAP_WIDTH] == 1 || Map[newLeftTile + bottomTile * MAP_WIDTH] == 1;
        bool collisionRight = Map[newRightTile + topTile * MAP_WIDTH] == 1 || Map[newRightTile + bottomTile * MAP_WIDTH] == 1;
        
        if (collisionRight && player.velocity.x > 0) {
            player.AABB.x = newRightTile * TILE_SIZE - player.AABB.width;
        } else if (collisionLeft && player.velocity.x < 0) {
            player.AABB.x = (newLeftTile + 1) * TILE_SIZE;
        }

        // Dibujar
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawTexture(mapTexture, 0, 0, WHITE);
            DrawText("Usa flechas para mover y espacio para saltar", 10, 10, 20, DARKGRAY);
            DrawRectangleRec(player.AABB, RED);
        EndDrawing();
    }
    //cierre de la ventana y deinicion del contexto GL
    CloseWindow();
    return 0;
}
