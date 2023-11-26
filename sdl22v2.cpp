/*
 *  More Lighting
 *
 *  Demonstrates spotlights, lighting near large objects, two sided lighting
 *  and similar advanced lighting techniques using SDL2.
 *
 *  Key bindings:
 *  space      Play boing sound
 *  l/L        Toggle lighting on/off
 *  t/T        Toggle textures on/off
 *  p/P        Toggle projection between orthogonal/perspective
 *  b/B        Toggle display of quads
 *  +/-        Increase/decrease number of quads
 *  F1         Toggle smooth/flat shading
 *  F2         Toggle local viewer mode on/off
 *  F3         Toggle two sided mode on/off
 *  'i'        Toggle light at infinity
 *  a/A        Decrease/increase ambient light
 *  d/D        Decrease/increase diffuse light
 *  s/S        Decrease/increase specular light
 *  e/E        Decrease/increase emitted light
 *  n/N        Decrease/increase shininess
 *  []         Decrease/increase spot directon
 *  {}         Decrease/increase spot cutoff
 *  1/!        Decrease/increase constant attenuation
 *  2/@        Decrease/increase linear attenuation
 *  3/#        Decrease/increase quadratic attenuation
 *  x/X        Decrease/increase light X-position
 *  y/Y        Decrease/increase light Y-position
 *  z/Z        Decrease/increase light Z-position
 *  arrows     Change view angle
 *  PgDn/PgUp  Zoom in and out
 *  0          Reset view angle
 *  ESC        Exit
 */
#include "CSCIx229.h"
#include "ProjectEX.h"
#include <iostream>

using namespace std;
int mode = 0;            //  Display mode
int axes = 1;            //  Display axes
double asp = 1;          //  Aspect ratio
int dim = 500;           //  Size of world
int width=25;               //world width
int renderDistance = 25;
double sideLengths = 4;
Player play = Player(width*sideLengths);
//ChunkMap* map = new ChunkMap(width,renderDistance);
ChunkMap* map = nullptr;

int th=0;         //  Azimuth of view angle
int ph=0;         //  Elevation of view angle


//lighting
int emission  =   100;  // Emission intensity (%)
int ambient   =  0;  // Ambient intensity (%)
int diffuse   =  50;  // Diffuse intensity (%)
int specular  =   35;  // Specular intensity (%)


/*
 *  Draw vertex in polar coordinates with normal
 */
static void Vertex(double th,double ph)
{
   double x = Sin(th)*Cos(ph);
   double y = Cos(th)*Cos(ph);
   double z =         Sin(ph);
   //  For a sphere at the origin, the position
   //  and normal vectors are the same
   glNormal3d(x,y,z);
   glVertex3d(x,y,z);
}

/*
 *  Draw a ball
 *     at (x,y,z)
 *     radius (r)
 */
static void ball(double x,double y,double z,double r)
{
   //  Save transformation
   //  Offset, scale and rotate
   glPushMatrix();
   glTranslated(x,y,z);
   glScaled(r,r,r);
   //  Bands of latitude
   for (int ph=-90;ph<90;ph+=10)
   {
      glBegin(GL_QUAD_STRIP);
      for (int th=0;th<=360;th+=2*10)
      {
         Vertex(th,ph);
         Vertex(th,ph+10);
      }
      glEnd();
   }
   glPopMatrix();
   //  Undo transofrmations
}






void lighsetup(){
      glShadeModel(GL_SMOOTH);
      float Ambient[]   = {(float)0.01*ambient ,(float)0.01*ambient ,(float)0.01*ambient ,1.0};
      float Diffuse[]   = {(float)0.01*diffuse ,(float)0.01*diffuse ,(float)0.01*diffuse ,1.0};
      float Specular[]  = {(float)0.01*specular,(float)0.01*specular,(float)0.01*specular,1.0};
      float Position[]  = {play.Ex,play.Ey,play.Ez,1};

      glColor3d(1,1,1);
      ball(Position[0],Position[1],Position[2],5);
      //  OpenGL should normalize normal vectors
      glEnable(GL_NORMALIZE);
      //  Enable lighting
      glEnable(GL_LIGHTING);
      //  Location of viewer for specular calculations
      
      glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER,1);
      glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
      glEnable(GL_COLOR_MATERIAL);
      //  Enable light 0
      glEnable(GL_LIGHT0);
      //  Set ambient, diffuse, specular components and position of light 0
      glLightfv(GL_LIGHT0,GL_AMBIENT ,Ambient);
      glLightfv(GL_LIGHT0,GL_DIFFUSE ,Diffuse);
      glLightfv(GL_LIGHT0,GL_SPECULAR,Specular);
      glLightfv(GL_LIGHT0,GL_POSITION,Position);
}

void fogsetup(){
   float colorGray[] = {0.75,0.75,0.75};
   glEnable(GL_FOG);
   glFogi(GL_FOG_MODE,GL_EXP2);
   glFogfv(GL_FOG_COLOR, colorGray);
   glFogf(GL_FOG_DENSITY, 0.0007);
}









