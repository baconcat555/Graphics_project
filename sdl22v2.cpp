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
int mode = 0;            //  Display mode
int axes = 1;            //  Display axes
int ph = 90;             //  Elevation of view angle
double asp = 1;          //  Aspect ratio
int dim = 500;           //  Size of world
int move = 0;            //  Move mode
int X = 0, Y = 0;           //  Last mouse location
float z[65][65];       //  DEM data
float zmin = +1e8;       //  DEM lowest location
float zmax = -1e8;       //  DEM highest location
float zmag = 1;          //  DEM magnification
Player play;          //player def


/*
 *  Draw scene
 */
void DEM()
{
    double z0 = (zmin + zmax) / 2;
    //  Apply texture to one large quad
    if (mode == 0)
    {
        glColor3f(1, 1, 1);
        glEnable(GL_TEXTURE_2D);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2d(-512, -512);
        glTexCoord2f(1, 0); glVertex2d(+512, -512);
        glTexCoord2f(1, 1); glVertex2d(+512, +512);
        glTexCoord2f(0, 1); glVertex2d(-512, +512);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
    //  Show DEM wire frame
    else if (mode == 1)
    {
        glColor3f(1, 1, 0);
        for (int i = 0; i < 64; i++)
            for (int j = 0; j < 64; j++)
            {
                float x = 16 * i - 512;
                float y = 16 * j - 512;
                glBegin(GL_LINE_LOOP);
                glVertex3d(x + 0, y + 0, zmag * (z[i + 0][j + 0] - z0));
                glVertex3d(x + 16, y + 0, zmag * (z[i + 1][j + 0] - z0));
                glVertex3d(x + 16, y + 16, zmag * (z[i + 1][j + 1] - z0));
                glVertex3d(x + 0, y + 16, zmag * (z[i + 0][j + 1] - z0));
                glEnd();
            }
    }
    //  Apply texture to DEM wireframe
    else
    {
        glColor3f(1, 1, 1);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        for (int i = 0; i < 64; i++)
            for (int j = 0; j < 64; j++)
            {
                float x = 16 * i - 512;
                float y = 16 * j - 512;
                glBegin(GL_QUADS);
                glTexCoord2f((i + 0) / 64., (j + 0) / 64.); glVertex3d(x + 0, y + 0, zmag * (z[i + 0][j + 0] - z0));
                glTexCoord2f((i + 1) / 64., (j + 0) / 64.); glVertex3d(x + 16, y + 0, zmag * (z[i + 1][j + 0] - z0));
                glTexCoord2f((i + 1) / 64., (j + 1) / 64.); glVertex3d(x + 16, y + 16, zmag * (z[i + 1][j + 1] - z0));
                glTexCoord2f((i + 0) / 64., (j + 1) / 64.); glVertex3d(x + 0, y + 16, zmag * (z[i + 0][j + 1] - z0));
                glEnd();
            }
        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_TEXTURE_2D);
    }
}
/*
 *  SDL calls this routine to display the scene
 */
void display(SDL_Window* window)
{
    //  Eye position

    //  Erase the window and the depth buffer
    glClearColor(0.3, 0.5, 1.0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //  Set perspective
    glLoadIdentity();
    play.PlayerLookat(dim);
    //  Draw scene
    glPushMatrix();
    glRotated(-90, 1, 0, 0);
    DEM();
    glPopMatrix();

    //  Display parameters
    glWindowPos2i(5, 5);
    Print("Dim=%d  Vertical Magnification=%.1f  Mouse=%d,%d", dim, zmag, X, Y);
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
       play.th = 0;
       play.ph = 90;
       play.lx = 0;
       play.ly = 0;
       play.lz = 0;

   }
   else if (keys[SDL_SCANCODE_A])
       axes = 1 - axes;
   //toggle texture mode
   else if (keys[SDL_SCANCODE_M])
       mode = (mode + 1) % 3;
   else if (keys[SDL_SCANCODE_KP_PLUS])
       zmag += 0.1;
   else if (keys[SDL_SCANCODE_MINUS] && zmag > 1)
       zmag -= 0.1;
   //  Right arrow key - increase angle by 5 degrees
   if (keys[SDL_SCANCODE_RIGHT])
       play.PlayerRotate('r', 5);
   //  Left arrow key - decrease angle by 5 degrees
   else if (keys[SDL_SCANCODE_LEFT])
       play.PlayerRotate('l',5);
   //  Up arrow key - increase elevation by 5 degrees
   else if ((keys[SDL_SCANCODE_UP]))
       play.PlayerRotate('u',5);
   //  Down arrow key - decrease elevation by 5 degrees
   else if (keys[SDL_SCANCODE_DOWN])
       play.PlayerRotate('d', 5);
   //  PageUp key - increase dim
   else if (keys[SDL_SCANCODE_PAGEDOWN])
       dim += 10;
   //  PageDown key - decrease dim
   else if (keys[SDL_SCANCODE_PAGEUP] && dim > 10)
       dim -= 10;

   //  Play boing once
   else if (keys[SDL_SCANCODE_SPACE])
      Mix_PlayChannel(-1,boing,0);

   //  Wrap angles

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

void ReadDEM(char* file)
{
    int i, j;
    FILE* f = fopen(file, "r");
    if (!f) Fatal("Cannot open file %s\n", file);
    for (j = 0; j <= 64; j++)
        for (i = 0; i <= 64; i++)
        {
            if (fscanf(f, "%f", &z[i][j]) != 1) Fatal("Error reading saddleback.dem\n");
            if (z[i][j] < zmin) zmin = z[i][j];
            if (z[i][j] > zmax) zmax = z[i][j];
        }
    fclose(f);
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
   LoadTexBMP("saddleback.bmp");

   //initilize player


   //  Initialize audio
   if (Mix_OpenAudio(44100,AUDIO_S16SYS,2,4096)) Fatal("Cannot initialize audio\n");
   //  Load boing
   Mix_Chunk* boing = Mix_LoadWAV("boing.wav");
   if (!boing) Fatal("Cannot load boing.wav\n");

   ReadDEM("saddleback.dem");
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
      if (t-t0>0.05)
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
   Mix_CloseAudio();
   SDL_Quit();
   return 0;
}
