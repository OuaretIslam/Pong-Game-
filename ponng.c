#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define CALIBER 12
//  Les enregistrements 
typedef enum GameScreen { TITLE = 0,LEVEL , GAMEPLAY1 , GAMEPLAY2 , GAMEPLAY3, ENDING } GameScreen;
typedef enum Direction { UP = 0, DOWN } Direction;
// Les variables globales. 
Rectangle screen, playableBorder, top, bottom, ball, leftRacket, rightRacket;
int rightScore = 0, leftScore = 0, scoreWidth, winner;
// Les sous programmes.
void InitializeElements(void);
void ServeBall(void);
void MoveBall1(void);
void MoveBall2(void);
void MoveBall3(void);
void MoveRacket(Rectangle *pRacket, Direction pDir, float i);

// Initialiser la fenêtre et les éléments principaux du jeu.
void InitializeElements(void)
{
    InitWindow(0, 0, "Pong project");
    // Calculer la taille, la position et les limites intérieures de la fenêtre.
    screen = (Rectangle){0, 0, GetScreenWidth()/2, GetScreenHeight()/2};
    playableBorder = (Rectangle){CALIBER, CALIBER, screen.width - (2*CALIBER) , screen.height - (2*CALIBER)};
    top = (Rectangle) {screen.x, screen.y, playableBorder.width, playableBorder.y+CALIBER};
    bottom = (Rectangle) {screen.x, playableBorder.height, screen.width, screen.y};
    SetWindowPosition(screen.width/2, screen.height/2);
    SetWindowSize(screen.width, screen.height);
    SetTargetFPS(60);

    // Initialisation des elements.
    ball = (Rectangle) {playableBorder.width/2, playableBorder.height/2, CALIBER, CALIBER};
    leftRacket = (Rectangle) {playableBorder.x + CALIBER, playableBorder.height/2, CALIBER, 5*CALIBER};
    rightRacket = (Rectangle) {playableBorder.width - CALIBER, playableBorder.height/2, CALIBER, 5*CALIBER};
    scoreWidth = MeasureText("00", 60);
}

// Gérer le mouvement de la balle et sa vitesse (1). 
void MoveBall1(void)
{
    // Gerer la vitesse de la balle (niveau easy).
    static int xx = CALIBER/3;
    static int yy = CALIBER/3;
    
// Verifier la cilision des raquettes et de la balle.    
    if ((CheckCollisionRecs(ball, leftRacket) && ball.x < leftRacket.x + leftRacket.width) ||
        (CheckCollisionRecs(ball, rightRacket) && ball.x > rightRacket.x - rightRacket.width))
        xx = -xx;
    else
        if (CheckCollisionRecs(ball, top) || CheckCollisionRecs(ball, bottom))
            yy = -yy;
        else
        {
            //Incrementer et afficher le score. 
            if (ball.x < (screen.x + 2*CALIBER + CALIBER/2))
            {
                ++rightScore;
                ServeBall();
            }
            else if (ball.x > (screen.width - 2*CALIBER - CALIBER/2))
            {
                ++leftScore;
                ServeBall();
            }
        }

  // Gerer le mouvement de la balle.
    ball.x += xx;
    ball.y += yy;
}
// Gérer le mouvement de la balle et sa vitesse (2)) 
void MoveBall2(void)
{
     // Gerer la vitesse de la balle (niveau medium).
    static int xx = CALIBER/2;
    static int yy = CALIBER/2;

   // Verifier la cilision des raquettes et de la balle. 
    if ((CheckCollisionRecs(ball, leftRacket) && ball.x < leftRacket.x + leftRacket.width) ||
        (CheckCollisionRecs(ball, rightRacket) && ball.x > rightRacket.x - rightRacket.width))
        xx = -xx;
    else
        if (CheckCollisionRecs(ball, top) || CheckCollisionRecs(ball, bottom))
            yy = -yy;
        else
        {
            //Incrementer et afficher le score.
            if (ball.x < (screen.x + 2*CALIBER + CALIBER/2))
            {
                ++rightScore;
                ServeBall();
            }
            else if (ball.x > (screen.width - 2*CALIBER - CALIBER/2))
            {
                ++leftScore;
                ServeBall();
            }
        }

    // Gerer le mouvement de la balle.
    ball.x += xx;
    ball.y += yy;
}
// Gérer le mouvement de la balle et sa vitesse (3).
void MoveBall3(void)
{
    // Gerer la vitesse de la balle (niveau hard).
    static int xx = CALIBER/1.5;
    static int yy = CALIBER/1.5;

    // Verifier la cilision des raquettes et de la balle.
    if ((CheckCollisionRecs(ball, leftRacket) && ball.x < leftRacket.x + leftRacket.width) ||
        (CheckCollisionRecs(ball, rightRacket) && ball.x > rightRacket.x - rightRacket.width))
        xx = -xx;
    else
        if (CheckCollisionRecs(ball, top) || CheckCollisionRecs(ball, bottom))
            yy = -yy;
        else
        {
            //Incrementer et afficher le score.           
            if (ball.x < (screen.x + 2*CALIBER + CALIBER/2))
            {
                ++rightScore;
                ServeBall();
            }
            else if (ball.x > (screen.width - 2*CALIBER - CALIBER/2))
            {
                ++leftScore;
                ServeBall();
            }
        }

   // Gerer le mouvement de la balle.
    ball.x += xx;
    ball.y += yy;
}

