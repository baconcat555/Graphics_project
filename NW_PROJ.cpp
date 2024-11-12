/* Nathaniel Wheaton's Project
 *
 *  Key bindings:
 *  w/a/s/d    move forward back left right
 *  arrows     Change view angle
 *  ESC        Exit
 *
 */
#include "CSCIx229.h"
#include "ProjectEX.h"
#include <iostream>


using namespace std;
int mode = 0;            //  Display mode
int axes = 1;            //  Display axes
double asp = 1;          //  Aspect ratio
int dim = 500;           //  Size of world
int width=100;               //world width
int renderDistance = 25;
double sideLengths = 5;
unsigned int skybox;
Player play = Player(width*sideLengths);
//ChunkMap* map = new ChunkMap(width,renderDistance);
ChunkMap* map = nullptr;
int seed;

int th=0;         //  Azimuth of view angle
int ph=0;         //  Elevation of view angle
double t; //time
double dt;//time since last frame

int objs[5]; //objs to be loaded


//lighting
int emission  =   0;  // Emission intensity (%)
int ambient   =   0;  // Ambient intensity (%)
int diffuse   = 100;  // Diffuse intensity (%)
int specular  =   0;  // Specular intensity (%)
int shininess =   0;  // Shininess (power of two)

double timesincespace  = 15;
double fallingspeed = -5;
double forwardmult = 1;
bool gliding = false;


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

void skyBox(double x, double y,double z){
   glEnable(GL_TEXTURE_2D);
   glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
   glBindTexture(GL_TEXTURE_2D,skybox);
   double rad = sideLengths*7*width;
   glPushMatrix();
   glTranslated(x,y,z);
   glColor3d(0.66,0.99,0.99);
   glBegin(GL_QUADS);


//posx
   glTexCoord2f(0,0.5);
   glVertex3d(rad,-rad,-rad);
   glTexCoord2f(0.25,0.5);
   glVertex3d(rad,-rad,rad);
   glTexCoord2f(0.25,0.75);
   glVertex3d(rad,rad,rad);
   glTexCoord2f(0,0.75);
   glVertex3d(rad,rad,-rad);

//posz

   glTexCoord2f(0.5,0.5);
   glVertex3d(-rad,-rad,rad);
   glTexCoord2f(0.5,0.75);
   glVertex3d(-rad,rad,rad);
   glTexCoord2f(0.25,0.75);
   glVertex3d(rad,rad,rad);
   glTexCoord2f(0.25,0.5);
   glVertex3d(rad,-rad,rad);


   //negz

   glTexCoord2f(0.75,0.5);
   glVertex3d(-rad,-rad,-rad);
   glTexCoord2f(0.75,0.75);
   glVertex3d(-rad,rad,-rad);
   glTexCoord2f(1,0.75);
   glVertex3d(rad,rad,-rad);
   glTexCoord2f(1,0.5);
   glVertex3d(rad,-rad,-rad);



   //negx
   glTexCoord2f(0.75,0.5);
   glVertex3d(-rad,-rad,-rad);
   glTexCoord2f(0.5,0.5);
   glVertex3d(-rad,-rad,rad);
   glTexCoord2f(0.5,0.75);//this
   glVertex3d(-rad,rad,rad);
   glTexCoord2f(0.75,0.75);
   glVertex3d(-rad,rad,-rad);

   //+x -z +y

   //top



   glTexCoord2f(0.5,0.75);
   glVertex3d(-rad,rad,rad);
   glTexCoord2f(0.50,0.999);
   glVertex3d(-rad,rad,-rad);
   glTexCoord2f(0.25,0.99);
   glVertex3d(rad,rad,-rad);
   glTexCoord2f(0.25,0.75);
   glVertex3d(rad,rad,rad);

   glEnd();
    glDisable(GL_TEXTURE_2D);
   glPopMatrix();
}

//need to swap neg z with pos z 




void lighsetup(){
      glShadeModel(GL_SMOOTH);
      float Ambient[]   = {0,0,0,1.0};
      float Diffuse[]   = {1.0,1.0,1.0,1.0};
      float Specular[]  = {1,1,1,1.0};
      float Position[]  = {(float)play.Ex,(float)play.Ey+500,(float)play.Ez,1};

      glColor3d(1,0.5,0.5);
      ball(Position[0],Position[1],Position[2],25);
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
   glFogf(GL_FOG_DENSITY, 0.0005);
}


void glider()//from ex21.c
{
   LoadTexBMP("stone_1.bmp");
   //  Save transform attributes (Matrix Mode and Enabled Modes)
   glPushAttrib(GL_TRANSFORM_BIT|GL_ENABLE_BIT);
   //  Save projection matrix and set unit transform
   glMatrixMode(GL_PROJECTION);
   glPushMatrix();
   glLoadIdentity();
   glOrtho(-asp,+asp,-1,1,-1,1);
   //  Save model view matrix and set to indentity
   glMatrixMode(GL_MODELVIEW);
   glPushMatrix();
   glLoadIdentity();

   glColor3f(0.64, 0.48, 0.33);
   glBegin(GL_QUADS);

   //  Port overhead
   glVertex2f(-2.00,+4);
   glVertex2f(-2.00,+1);
   glVertex2f(-0.00,+1);
   glVertex2f(-0.00,+0.8);
   //  Starboard overhead
   glVertex2f(+2.00,+4);
   glVertex2f(+2.00,+1);
   glVertex2f(+0.00,+1);
   glVertex2f(+0.00,+0.8);
   glEnd();
   //  Reset model view matrix
   glPopMatrix();
   //  Reset projection matrix
   glMatrixMode(GL_PROJECTION);
   glPopMatrix();
   //  Pop transform attributes (Matrix Mode and Enabled Modes)
   glPopAttrib();
}