/*
 *  SDL calls this routine to display the scene
 */
void display(SDL_Window* window)
{
   if(map == nullptr){
      cout<<"generating map..."<<endl;
      map = new ChunkMap(width,renderDistance);
      map->PopulateChunks();
      map->PopulateBiomes();
      map->PopulateHeights();
      map->PopulateNormals();
      cout<<"map successfully generated"<<endl;
   }
   

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
   

    //  Set perspective
    glLoadIdentity();
    play.PlayerLookat();

    //player collision
    

    //fog
    //fogsetup();
   lighsetup();

    map->Draw(play.Ex,play.Ez);
    //  Display parameters
    glWindowPos2i(5,5);
    Print("Camera X/Z=%f,%f Camera Ph/Th %d,%d",play.Ex,play.Ez,play.ph,play.th);
    //  Render the scene and make it visible
    ErrCheck("display");
    glFlush();
   SDL_GL_SwapWindow(window);
}

/*
 *  Call this routine when a key is pressed
 *     Returns 1 to continue, 0 to exit
 */
int key(Mix_Chunk* boing)
{
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    int shift = SDL_GetModState()&KMOD_SHIFT;

    //  Exit on ESC
    if (keys[SDL_SCANCODE_ESCAPE])
        return 0;
    //  Reset view angle
    else if (keys[SDL_SCANCODE_0])
    {

    }
    if(keys[SDL_SCANCODE_SPACE]){
      play.PlayerMove('u');
    }
    if(keys[SDL_SCANCODE_UP]){
        play.PlayerRotate('u',1);
    }
    else if(keys[SDL_SCANCODE_DOWN]){
        play.PlayerRotate('d',1);
    }
    

    if(keys[SDL_SCANCODE_W]){
        play.PlayerMove('f');
    }
    if(keys[SDL_SCANCODE_S]){
        play.PlayerMove('b');
    }
    if(keys[SDL_SCANCODE_A]){
        play.PlayerMove('l');
    }
    if(keys[SDL_SCANCODE_D]){
        play.PlayerMove('r');
    }

    //  Update projection
    Project(60, asp, dim);
    //  Return 1 to keep running
    return 1;
    }

/*
 *  Call this routine when the window is resized
 */
void reshape(SDL_Window* window)
{
   int width,height;
   SDL_GetWindowSize(window,&width,&height);
   //  Ratio of the width to the height of the window
   asp = (height>0) ? (double)width/height : 1;
   //  Set the viewport to the entire window
   glViewport(0,0, width,height);
   //  Set projection
   Project(60, asp, dim);
}
/*
 *  Start up SDL and tell it what to do
 */
int main(int argc,char* argv[])
{
   int run=1;
   double t0=0;

   //  Initialize SDL
   SDL_Init(SDL_INIT_VIDEO);
   //  Set size, resizable and double buffering
   SDL_Window* window = SDL_CreateWindow("More Lighting - SDL2",SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,600,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
   if (!window) Fatal("Cannot create window\n");
   SDL_GL_CreateContext(window);
#ifdef USEGLEW
   //  Initialize GLEW
   if (glewInit()!=GLEW_OK) Fatal("Error initializing GLEW\n");
#endif
   //  Set screen size
   reshape(window);

   //  Load textures

   //initilize player


   //  Initialize audio
   if (Mix_OpenAudio(44100,AUDIO_S16SYS,2,4096)) Fatal("Cannot initialize audio\n");
   //  Load boing
   Mix_Chunk* boing = Mix_LoadWAV("boing.wav");
   if (!boing) Fatal("Cannot load boing.wav\n");

   //  SDL event loop
   ErrCheck("init");
   while (run)
   {
      //  Elapsed time in seconds
      double t = SDL_GetTicks()/1000.0;
      //  Process all pending events
      SDL_Event event;
      while (SDL_PollEvent(&event))
         switch (event.type)
         {
            case SDL_WINDOWEVENT:
               if (event.window.event==SDL_WINDOWEVENT_RESIZED)
               {
                  cout<<"resized"<<endl;
                  SDL_SetWindowSize(window,event.window.data1,event.window.data2);
                  reshape(window);
               }
               break;
            case SDL_QUIT:
               run = 0;
               break;
            case SDL_KEYDOWN:
               run = key(boing);
               t0 = t+0.5;  // Wait 1/2 s before repeating
               break;
            default:
               //  Do nothing
               break;
         }
      //  Repeat key every 50 ms
      if (t-t0>0.005)
      {
         run = key(boing);
         t0 = t;
      }
      //  Display
      display(window);
      //  Slow down display rate to about 100 fps by sleeping 5ms
      SDL_Delay(5);
   }
   //  Shut down SDL
   delete map;
   Mix_CloseAudio();
   SDL_Quit();
   return 0;
}