// Gerer le mouvement de la raquette.
void MoveRacket(Rectangle *pRacket, Direction pDir, float i)
{
    int step = (pDir == UP)? -CALIBER: CALIBER;

    if ((CheckCollisionRecs(top, *pRacket) && pDir == UP) ||
        (CheckCollisionRecs(bottom, *pRacket) && pDir == DOWN))
            return;
    pRacket->y += step*i;
}


// Service de la balle apres avoir marqué.
void ServeBall(void)
{
    ball.x = playableBorder.width/2;
    ball.y = playableBorder.height/2  ; 
}


int main(void)
{
    float f=00;
    GameScreen currentScreen = TITLE;
    InitializeElements();
    // Importer les périphérique audio .
    InitAudioDevice();
    
       
    Sound sound2 = LoadSound("Game_Over_Voice_-_Sound_Effect_HD.mp3");
    Sound sound1 = LoadSound("mixkit-light-impact-on-the-ground-2070.wav");
    Sound sound3 = LoadSound("choose your level.mp3");

    
    while (!WindowShouldClose()) 
    {
        
        switch(currentScreen)
        {
            case TITLE:
            // Demarrer le jeu.
            {
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = LEVEL;
                    PlaySound(sound3);
                }
            } break;
            
            case LEVEL:
            {
                // Gerer la difficulté (la vitesse de la raquette ).
                if(IsKeyPressed(KEY_V))
                {
                    f=0.6;
                    currentScreen = GAMEPLAY3;
                }
                if(IsKeyPressed(KEY_G))
                {
                    f=0.45;
                    currentScreen = GAMEPLAY2;
                }
                if(IsKeyPressed(KEY_K))
                {
                    f=0.3;
                    currentScreen = GAMEPLAY1;
                } 
            } break;                
            case GAMEPLAY1:
            {
                MoveBall1();

                // verifier les commandes et la vitesse de mouvement de la raquette(1).
                if (IsKeyDown(KEY_UP))
                    MoveRacket(&leftRacket, UP, 1.00);
                else if (IsKeyDown(KEY_DOWN))
                    MoveRacket(&leftRacket, DOWN, 1.00);
                if(rightRacket.y<ball.y)
                    MoveRacket(&rightRacket, DOWN, f);
                else if(rightRacket.y>ball.y)
                    MoveRacket(&rightRacket, UP, f);
                if(CheckCollisionRecs(ball , leftRacket)|| CheckCollisionRecs(ball , rightRacket))
                {
                    PlaySound(sound1);
                }
                if((rightRacket.x > ball.x)||(leftRacket.x < ball.x))
                {
                    PlaySound(sound2);
                }
                 // verifier le nombre de points en une partie. 
                if ((leftScore >= 10) || (rightScore >= 10))
                {
                    if (abs(leftScore - rightScore) < 1)
                        break;
                    // Determiner le gagnant.
                    winner = (leftScore > rightScore)? 1 : 2;
                    rightScore = leftScore = 0;
                    // Réinitialiser le score.                   
                    currentScreen = ENDING;
                }
            } break;
            case GAMEPLAY2:
            {
                MoveBall2();
             // verifier les commandes et la vitesse de mouvement de la raquette (2).
                
                if (IsKeyDown(KEY_UP))
                    MoveRacket(&leftRacket, UP, 1.00);
                else if (IsKeyDown(KEY_DOWN))
                    MoveRacket(&leftRacket, DOWN, 1.00);
                if(rightRacket.y<ball.y)
                    MoveRacket(&rightRacket, DOWN, f);
                else if(rightRacket.y>ball.y)
                    MoveRacket(&rightRacket, UP, f);
                if(CheckCollisionRecs(ball , leftRacket)|| CheckCollisionRecs(ball , rightRacket))
                {
                   // Gerer les effets sonore. 
                    PlaySound(sound1);
                }
                if((rightRacket.x > ball.x)||(leftRacket.x < ball.x))
                {
                    PlaySound(sound2);
                } 
                 //Verifier le nombre de points en une partie.
                if ((leftScore >= 10) || (rightScore >= 10))
                {
                    if (abs(leftScore - rightScore) < 1)
                        break;
                    // Determiner le gagnant.
                    winner = (leftScore > rightScore)? 1 : 2;
                    rightScore = leftScore = 0; 
                    // Réinitialiser le score.
                    currentScreen = ENDING;
                }
            } break;
            case GAMEPLAY3:
            {
                MoveBall3();
              // verifier les commandes et la vitesse de mouvement de la raquette(3).
                
                if (IsKeyDown(KEY_UP))
                    MoveRacket(&leftRacket, UP, 1.00);
                else if (IsKeyDown(KEY_DOWN))
                    MoveRacket(&leftRacket, DOWN, 1.00);
                if(rightRacket.y<ball.y)
                    MoveRacket(&rightRacket, DOWN, f);
                else if(rightRacket.y>ball.y)
                    MoveRacket(&rightRacket, UP, f);
                if(CheckCollisionRecs(ball , leftRacket)|| CheckCollisionRecs(ball , rightRacket))
                {
                    //Gerer les effets sonore.
                    PlaySound(sound1);
                }
                if((rightRacket.x > ball.x)||(leftRacket.x < ball.x))
                {
                    PlaySound(sound2);
                }
                // Gerifier le nombre de points en une partie. 
                if ((leftScore >= 10) || (rightScore >= 10))
                {
                    if (abs(leftScore - rightScore) < 1)
                        break;
                    // Determiner le gagnant.
                    winner = (leftScore > rightScore)? 1 : 2;
                    rightScore = leftScore = 0; 
                    // Réinitialiser le score.
                    currentScreen = ENDING;
                }
            } break;         
            case ENDING:
            {
                // Rejouer ou quitter le jeu.
              
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                    currentScreen = LEVEL;
            } break;
            default: break;
        }

        // Afficher le rendu.
        BeginDrawing();
        switch(currentScreen)
        {
            case TITLE:
            {
                ClearBackground(BLACK);
                DrawRectangle( 160, 10 , 630,140,MAROON);
                DrawText("PONG GAME ", 180 , 15 , 100,RAYWHITE );
                
                DrawRectangle(230, 265 , 490 ,60,WHITE );
                DrawText("  Press enter to start", 220,270,40,DARKGRAY);
 

            } break;
            case LEVEL:
            {
                // Choisir la difficulté.
                ClearBackground(BLACK);
                DrawRectangle(50,50,620,85,MAROON);
                DrawText("choose your level :",70,60,60,RAYWHITE);
                
                DrawRectangle(70,160,550,40,WHITE);
                DrawText("1- press k and enter for EASY",80,170,30,MAROON);
                
                DrawRectangle(70,205,550,40,WHITE);
                DrawText("2-press G and enter for MEDIUM",80,215,30,MAROON);
                
                DrawRectangle(70,250,550,40,WHITE);
                DrawText("3-press V and enter for HARD",80,260,30,MAROON);
            } break;                
                
            case GAMEPLAY1:
            // Le dessin et l'affichage des elements du jeu(1).
            {
                // Dessiner et afficher le terrain. 
                DrawRectangle(screen.x, screen.y, screen.width, screen.height, DARKBLUE);
                DrawRectangle(screen.x, playableBorder.y, screen.width, playableBorder.height, BLACK);
                DrawRectangle((screen.width/2) - 5, playableBorder.y, CALIBER, playableBorder.height, GRAY); 
                // Dessiner et afficher le score.
                DrawText(TextFormat("%02d", leftScore), (screen.width/2) - 50 - scoreWidth, 50, 60, GRAY);
                DrawText(TextFormat("%02d", rightScore), (screen.width/2) + 50, 50, 60, GRAY);  
                // Dessiner et afficher la balle. 
                DrawRectangle(ball.x, ball.y, ball.width, ball.height, GREEN);
                // Dessiner et afficher les raquettes. 
                DrawRectangle(leftRacket.x, leftRacket.y, leftRacket.width, leftRacket.height, BLUE);
                DrawRectangle(rightRacket.x, rightRacket.y, rightRacket.width, rightRacket.height,RED );
            } break;
            case GAMEPLAY2:
            // Le dessin et l'affichage des elements du jeu(2).           
            {
                // Dessiner zt afficher  le terrain.
                DrawRectangle(screen.x, screen.y, screen.width, screen.height, DARKBLUE);
                DrawRectangle(screen.x, playableBorder.y, screen.width, playableBorder.height, BLACK);
                DrawRectangle((screen.width/2) - 5, playableBorder.y, CALIBER, playableBorder.height, GRAY); 
                // Dessiner et afficher le score. 
                DrawText(TextFormat("%02d", leftScore), (screen.width/2) - 50 - scoreWidth, 50, 60, GRAY);
                DrawText(TextFormat("%02d", rightScore), (screen.width/2) + 50, 50, 60, GRAY);  
                // Dessiner et afficher la balle.
                DrawRectangle(ball.x, ball.y, ball.width, ball.height, GREEN);
                // Dessiner et afficher les raquettes.
                DrawRectangle(leftRacket.x, leftRacket.y, leftRacket.width, leftRacket.height, BLUE);
                DrawRectangle(rightRacket.x, rightRacket.y, rightRacket.width, rightRacket.height,RED );
            } break;
            case GAMEPLAY3:
            // Le dessin et l'affichage des elements du jeu(3).
            {
                // Dessiner et afficher  le terrain.
                DrawRectangle(screen.x, screen.y, screen.width, screen.height, DARKBLUE);
                DrawRectangle(screen.x, playableBorder.y, screen.width, playableBorder.height, BLACK);
                DrawRectangle((screen.width/2) - 5, playableBorder.y, CALIBER, playableBorder.height, GRAY); 
                // Dessiner et afficher le score. 
                DrawText(TextFormat("%02d", leftScore), (screen.width/2) - 50 - scoreWidth, 50, 60, GRAY);
                DrawText(TextFormat("%02d", rightScore), (screen.width/2) + 50, 50, 60, GRAY);  
                // Dessiner et afficher la balle.
                DrawRectangle(ball.x, ball.y, ball.width, ball.height, GREEN);
                // Dessiner et afficher les raquettes.
                DrawRectangle(leftRacket.x, leftRacket.y, leftRacket.width, leftRacket.height, BLUE);
                DrawRectangle(rightRacket.x, rightRacket.y, rightRacket.width, rightRacket.height,RED );
            } break;
            case ENDING:
            {
                // Afficher les messaages a la fin dune partie.
                ClearBackground(BLACK);
                DrawRectangle(screen.x + CALIBER*6,screen.y + CALIBER*4,580,100,WHITE);
                DrawText(TextFormat("Winner is Player %d", winner), 80 , 60, 60, RED);

                DrawText("Press ENTER to PLAY AGAIN", 80, 220, 40, RED);
                DrawText("Press ESCAPE to QUIT", 80, 270, 40, BLUE);
            } break;
            default: break;
            }
            // Terminer la partie. 
         // Arreter le dessin .    
        EndDrawing();
    }
    // Arreter les son.
    StopSoundMulti();
    
    UnloadSound(sound2);
    UnloadSound(sound1);
    UnloadSound(sound3);
    
    CloseAudioDevice();
    // Fermer la fenetre de jeu.
    CloseWindow();
    return 0;
}
