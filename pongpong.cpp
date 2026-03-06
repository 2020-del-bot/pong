#include <raylib.h>
using namespace std;

int player_score=0;
int cpu_score=0;

Color Green=Color{38,185,154,255};
Color Dark_Green=Color{20,160,133,255};
Color Light_Green=Color{129,204,184,255};
Color Yellow=Color{243,213,91,255};

class Ball
{
    public:

    float x,y;
    int speed_x,speed_y;
    int radius;

void Draw()
    {
        DrawCircle(x,y,radius,Yellow);//X,Y POS ,radius,color
    }

void Update()
    {
        x+=speed_x;
        y+=speed_y;

        if (y+radius>=GetScreenHeight() || y-radius<=0)//getscreen same as height just so we dont declare height car global
        {
            speed_y*=-1;
        }

        if (x+radius>=GetScreenWidth())//getscreen same as width just so we dont declare width car global
        {
            cpu_score++;
            Resetball();
        }

        if(x-radius<=0)
        {
            player_score++;
            Resetball();
        }
    }

    void Resetball()
    {
        x=GetScreenWidth()/2;
        y=GetScreenHeight()/2;

        int speed_choices[2]={-1,1};
        speed_x*=speed_choices[GetRandomValue(0,1)];
        speed_y*=speed_choices[GetRandomValue(0,1)];
    }
};

class Paddle
{
protected:
void LimitMovement()
    {
        if(y<=0)
        {
            y=0;
        }
        if(y+height>=GetScreenHeight())
        {
            y=GetScreenHeight()-height;
        }
    } 

public:
    float x,y;
    float width,height;
    int speed;
    
    void Draw()
    {
        DrawRectangleRounded(Rectangle{x,y,width,height},0.8,0,WHITE);
    }

    void Update()
    {
        if(IsKeyDown(KEY_UP))
        {
            y=y-speed;
        }
        if(IsKeyDown(KEY_DOWN))
        {
            y=y+speed;
        }
        LimitMovement();
    }
};

class CPUPaddle:public Paddle//now cpu has all the methods/args/atributes from Paddle class.OOP INHERITANCE
{
    public:
    void Update(int ball_y)
    {
        if(y+height/2>ball_y)
        {
            y=y-speed;
        }
        if(y+height/2<=ball_y)
        {
            y=y+speed;
        }
        LimitMovement();
    }
};

Music music;
bool isMusicPlaying = true;

Ball ball;//calling an instance
Paddle player;
CPUPaddle cpu;

int main() 
{
    const int Width = 1280;
    const int Height = 800;
    
    InitWindow(Width, Height, "kok");
    SetTargetFPS(90);

    InitAudioDevice();

    music = LoadMusicStream("2tech-audio-background.mp3");  
    SetMusicVolume(music, 0.5f);  // громкость 
    PlayMusicStream(music);

    ball.radius=20;
    ball.x=Width/2;
    ball.y=Height/2;
    ball.speed_x=7;
    ball.speed_y=7;

    player.width=25;
    player.height=120;
    player.x=Width-player.width-10;
    player.y=Height/2-player.height/2;
    player.speed=6;
    
    cpu.height=120;
    cpu.width=25;
    cpu.x=10;
    cpu.y=Height/2-cpu.height/2;
    cpu.speed=6;


    while (WindowShouldClose()==false)//mainloop
    {
        UpdateMusicStream(music);

        BeginDrawing();
       
        
        //updating
        ball.Update();//moving the ball
        player.Update();
        cpu.Update(ball.y);

        //collision check
        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{player.x,player.y,player.width,player.height}))
        {
            ball.speed_x*=-1;
        }

        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{cpu.x,cpu.y,cpu.width,cpu.height}))
        {
            ball.speed_x*=-1;
        }

        //drawing
        ClearBackground(Dark_Green);//deletes last pos of elements
        DrawRectangle(Width/2,0,Width/2,Height,Green);
        DrawCircle(Width/2,Height/2,200,Light_Green);
        DrawLine(Width/2,0,Width/2,Height,WHITE);//line start x pos, start y pos, end x pos, end y pos,color
        ball.Draw();
        cpu.Draw();
        player.Draw();
        DrawText(TextFormat("%i",cpu_score),Width/4-20,20,80,WHITE);
        DrawText(TextFormat("%i",player_score),3*Width/4-20,20,80,WHITE);
        
        EndDrawing();
    }
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}