/*
 *  SDL calls this routine to display the scene
 */
void display(SDL_Window* window)
{
   if(map == nullptr){
      cout<<"generating map..."<<endl;
      map = new ChunkMap(width,renderDistance,seed);

      map->AddTexture(LoadTexBMP("grass_2.bmp"),0);
      map->AddTexture(LoadTexBMP("stone_1.bmp"),1);
      double color[3] = {0.37, 0.53, 0.25};
      map->AddObject(LoadOBJ("temp.obj"),'r','m',15,color);
      map->AddObject(LoadOBJ("Cactus.obj"),'c','d',1,color);
      map->AddObject(LoadOBJ("LowPolyTree.obj"),'t','p',0.1,color);

      map->PopulateChunks();
      map->PopulateBiomes();
      map->PopulateHeights();
      map->PopulateNormals();

      skybox = LoadTexBMP("skybox.bmp");

      cout<<"map successfully generated"<<endl;
   }
   

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
   

    //  Set perspective
    glLoadIdentity();
    play.PlayerLookat();

   skyBox(play.Ex,play.Ey,play.Ez);
   gliding = true;


    //fog
   fogsetup();
   lighsetup();
   //collision
   double height =  map->Draw(play.Ex,play.Ez);
   if(play.Ey<=height+15){
      //play.Ey+=(1/20)*dt;
      play.Ey+=10*(20/dt);
   }
   // if(play.Ey>=height+15){

   //    play.Ey-=1*(20/dt);
   // }
   if(play.Ey>=height+15){
      if(play.Ey-5*(20/dt)<height+15){
         fallingspeed = -5;
      }else{
         play.Ey+=fallingspeed*(20/dt);
      }
      if(timesincespace < 400){
         fallingspeed = -0.5;
      }
      if(play.Ey>=height+20 || timesincespace < 800){
         if(play.Ey>=height+20){
            gliding = true;
            forwardmult = 2;
         }
         fallingspeed = -0.5;
      }else if(play.Ey<=height+20 && timesincespace > 500){
         gliding = false;
         forwardmult = 1;
         fallingspeed = -5;
      }
   }

    //  Display parameters
    glWindowPos2i(5,5);
    glColor3f(1,1,1);
    Print("Camera X/Y/Z=%f,%f,%f Camera Ph/Th %d,%d",play.Ex,play.Ey,play.Ez,play.ph,play.th);
    
   if(gliding){
      glider();
    }


    //  Render the scene and make it visible
    ErrCheck("display");
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glFlush();
    timesincespace+=dt;
   SDL_GL_SwapWindow(window);
}

/*
 *  Call this routine when a key is pressed
 *     Returns 1 to continue, 0 to exit
 */
int key(Mix_Chunk* boing)
{
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    //int shift = SDL_GetModState()&KMOD_SHIFT;

    //  Exit on ESC
    if (keys[SDL_SCANCODE_ESCAPE])
        return 0;
    //  Reset view angle
    else if (keys[SDL_SCANCODE_0])
    {

    }
    if(keys[SDL_SCANCODE_SPACE]){
      if(timesincespace>=500){
         play.PlayerMove('u',200/dt);
         timesincespace = 0;
         fallingspeed = -1;
         gliding = true;
      }
    }
    if(keys[SDL_SCANCODE_UP]){
        play.PlayerRotate('u',1);
    }
    else if(keys[SDL_SCANCODE_DOWN]){
        play.PlayerRotate('d',1);
    }
    

    if(keys[SDL_SCANCODE_W]){
        play.PlayerMove('f',dt/forwardmult);
    }
    if(keys[SDL_SCANCODE_S]){
        play.PlayerMove('b',dt/forwardmult);
    }
    if(keys[SDL_SCANCODE_A]){
        play.PlayerMove('l',dt);
    }
    if(keys[SDL_SCANCODE_D]){
        play.PlayerMove('r',dt);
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
   if(argc==4){
      seed = atoi(argv[1]);
      width = atoi(argv[2]);
      renderDistance = atoi(argv[3]);
   }else{
      cout<<"incorrect number of arguments, expected order seed, width, render distance"<<endl<<endl;
      cout<<"using defaults"<<endl<<endl;
      seed = 0;
      width = 150;
      renderDistance = 15;
      
   }
   if(renderDistance >=20){
      cout<<"I recomend using a render distance less than 20"<<endl;
   }


   cout<<"using seed: "<<seed<<endl;
   cout<<"width: "<<width<<endl;
   cout<<"render distance: "<<renderDistance<<endl<<endl;

   int run=1;
   double t0=0;

   //  Initialize SDL
   SDL_Init(SDL_INIT_VIDEO);
   //  Set size, resizable and double buffering
   SDL_Window* window = SDL_CreateWindow("Nathaniel Wheaton Project",SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,600,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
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
      dt = SDL_GetTicks()-t;
      t = SDL_GetTicks();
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
