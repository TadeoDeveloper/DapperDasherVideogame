#include "raylib.h"
// Custom data structure to hold animation data
struct AnimData
{
    Rectangle rec; // Rectangle representing the texture
    Vector2 pos; // Position of the texture
    int frame; // Current frame of the animation
    float updateTime; // Time before the next frame update
    float runningTime; // Time elapsed since the last frame update
};

bool isOnGround(AnimData data, int windowHeight ) {
    
    return data.pos.y >= windowHeight - data.rec.height; // Returns true if the rectangle is on the ground

}

// Function to update animation data
AnimData updateAnimData(AnimData data, float deltaTime, int maxFrame) {

    // Update the running time
    data.runningTime += deltaTime; // Increase the running time by the delta time
    if (data.runningTime >= data.updateTime) {

        data.runningTime = 0.0; // Reset the running time
        // Update the animation frame
        data.rec.x = data.frame * data.rec.width; // Upgrade the rectangle's X position based on the current frame
        data.frame++; // Increases the frame count
        if (data.frame > maxFrame) { // Check if the frame count exceeds the number of frames in the texture
            
            data.frame = 0; // Reset the frame count if it exceeds the number of frames

        }
    }
    // Always return data to avoid missing return statement
    return data;

}

int main() {

    // Window dimensions with arrays
    int windowDimensions[2];
    windowDimensions[0] = 512;
    windowDimensions[1] = 380;
 
    InitWindow(windowDimensions[0], windowDimensions[1], "Dasher Game!");

    //  Acceleration due to gravity (pixels/frame)/s
    const int gravity = 1'000; // Gravedad que afecta al rectángulo
    
    // Nebula variables
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png"); // Carga la textura de la nebulosa desde un archivo

    const int sizeOfNebulae{6}; // Number of nebulae in the game
    AnimData nebulae[sizeOfNebulae]{}; // Array of AnimData for multiple nebulae

    // for loop to initialize each nebula's animation data
    for (int i = 0; i < sizeOfNebulae; i++) {

        nebulae[i].rec.x = 0.0; // X position of the rectangle representing the texture
        nebulae[i].rec.y = 0.0; // Y position of the rectangle representing the texture
        nebulae[i].rec.width = nebula.width/8; // Width of the rectangle representing the texture (assuming the texture has 8 frames)
        nebulae[i].rec.height = nebula.height/8; // Height of the rectangle representing the texture
        nebulae[i].pos.y = windowDimensions[1] - nebula.height/8; // Y position of the nebula (on the ground)
        nebulae[i].frame = 0; // Animation frame for the nebula
        nebulae[i].runningTime = 0.0; // Time between frames in seconds;
        nebulae[i].updateTime = 1.0/16.0; // Time between frames in seconds
        nebulae[i].pos.x = windowDimensions[0] + i * 300; // X position of the nebula (off the right side of the screen)
    }

    // Finish line position
    float finishLine{ nebulae[sizeOfNebulae - 1].pos.x };
    
    int nebVel{-200}; 

    // Scarfy variables
    Texture2D scarfy = LoadTexture("textures/scarfy.png"); // Carga la textura del personaje (scarfy) desde un archivo
    AnimData scarfyData; // struct to hold scarfy animation data
    scarfyData.rec.width = scarfy.width/6; // Width of the rectangle representing the texture (assuming the texture has 6 frames)
    scarfyData.rec.height = scarfy.height; // Height of the rectangle representing the texture
    scarfyData.rec.x = 0; // X position of the rectangle representing the texture
    scarfyData.rec.y = 0; // Y position of the rectangle representing the texture
    scarfyData.pos.x = windowDimensions[0]/2 - scarfyData.rec.width/2; // Center the character in the window
    scarfyData.pos.y = windowDimensions[1] - scarfyData.rec.height; // Y position of the character (on the ground)
    scarfyData.frame = 0; // Animation frame for the character
    scarfyData.updateTime = 1.0/12.0; // Time between frames in seconds
    scarfyData.runningTime = 0.0; // Variable to keep track of the running time for animation


    // Is the rectangle in the air?
    bool isInAir{};
    // Jump velocityn(pixels/second)
    int jumpVel = -600;

    int velocity = 0; // Velocidad de desplazamiento en píxeles/frame

    Texture2D background = LoadTexture("textures/far-buildings.png"); // Uploads the background texture from a file
    float bgX{}; // Variable to hold the background X position
    Texture2D midground = LoadTexture("textures/back-buildings.png"); // Uploads the midground texture from a file
    float mgX{}; // Variable to hold the midground X position
    Texture2D foreground = LoadTexture("textures/foreground.png"); // Uploads the foreground texture from a file
    float fgX{}; // Variable to hold the foreground X position

    bool collision{}; // Variable to hold collision state

    SetTargetFPS(60); // Establece la tasa de fotogramas a 60 FPS
    while (!WindowShouldClose()) { // Bucle principal del juego WindowShouldClose es una función que verifica si la ventana debe cerrarse
       
        // Delta time (time since last frame)
        const float dt = GetFrameTime(); // get the time elapsed since the last frame 
        
        // start drawing
        BeginDrawing();
        ClearBackground(WHITE);

        // Scroll background
        bgX -= 20 * dt; // Move the background to the left at a speed of 20 pixels per second
        if (bgX <= -background.width * 2) { // Check if the background has moved off the screen

            bgX = 0.0; // Reset the background position to the starting point
        }

        // Scroll midground
        mgX -= 40 * dt; // Move the midground to the left at a speed of 40 pixels per second
        if (mgX <= -midground.width * 2) { // Check if the midground has moved off the screen

            mgX = 0.0; // Reset the midground position to the starting point
        }

        // Scroll foreground
        fgX -= 80 * dt; // Move the foreground to the left at a speed of 80 pixels per second
        if (fgX <= -foreground.width * 2) { // Check if the foreground has moved off the screen

            fgX = 0.0; // Reset the foreground position to the starting point
        }
        
        // Draw background
        Vector2 bg1Pos{bgX, 0.0}; // Create a Vector2 to hold the background position
        DrawTextureEx(background, bg1Pos, 0.0, 2.0, WHITE); // Draws the background texture at position (0, 0) with no rotation and scale of 1.0
        Vector2 bg2Pos{bgX + background.width * 2, 0.0}; // Create a Vector2 to hold the second background position
        DrawTextureEx(background, bg2Pos, 0.0, 2.0, WHITE); // Draws the second background texture at position (background.width, 0) with no rotation and scale of 1.0

        // Draw midground
        Vector2 mg1Pos{mgX, 0.0}; // Create a Vector2 to hold the midground position
        DrawTextureEx(midground, mg1Pos, 0.0, 2.0, WHITE); // Draws the midground texture at position (0, 0) with no rotation and scale of 1.0
        Vector2 mg2Pos{mgX + midground.width * 2, 0.0}; // Create a Vector2 to hold the second midground position
        DrawTextureEx(midground, mg2Pos, 0.0, 2.0, WHITE); // Draws the second midground texture at position (midground.width, 0) with no rotation and scale of 1.0

        // Draw foreground
        Vector2 fg1Pos{fgX, 0.0}; // Create a Vector2 to hold the foreground position
        DrawTextureEx(foreground, fg1Pos, 0.0, 2.0, WHITE); // Draws the foreground texture at position (0, 0) with no rotation and scale of 1.0
        Vector2 fg2Pos{fgX + foreground.width * 2, 0.0}; // Create a Vector2 to hold the second foreground position
        DrawTextureEx(foreground, fg2Pos, 0.0, 2.0, WHITE); // Draws the second foreground texture at position (foreground.width, 0) with no rotation and scale of 1.0

        // Perform ground check
        if (isOnGround(scarfyData, windowDimensions[1])) { // Verifica si el rectángulo está en el suelo

            // rectangle is on the ground
            velocity = 0; // Resetea la velocidad al estar en el suelo
            isInAir = false; // El rectángulo no está en el aire
        }
        else {
            // rectangle is in the air
            velocity += gravity * dt; // Aplica la gravedad al rectángulo}
            isInAir = true; // El rectángulo está en el aire
        }
        // Jump logic
        if(IsKeyPressed(KEY_SPACE) && !isInAir) { // Verifica si se presiona la tecla ESPACIO
           
            velocity += jumpVel; // Aumenta la velocidad al presionar la tecla ESPACIO

        }

        for (int i = 0; i < sizeOfNebulae; i++) {

        // Update the position of each nebula
        nebulae[i].pos.x += nebVel * dt; // Update the nebula's horizontal position based on its velocity and delta time

        }

        // Check if the nebula is off the screen
        finishLine += nebVel * dt; // Update the finish line position based on the nebula velocity and delta time

        // Update scarfy position
        scarfyData.pos.y += velocity * dt; // Actualiza la posición vertical del rectángulo

        // Update scafy's animation frame
        if (!isInAir) {
            
            scarfyData = updateAnimData(scarfyData, dt, 5); // Update the animation data for scarfy if it is on the ground
       
        }

        // for loop to update each nebula's animation frame
        for (int i = 0; i < sizeOfNebulae; i++) {

            nebulae[i] = updateAnimData(nebulae[i], dt, 7); // Update the animation data for each nebula

            }
  
        for (AnimData nebula : nebulae) {

            float pad{50};
            Rectangle nebRec{
                nebula.pos.x + pad, // X position of the nebula
                nebula.pos.y + pad, // Y position of the nebula
                nebula.rec.width - 2* pad, // Width of the nebula rectangle
                nebula.rec.height - 2* pad // Height of the nebula rectangle
            };
            Rectangle scarfyRec{
                scarfyData.pos.x, // X position of the scarfy rectangle
                scarfyData.pos.y, // Y position of the scarfy rectangle
                scarfyData.rec.width, // Width of the scarfy rectangle
                scarfyData.rec.height // Height of the scarfy rectangle
            };
            if (CheckCollisionRecs(nebRec, scarfyRec)) {
                collision = true; // Set collision to true if the rectangles collide
            }
        }

        if (collision) { // Check if there is a collision between the nebula and scarfy
            // lose the game
            DrawText("Game Over!!", windowDimensions[0]/4, windowDimensions[1]/2, 40, RED);
        }
        else if (scarfyData.pos.x >= finishLine) { // Check if scarfy has reached the finish line
            // win the game
            DrawText("You Win!!", windowDimensions[0]/4, windowDimensions[1]/2, 40, GREEN); // Draws the win message in the center of the screen
        }
        else {
            for (int i = 0; i < sizeOfNebulae; i++) {

            // Draw nebula
            DrawTextureRec(nebula, nebulae[i].rec, nebulae[i].pos, WHITE); // Draws a part of the nebula texture defined by the rectangle nebRec at the position nebPos with white tint
            }

            // Draw scarfy 
            DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, WHITE); // Draw the scarfy texture defined by the rectangle scarfyRec at the position scarfyPos with white tint
            }


      
        EndDrawing();
    }
    UnloadTexture(scarfy); // Libera la textura del personaje
    UnloadTexture(nebula); // Libera la textura de la nebulosa
    UnloadTexture(background); // Libera la textura del fondo
    UnloadTexture(midground); // Libera la textura del medio fondo
    UnloadTexture(foreground); // Libera la textura del primer plano

    CloseWindow(); // Cierra la ventana y libera recursos

}
    
    